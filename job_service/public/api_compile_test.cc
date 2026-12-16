#include <cassert>
#include <memory>
#include <string>
#include <utility>

#include "absl/strings/string_view.h"
#include "absl/time/time.h"
#include "absl/types/optional.h"
#include "job_service/public/job_handler.h"
#include "job_service/public/job_http_server.h"
#include "job_service/public/job_service.h"
#include "job_service/public/job_types.h"
#include "job_service/public/webhook_dispatcher.h"
#include "net_http/public/response_code_enum.h"

namespace {

using job_service::CallbackDeliveryStatus;
using job_service::CallbackDeliveryStatusToString;
using job_service::CallbackEvent;
using job_service::CallbackEventToString;
using job_service::CancelJobRequest;
using job_service::CancelJobResponse;
using job_service::DeleteJobRequest;
using job_service::ErrorCode;
using job_service::ErrorCodeToHttpStatus;
using job_service::ErrorCodeToString;
using job_service::GetJobRequest;
using job_service::GetJobResultRequest;
using job_service::IsTerminalStatus;
using job_service::JobError;
using job_service::JobExecutionContext;
using job_service::JobExecutionOutcome;
using job_service::JobHandler;
using job_service::JobHttpHandlerInterface;
using job_service::JobPriority;
using job_service::JobPriorityToString;
using job_service::JobRecord;
using job_service::JobResult;
using job_service::JobServiceInterface;
using job_service::JobStatus;
using job_service::JobStatusToString;
using job_service::JobTypeDescriptor;
using job_service::JsonValue;
using job_service::ListJobTypesResponse;
using job_service::ParseCallbackEvent;
using job_service::ParseJobPriority;
using job_service::ParseJobStatus;
using job_service::ServiceError;
using job_service::ServiceResult;
using job_service::SubmitJobRequest;
using job_service::SubmitJobResponse;
using job_service::TerminalStatusToCallbackEvent;
using job_service::WebhookDeliveryRequest;
using job_service::WebhookDispatcherInterface;
using job_service::WebhookStatusCallback;

class StubJobHandler final : public JobHandler {
 public:
  JobTypeDescriptor Describe() const override {
    JobTypeDescriptor desc;
    desc.type = "demo.echo";
    desc.description = "Echoes input JSON.";
    return desc;
  }

  absl::optional<ServiceError> ValidateInput(
      const JsonValue& /*input*/) const override {
    return absl::nullopt;
  }

  JobExecutionOutcome Execute(const JsonValue& input,
                              JobExecutionContext* context) override {
    if (context->ShouldStop()) {
      return JobExecutionOutcome::Cancelled();
    }
    context->ReportProgress(100, "done");
    return JobExecutionOutcome::Succeeded(input);
  }
};

class StubWebhookDispatcher final : public WebhookDispatcherInterface {
 public:
  void Enqueue(WebhookDeliveryRequest /*request*/,
               WebhookStatusCallback /*on_attempt*/) override {}
  void Shutdown() override {}
};

class StubJobService final : public JobServiceInterface {
 public:
  bool RegisterHandler(std::unique_ptr<JobHandler> /*handler*/) override {
    return true;
  }
  bool Start() override { return true; }
  void Shutdown() override {}
  bool IsHealthy() const override { return true; }

  ServiceResult<SubmitJobResponse> SubmitJob(
      const SubmitJobRequest& request) override {
    SubmitJobResponse resp;
    resp.job.id = "job_test";
    resp.job.type = request.type;
    resp.job.status = JobStatus::kQueued;
    return ServiceResult<SubmitJobResponse>::Ok(std::move(resp));
  }

  ServiceResult<JobRecord> GetJob(const GetJobRequest& /*request*/) override {
    ServiceError err;
    err.code = ErrorCode::kJobNotFound;
    err.message = "not found";
    return ServiceResult<JobRecord>::Err(std::move(err));
  }

  ServiceResult<JobResult> GetJobResult(
      const GetJobResultRequest& /*request*/) override {
    ServiceError err;
    err.code = ErrorCode::kJobNotCompleted;
    err.message = "still running";
    err.retry_after = absl::Seconds(2);
    return ServiceResult<JobResult>::Err(std::move(err));
  }

  ServiceResult<CancelJobResponse> CancelJob(
      const CancelJobRequest& /*request*/) override {
    CancelJobResponse resp;
    resp.cancelled_immediately = true;
    resp.job.status = JobStatus::kCancelled;
    return resp;
  }

  ServiceResult<void> DeleteJob(const DeleteJobRequest& /*request*/) override {
    return ServiceResult<void>::Ok();
  }

