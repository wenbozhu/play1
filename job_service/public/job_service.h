#ifndef JOB_SERVICE_PUBLIC_JOB_SERVICE_H_
#define JOB_SERVICE_PUBLIC_JOB_SERVICE_H_

#include <cstddef>
#include <memory>
#include <string>

#include "absl/time/time.h"
#include "job_service/public/job_handler.h"
#include "job_service/public/job_types.h"
#include "job_service/public/webhook_dispatcher.h"

namespace job_service {

// Configuration for the Phase 1 in-process single-node JobService.
struct JobServiceOptions {
  // Maximum number of concurrent job executions.
  // 0 (default in Phase 1) means unlimited concurrency (each ready job runs
  // without a fixed worker-thread cap). Positive values bound concurrency to a
  // fixed worker pool of this size.
  int num_worker_threads = 0;
  // Maximum number of queued jobs before SubmitJob() returns kQueueSaturated.
  // 0 (default in Phase 1) means unlimited queue size.
  size_t max_queue_size = 0;
  // Default Retry-After hint returned to polling clients for active jobs.
  absl::Duration default_poll_retry_after = absl::Seconds(2);
  // Interval for background eviction of expired terminal jobs.
  absl::Duration ttl_reap_interval = absl::Seconds(30);
  // Grace period to wait for running workers during Shutdown().
  absl::Duration shutdown_grace_period = absl::Seconds(10);
  // Service-wide default execution and retention options.
  JobOptions default_job_options;
  // Base URI prefix used when populating JobLinks (e.g. "/v1").
  std::string api_base_path = "/v1";
};

// Pure interface for the asynchronous job submission service.
//
// Each method corresponds 1:1 to a v1 REST API operation.
//
// Thread-safety & non-blocking contract:
// - RegisterHandler() must be called before Start().
// - After Start(), all request methods (SubmitJob, GetJob, GetJobResult,
//   CancelJob, DeleteJob, ListJobTypes, IsHealthy) are thread-safe and execute
//   quickly in memory without blocking on job execution or webhook I/O, making
//   them safe to invoke from google/net_http request handlers.
// - Shutdown() may be called from any thread and is idempotent.
class JobServiceInterface {
 public:
  virtual ~JobServiceInterface() = default;

  JobServiceInterface(const JobServiceInterface&) = delete;
  JobServiceInterface& operator=(const JobServiceInterface&) = delete;

  // ---- Setup & Lifecycle ----

  // Registers a pluggable handler keyed by the exact job type string returned
  // by handler->Describe().type (e.g. "demo.echo", "demo.sleep").
  //
  // Dispatching flow (JSON submission -> JobHandler):
  // 1. Registration (before Start()): handlers are stored in an in-memory map
  //    keyed by exact `type` string; the registry becomes read-only on Start().
  // 2. HTTP ingress (POST /v1/jobs): JobHttpHandlerInterface parses the JSON
  //    body, extracts top-level "type" and "input" (plus optional "options",
  //    "callback", "metadata", and Idempotency-Key), and builds
  //    SubmitJobRequest.
  // 3. Lookup & synchronous validation (SubmitJob): JobService performs an
  //    exact-match lookup on request.type (returning kUnknownJobType / 422 if
  //    unregistered), invokes handler->ValidateInput(request.input) on the
  //    request thread (returning kInvalidJobInput / 422 on error), merges
  //    omitted options with handler/service defaults, and schedules the job.
  // 4. Async execution: the execution thread looks up the same JobHandler* by
  //    job.type and invokes handler->Execute(job.input, &context).
  //
  // Must be called before Start(). Returns false if `handler` is null, its
  // type is empty, a handler for that type is already registered, or Start()
  // has already been called.
  virtual bool RegisterHandler(std::unique_ptr<JobHandler> handler) = 0;

  // Starts the worker pool and TTL reaper. Returns false on invalid options or
  // if already started.
  virtual bool Start() = 0;

  // Initiates graceful shutdown: rejects new SubmitJob() requests with
  // ErrorCode::kShuttingDown, signals active workers to stop within
  // shutdown_grace_period, stops the TTL reaper, and shuts down the webhook
  // dispatcher. Blocks until background threads have joined.
  virtual void Shutdown() = 0;

  // Returns true when the service is started and ready to accept jobs.
  // Maps to GET /healthz (200 OK vs 503 Service Unavailable).
  virtual bool IsHealthy() const = 0;

  // ---- Job Operations (1:1 with v1 REST API) ----

  // Validates and enqueues a new asynchronous job (POST /v1/jobs).
  // Supports idempotent replay when `request.idempotency_key` is set.
  virtual ServiceResult<SubmitJobResponse> SubmitJob(
      const SubmitJobRequest& request) = 0;

  // Retrieves current status, progress, callback delivery state, and optional
  // inline result/error (GET /v1/jobs/{job_id}).
  // Expired jobs return ErrorCode::kJobNotFound.
  virtual ServiceResult<JobRecord> GetJob(const GetJobRequest& request) = 0;

  // Retrieves the terminal result or error payload
  // (GET /v1/jobs/{job_id}/result).
  // Non-terminal jobs return ErrorCode::kJobNotCompleted with retry_after set.
  virtual ServiceResult<JobResult> GetJobResult(
      const GetJobResultRequest& request) = 0;

  // Cancels a QUEUED job immediately (status -> CANCELLED) or requests
  // cooperative cancellation of a RUNNING job (status -> CANCELLING)
  // (POST /v1/jobs/{job_id}/cancel).
  // Already-terminal non-cancelled jobs return ErrorCode::kJobAlreadyTerminal.
  virtual ServiceResult<CancelJobResponse> CancelJob(
      const CancelJobRequest& request) = 0;

  // Permanently deletes a terminal job record and clears its idempotency
  // binding (DELETE /v1/jobs/{job_id}).
  // Active jobs return ErrorCode::kJobStillActive.
  virtual ServiceResult<void> DeleteJob(const DeleteJobRequest& request) = 0;

  // Returns descriptors for all registered job types (GET /v1/job-types).
  virtual ListJobTypesResponse ListJobTypes() const = 0;

 protected:
  JobServiceInterface() = default;
};

// Factory for the Phase 1 in-process single-node JobService implementation
// (implementation in Milestone 1B).
// If `webhook_dispatcher` is null, webhook notifications are disabled unless
// the caller passes CreateHttpWebhookDispatcher().
std::unique_ptr<JobServiceInterface> CreateInProcessJobService(
    const JobServiceOptions& options = JobServiceOptions{},
    std::unique_ptr<WebhookDispatcherInterface> webhook_dispatcher = nullptr);

}  // namespace job_service

#endif  // JOB_SERVICE_PUBLIC_JOB_SERVICE_H_
