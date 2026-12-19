#ifndef JOB_SERVICE_PUBLIC_JOB_HANDLER_H_
#define JOB_SERVICE_PUBLIC_JOB_HANDLER_H_

#include <string>
#include <utility>

#include "absl/strings/string_view.h"
#include "absl/time/time.h"
#include "absl/types/optional.h"
#include "job_service/public/job_types.h"

namespace job_service {

// Execution context passed by a worker thread to JobHandler::Execute().
// Thread-safe: handlers may query cancellation/timeout status and report
// progress from the execution thread or helper threads during Execute().
// The context remains valid only until Execute() returns.
class JobExecutionContext {
 public:
  virtual ~JobExecutionContext() = default;

  JobExecutionContext(const JobExecutionContext&) = delete;
  JobExecutionContext& operator=(const JobExecutionContext&) = delete;

  // ID of the job being executed.
  virtual absl::string_view job_id() const = 0;

  // 1-based attempt number for the current execution.
  virtual int attempt() const = 0;

  // Absolute deadline for this attempt (started_at + options.timeout).
  virtual absl::Time deadline() const = 0;

  // Returns true if cancellation was requested via CancelJob() or shutdown.
  virtual bool IsCancelled() const = 0;

  // Returns true if the per-attempt execution deadline has been exceeded.
  virtual bool IsTimedOut() const = 0;

  // Convenience check: returns true if the handler should stop work promptly.
  bool ShouldStop() const { return IsCancelled() || IsTimedOut(); }

  // Reports incremental progress visible via GET /v1/jobs/{job_id}.
  // `percent`, if provided, is clamped to [0, 100].
  virtual void ReportProgress(absl::optional<int> percent,
                              absl::string_view message) = 0;

 protected:
  JobExecutionContext() = default;
};

// Outcome returned by JobHandler::Execute().
struct JobExecutionOutcome {
  enum class Kind {
    kSucceeded = 0,
    kFailed = 1,
    kCancelled = 2,
  };

  Kind kind = Kind::kFailed;
  absl::optional<JsonValue> result;
  absl::optional<JobError> error;

  static JobExecutionOutcome Succeeded(JsonValue result_json) {
    JobExecutionOutcome outcome;
    outcome.kind = Kind::kSucceeded;
    outcome.result = std::move(result_json);
    return outcome;
  }

  static JobExecutionOutcome Failed(JobError job_error) {
    JobExecutionOutcome outcome;
    outcome.kind = Kind::kFailed;
    outcome.error = std::move(job_error);
    return outcome;
  }

  static JobExecutionOutcome Cancelled() {
    JobExecutionOutcome outcome;
    outcome.kind = Kind::kCancelled;
    return outcome;
  }

  bool ok() const { return kind == Kind::kSucceeded; }
  bool cancelled() const { return kind == Kind::kCancelled; }
};

// Pure interface for pluggable typed job handlers.
// Implementations must be thread-safe, as ValidateInput() and Execute() may be
// invoked concurrently across multiple worker and request threads.
class JobHandler {
 public:
  virtual ~JobHandler() = default;

  JobHandler(const JobHandler&) = delete;
  JobHandler& operator=(const JobHandler&) = delete;

  // Static metadata describing this job type (type name, description, and
  // handler-specific default options).
  virtual JobTypeDescriptor Describe() const = 0;

  // Synchronously validates the job `input` JSON during SubmitJob().
  // Must be fast and non-blocking.
  // Returns absl::nullopt if valid, or a ServiceError (typically
  // ErrorCode::kInvalidJobInput) if invalid.
  virtual absl::optional<ServiceError> ValidateInput(
      const JsonValue& input) const = 0;

  // Executes a single job attempt on a worker pool thread.
  // Implementations should periodically check context->ShouldStop() to support
  // cooperative cancellation and per-attempt timeouts.
  virtual JobExecutionOutcome Execute(const JsonValue& input,
                                      JobExecutionContext* context) = 0;

 protected:
  JobHandler() = default;
};

}  // namespace job_service

#endif  // JOB_SERVICE_PUBLIC_JOB_HANDLER_H_