  ListJobTypesResponse ListJobTypes() const override {
    return ListJobTypesResponse{};
  }
};

class StubHttpHandler final : public JobHttpHandlerInterface {
 public:
  void RegisterOn(net_http::HTTPServerInterface* /*server*/) override {}
  void HandleSubmitJob(net_http::ServerRequestInterface* /*request*/) override {
  }
  void HandleGetJob(absl::string_view /*job_id*/,
                    net_http::ServerRequestInterface* /*request*/) override {}
  void HandleGetJobResult(
      absl::string_view /*job_id*/,
      net_http::ServerRequestInterface* /*request*/) override {}
  void HandleCancelJob(absl::string_view /*job_id*/,
                       net_http::ServerRequestInterface* /*request*/) override {
  }
  void HandleDeleteJob(absl::string_view /*job_id*/,
                       net_http::ServerRequestInterface* /*request*/) override {
  }
  void HandleListJobTypes(
      net_http::ServerRequestInterface* /*request*/) override {}
  void HandleHealthz(net_http::ServerRequestInterface* /*request*/) override {}
};

}  // namespace

int main() {
  // Verify enum string conversions and terminal status predicates.
  assert(!IsTerminalStatus(JobStatus::kQueued));
  assert(!IsTerminalStatus(JobStatus::kRunning));
  assert(!IsTerminalStatus(JobStatus::kCancelling));
  assert(IsTerminalStatus(JobStatus::kSucceeded));
  assert(IsTerminalStatus(JobStatus::kFailed));
  assert(IsTerminalStatus(JobStatus::kTimedOut));
  assert(IsTerminalStatus(JobStatus::kCancelled));

  assert(JobStatusToString(JobStatus::kTimedOut) == "TIMED_OUT");
  assert(ParseJobStatus("RUNNING") == JobStatus::kRunning);
  assert(!ParseJobStatus("UNKNOWN").has_value());

  assert(JobPriorityToString(JobPriority::kHigh) == "high");
  assert(ParseJobPriority("low") == JobPriority::kLow);

  assert(CallbackEventToString(CallbackEvent::kJobSucceeded) ==
         "job.succeeded");
  assert(ParseCallbackEvent("job.timed_out") == CallbackEvent::kJobTimedOut);
  assert(TerminalStatusToCallbackEvent(JobStatus::kCancelled) ==
         CallbackEvent::kJobCancelled);
  assert(!TerminalStatusToCallbackEvent(JobStatus::kRunning).has_value());

  assert(CallbackDeliveryStatusToString(CallbackDeliveryStatus::kDelivered) ==
         "DELIVERED");

  // Verify REST error code mapping to google/net_http HTTPStatusCode.
  assert(ErrorCodeToString(ErrorCode::kIdempotencyKeyConflict) ==
         "IDEMPOTENCY_KEY_CONFLICT");
  assert(ErrorCodeToHttpStatus(ErrorCode::kMalformedJson) ==
         net_http::HTTPStatusCode::BAD_REQUEST);
  assert(ErrorCodeToHttpStatus(ErrorCode::kJobNotFound) ==
         net_http::HTTPStatusCode::NOT_FOUND);
  assert(ErrorCodeToHttpStatus(ErrorCode::kJobNotCompleted) ==
         net_http::HTTPStatusCode::CONFLICT);
  assert(ErrorCodeToHttpStatus(ErrorCode::kUnknownJobType) ==
         net_http::HTTPStatusCode::UNPROC_ENTITY);
  assert(ErrorCodeToHttpStatus(ErrorCode::kQueueSaturated) ==
         net_http::HTTPStatusCode::SERVICE_UNAV);

  // Verify Phase 1 unlimited defaults.
  job_service::JobServiceOptions default_opts;
  assert(default_opts.num_worker_threads == 0);
  assert(default_opts.max_queue_size == 0);

  // Verify interface instantiations and ServiceResult semantics.
  StubJobService service;
  assert(service.RegisterHandler(
      std::unique_ptr<JobHandler>(new StubJobHandler())));
  assert(service.Start());
  assert(service.IsHealthy());

  SubmitJobRequest submit_req;
  submit_req.type = "demo.echo";
  submit_req.input = R"({"hello":"world"})";
  auto submit_res = service.SubmitJob(submit_req);
  assert(submit_res.ok());
  assert(submit_res.value().job.id == "job_test");

  auto get_res = service.GetJob(GetJobRequest{"job_test", true});
  assert(!get_res.ok());
  assert(get_res.error().code == ErrorCode::kJobNotFound);

  auto del_res = service.DeleteJob(DeleteJobRequest{"job_test"});
  assert(del_res.ok());

  StubWebhookDispatcher dispatcher;
  dispatcher.Shutdown();

  StubHttpHandler http_handler;
  (void)http_handler;

  JobError job_err{"EXEC_ERR", "failed", true, absl::nullopt};
  auto failed_outcome = JobExecutionOutcome::Failed(job_err);
  assert(!failed_outcome.ok());
  assert(!failed_outcome.cancelled());

  service.Shutdown();
  return 0;
}
