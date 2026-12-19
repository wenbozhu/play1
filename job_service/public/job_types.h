#ifndef JOB_SERVICE_PUBLIC_JOB_TYPES_H_
#define JOB_SERVICE_PUBLIC_JOB_TYPES_H_

#include <cassert>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "absl/strings/string_view.h"
#include "absl/time/time.h"
#include "absl/types/optional.h"

namespace job_service {

// UTF-8 encoded JSON value (e.g. a serialized JSON object "{...}").
// Used for arbitrary user-defined job inputs, job results, and structured error
// details so the public C++ API stays decoupled from any specific JSON library.
using JsonValue = std::string;

// Guardrails and default bounds matching the v1 REST API specification.
namespace limits {

constexpr int kMinMaxAttempts = 1;
constexpr int kMaxMaxAttempts = 5;
constexpr int kDefaultMaxAttempts = 1;

constexpr int64_t kMinTimeoutSeconds = 1;
constexpr int64_t kMaxTimeoutSeconds = 3600;
constexpr int64_t kDefaultTimeoutSeconds = 300;

constexpr int64_t kMinInitialBackoffSeconds = 1;
constexpr int64_t kMaxInitialBackoffSeconds = 60;
constexpr int64_t kDefaultInitialBackoffSeconds = 2;

constexpr double kMinBackoffMultiplier = 1.0;
constexpr double kMaxBackoffMultiplier = 5.0;
constexpr double kDefaultBackoffMultiplier = 2.0;

constexpr int64_t kMinMaxBackoffSeconds = 1;
constexpr int64_t kMaxMaxBackoffSeconds = 300;
constexpr int64_t kDefaultMaxBackoffSeconds = 60;

constexpr int64_t kMinTtlSeconds = 60;
constexpr int64_t kMaxTtlSeconds = 604800;      // 7 days
constexpr int64_t kDefaultTtlSeconds = 86400;   // 24 hours

constexpr size_t kMaxIdempotencyKeyLength = 128;
constexpr size_t kMaxCallbackHeaders = 10;
constexpr size_t kMaxMetadataEntries = 16;

constexpr int kDefaultWebhookMaxAttempts = 5;
constexpr int64_t kDefaultWebhookTimeoutSeconds = 10;

}  // namespace limits

// Lifecycle states of an asynchronous job.
// Terminal states: kSucceeded, kFailed, kTimedOut, kCancelled.
enum class JobStatus {
  kQueued = 0,
  kRunning = 1,
  kCancelling = 2,
  kSucceeded = 3,
  kFailed = 4,
  kTimedOut = 5,
  kCancelled = 6,
};

inline bool IsTerminalStatus(JobStatus status) {
  switch (status) {
    case JobStatus::kSucceeded:
    case JobStatus::kFailed:
    case JobStatus::kTimedOut:
    case JobStatus::kCancelled:
      return true;
    case JobStatus::kQueued:
    case JobStatus::kRunning:
    case JobStatus::kCancelling:
      return false;
  }
  return false;
}

inline absl::string_view JobStatusToString(JobStatus status) {
  switch (status) {
    case JobStatus::kQueued:
      return "QUEUED";
    case JobStatus::kRunning:
      return "RUNNING";
    case JobStatus::kCancelling:
      return "CANCELLING";
    case JobStatus::kSucceeded:
      return "SUCCEEDED";
    case JobStatus::kFailed:
      return "FAILED";
    case JobStatus::kTimedOut:
      return "TIMED_OUT";
    case JobStatus::kCancelled:
      return "CANCELLED";
  }
  return "QUEUED";
}

inline absl::optional<JobStatus> ParseJobStatus(absl::string_view value) {
  if (value == "QUEUED") return JobStatus::kQueued;
  if (value == "RUNNING") return JobStatus::kRunning;
  if (value == "CANCELLING") return JobStatus::kCancelling;
  if (value == "SUCCEEDED") return JobStatus::kSucceeded;
  if (value == "FAILED") return JobStatus::kFailed;
  if (value == "TIMED_OUT") return JobStatus::kTimedOut;
  if (value == "CANCELLED") return JobStatus::kCancelled;
  return absl::nullopt;
}

// Scheduling priority for queued jobs.
enum class JobPriority {
  kLow = 0,
  kNormal = 1,
  kHigh = 2,
};

inline absl::string_view JobPriorityToString(JobPriority priority) {
  switch (priority) {
    case JobPriority::kLow:
      return "low";
    case JobPriority::kNormal:
      return "normal";
    case JobPriority::kHigh:
      return "high";
  }
  return "normal";
}

inline absl::optional<JobPriority> ParseJobPriority(absl::string_view value) {
  if (value == "low") return JobPriority::kLow;
  if (value == "normal") return JobPriority::kNormal;
  if (value == "high") return JobPriority::kHigh;
  return absl::nullopt;
}

// Terminal events that can trigger an asynchronous webhook POST.
enum class CallbackEvent {
  kJobSucceeded = 0,
  kJobFailed = 1,
  kJobTimedOut = 2,
  kJobCancelled = 3,
};

inline absl::string_view CallbackEventToString(CallbackEvent event) {
  switch (event) {
    case CallbackEvent::kJobSucceeded:
      return "job.succeeded";
    case CallbackEvent::kJobFailed:
      return "job.failed";
    case CallbackEvent::kJobTimedOut:
      return "job.timed_out";
    case CallbackEvent::kJobCancelled:
      return "job.cancelled";
  }
  return "job.failed";
}

inline absl::optional<CallbackEvent> ParseCallbackEvent(
    absl::string_view value) {
  if (value == "job.succeeded") return CallbackEvent::kJobSucceeded;
  if (value == "job.failed") return CallbackEvent::kJobFailed;
  if (value == "job.timed_out") return CallbackEvent::kJobTimedOut;
  if (value == "job.cancelled") return CallbackEvent::kJobCancelled;
  return absl::nullopt;
}

inline absl::optional<CallbackEvent> TerminalStatusToCallbackEvent(
    JobStatus status) {
  switch (status) {
    case JobStatus::kSucceeded:
      return CallbackEvent::kJobSucceeded;
    case JobStatus::kFailed:
      return CallbackEvent::kJobFailed;
    case JobStatus::kTimedOut:
      return CallbackEvent::kJobTimedOut;
    case JobStatus::kCancelled:
      return CallbackEvent::kJobCancelled;
    case JobStatus::kQueued:
    case JobStatus::kRunning:
    case JobStatus::kCancelling:
      return absl::nullopt;
  }
  return absl::nullopt;
}

// Delivery state of a job's configured webhook notification.
enum class CallbackDeliveryStatus {
  kPending = 0,
  kDelivered = 1,
  kFailed = 2,
};

inline absl::string_view CallbackDeliveryStatusToString(
    CallbackDeliveryStatus status) {
  switch (status) {
    case CallbackDeliveryStatus::kPending:
      return "PENDING";
    case CallbackDeliveryStatus::kDelivered:
      return "DELIVERED";
    case CallbackDeliveryStatus::kFailed:
      return "FAILED";
  }
  return "PENDING";
}

// Domain error codes corresponding 1:1 with the v1 REST error envelope.
enum class ErrorCode {
  // 400 Bad Request
  kMalformedJson = 0,
  kInvalidHeader = 1,
  // 404 Not Found
  kJobNotFound = 2,
  // 409 Conflict
  kJobNotCompleted = 3,
  kJobAlreadyTerminal = 4,
  kJobStillActive = 5,
  kIdempotencyInProgress = 6,
  // 422 Unprocessable Entity
  kUnknownJobType = 7,
  kInvalidJobInput = 8,
  kInvalidOptions = 9,
  kInvalidCallbackUrl = 10,
  kIdempotencyKeyConflict = 11,
  // 500 Internal Server Error
  kInternalError = 12,
  // 503 Service Unavailable
  kQueueSaturated = 13,
  kShuttingDown = 14,
};

inline absl::string_view ErrorCodeToString(ErrorCode code) {
  switch (code) {
    case ErrorCode::kMalformedJson:
      return "MALFORMED_JSON";
    case ErrorCode::kInvalidHeader:
      return "INVALID_HEADER";
    case ErrorCode::kJobNotFound:
      return "JOB_NOT_FOUND";
    case ErrorCode::kJobNotCompleted:
      return "JOB_NOT_COMPLETED";
    case ErrorCode::kJobAlreadyTerminal:
      return "JOB_ALREADY_TERMINAL";
    case ErrorCode::kJobStillActive:
      return "JOB_STILL_ACTIVE";
    case ErrorCode::kIdempotencyInProgress:
      return "IDEMPOTENCY_IN_PROGRESS";
    case ErrorCode::kUnknownJobType:
      return "UNKNOWN_JOB_TYPE";
    case ErrorCode::kInvalidJobInput:
      return "INVALID_JOB_INPUT";
    case ErrorCode::kInvalidOptions:
      return "INVALID_OPTIONS";
    case ErrorCode::kInvalidCallbackUrl:
      return "INVALID_CALLBACK_URL";
    case ErrorCode::kIdempotencyKeyConflict:
      return "IDEMPOTENCY_KEY_CONFLICT";
    case ErrorCode::kInternalError:
      return "INTERNAL_ERROR";
    case ErrorCode::kQueueSaturated:
      return "QUEUE_SATURATED";
    case ErrorCode::kShuttingDown:
      return "SHUTTING_DOWN";
  }
  return "INTERNAL_ERROR";
}

// Structured service-level error serialized into the REST error envelope:
//   {"error": {"code", "message", "details", "request_id"}}
struct ServiceError {
  ErrorCode code = ErrorCode::kInternalError;
  std::string message;
  absl::optional<JsonValue> details;
  std::string request_id;
  // Optional client polling/backoff hint emitted via HTTP Retry-After.
  absl::optional<absl::Duration> retry_after;
};

// Lightweight result wrapper holding either a value of type T or a ServiceError.
template <typename T>
class ServiceResult {
 public:
  ServiceResult(T value) : value_(std::move(value)) {}       // NOLINT
  ServiceResult(ServiceError error) : error_(std::move(error)) {}  // NOLINT

  static ServiceResult Ok(T value) { return ServiceResult(std::move(value)); }
  static ServiceResult Err(ServiceError error) {
    return ServiceResult(std::move(error));
  }

  bool ok() const { return value_.has_value(); }

  const T& value() const {
    assert(value_.has_value());
    return *value_;
  }

  T& value() {
    assert(value_.has_value());
    return *value_;
  }

  T ConsumeValue() {
    assert(value_.has_value());
    return std::move(*value_);
  }

  const ServiceError& error() const {
    assert(error_.has_value());
    return *error_;
  }

 private:
  absl::optional<T> value_;
  absl::optional<ServiceError> error_;
};

// Specialization for operations with no response payload (e.g. DeleteJob).
template <>
class ServiceResult<void> {
 public:
  ServiceResult() = default;
  ServiceResult(ServiceError error) : error_(std::move(error)) {}  // NOLINT

  static ServiceResult Ok() { return ServiceResult(); }
  static ServiceResult Err(ServiceError error) {
    return ServiceResult(std::move(error));
  }

  bool ok() const { return !error_.has_value(); }

  const ServiceError& error() const {
    assert(error_.has_value());
    return *error_;
  }

 private:
  absl::optional<ServiceError> error_;
};

// Retry configuration for retryable job execution failures and timeouts.
// Maps to JSON: "options.retry_policy".
struct RetryPolicy {
  int max_attempts = limits::kDefaultMaxAttempts;
  absl::Duration initial_backoff =
      absl::Seconds(limits::kDefaultInitialBackoffSeconds);
  double backoff_multiplier = limits::kDefaultBackoffMultiplier;
  absl::Duration max_backoff =
      absl::Seconds(limits::kDefaultMaxBackoffSeconds);
};

// Per-job execution and retention options.
// Maps to JSON: "options".
struct JobOptions {
  JobPriority priority = JobPriority::kNormal;
  absl::Duration timeout = absl::Seconds(limits::kDefaultTimeoutSeconds);
  RetryPolicy retry_policy;
  absl::Duration ttl = absl::Seconds(limits::kDefaultTtlSeconds);
};

// Per-job webhook callback configuration (Phase 1 simplified push delivery).
// Clients only need to provide `url` and return 2xx to the JSON POST.
// Maps to JSON: "callback" (request).
struct CallbackConfig {
  // Required target http:// or https:// URL.
  std::string url;
  // Terminal events to notify on; empty defaults to all four terminal events.
  std::vector<CallbackEvent> events;
  // Optional static headers forwarded on delivery (e.g. correlation ID).
  std::map<std::string, std::string> headers;
};

// Observed webhook delivery state returned on job status queries.
// Maps to JSON: "callback" (response).
struct CallbackDelivery {
  std::string url;
  std::vector<CallbackEvent> events;
  CallbackDeliveryStatus delivery_status = CallbackDeliveryStatus::kPending;
  int attempts = 0;
  absl::optional<int> last_http_status;
  absl::optional<absl::Time> last_attempt_at;
  absl::optional<absl::Time> next_attempt_at;
  absl::optional<std::string> last_error;
};

// Optional execution progress reported by a running job handler.
// Maps to JSON: "progress".
struct JobProgress {
  // Optional completion percentage in [0, 100].
  absl::optional<int> percent;
  std::string message;
  absl::Time updated_at;
};

// Execution-level error attached to a failed, timed-out, or retrying job.
// Maps to JSON: "error" (inside JobRecord / JobResult).
struct JobError {
  std::string code;
  std::string message;
  bool retryable = false;
  absl::optional<JsonValue> details;
};

// Hypermedia links for a job resource.
// Maps to JSON: "links".
struct JobLinks {
  std::string self;
  std::string result;
  std::string cancel;
};

// Full job resource returned by POST /v1/jobs and GET /v1/jobs/{job_id}.
struct JobRecord {
  std::string id;
  std::string type;
  JobStatus status = JobStatus::kQueued;
  int attempt = 0;
  int max_attempts = limits::kDefaultMaxAttempts;
  JobOptions options;
  absl::optional<JobProgress> progress;
  absl::optional<JsonValue> result;
  absl::optional<JobError> error;
  absl::optional<CallbackDelivery> callback;
  std::map<std::string, std::string> metadata;
  absl::Time created_at;
  absl::optional<absl::Time> started_at;
  absl::Time updated_at;
  absl::optional<absl::Time> next_run_at;
  absl::optional<absl::Time> completed_at;
  absl::optional<absl::Time> expires_at;
  JobLinks links;
};

// Terminal outcome payload returned by GET /v1/jobs/{job_id}/result.
struct JobResult {
  std::string job_id;
  JobStatus status = JobStatus::kSucceeded;
  absl::Time completed_at;
  absl::Time expires_at;
  absl::optional<JsonValue> result;
  absl::optional<JobError> error;
};

// Discovery metadata for a registered job type returned by GET /v1/job-types.
struct JobTypeDescriptor {
  std::string type;
  std::string description;
  JobOptions default_options;
};

// Job snapshot embedded inside an outgoing webhook POST payload.
// Maps to JSON: WebhookPayload.job.
struct WebhookJobSnapshot {
  std::string id;
  std::string type;
  JobStatus status = JobStatus::kSucceeded;
  int attempt = 0;
  absl::optional<JsonValue> result;
  absl::optional<JobError> error;
  std::map<std::string, std::string> metadata;
  absl::Time created_at;
  absl::Time completed_at;
  absl::Time expires_at;
};

// Outgoing JSON payload POSTed to callback.url when a job reaches a matching
// terminal state.
struct WebhookPayload {
  std::string delivery_id;
  CallbackEvent event = CallbackEvent::kJobSucceeded;
  absl::Time occurred_at;
  WebhookJobSnapshot job;
};

// ---- Service Request / Response Types ----

// Input for POST /v1/jobs.
struct SubmitJobRequest {
  std::string type;
  // Valid UTF-8 JSON object string (e.g. "{\"steps\": 10}").
  JsonValue input = "{}";
  absl::optional<JobOptions> options;
  absl::optional<CallbackConfig> callback;
  std::map<std::string, std::string> metadata;
  // Optional Idempotency-Key HTTP header value (1..128 ASCII chars).
  absl::optional<std::string> idempotency_key;
  // Optional caller- or server-generated correlation ID.
  std::string request_id;
};

// Output for POST /v1/jobs.
struct SubmitJobResponse {
  JobRecord job;
  // True when matched against an existing Idempotency-Key (HTTP 200 OK with
  // Idempotent-Replayed: true); false for newly accepted jobs (HTTP 202).
  bool idempotent_replayed = false;
  // Polling interval hint emitted via HTTP Retry-After.
  absl::Duration retry_after = absl::Seconds(2);
};

// Input for GET /v1/jobs/{job_id}.
struct GetJobRequest {
  std::string job_id;
  // When false, omits `JobRecord::result` for lightweight status polling.
  bool include_result = true;
};

// Input for GET /v1/jobs/{job_id}/result.
struct GetJobResultRequest {
  std::string job_id;
};

// Input for POST /v1/jobs/{job_id}/cancel.
struct CancelJobRequest {
  std::string job_id;
  absl::optional<std::string> reason;
};

// Output for POST /v1/jobs/{job_id}/cancel.
struct CancelJobResponse {
  JobRecord job;
  // True if job is now CANCELLED (HTTP 200 OK); false if cooperative
  // cancellation is in progress in state CANCELLING (HTTP 202 Accepted).
  bool cancelled_immediately = false;
};

// Input for DELETE /v1/jobs/{job_id}.
struct DeleteJobRequest {
  std::string job_id;
};

// Output for GET /v1/job-types.
struct ListJobTypesResponse {
  std::vector<JobTypeDescriptor> job_types;
};

}  // namespace job_service

#endif  // JOB_SERVICE_PUBLIC_JOB_TYPES_H_
