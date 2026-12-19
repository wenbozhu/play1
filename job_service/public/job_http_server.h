#ifndef JOB_SERVICE_PUBLIC_JOB_HTTP_SERVER_H_
#define JOB_SERVICE_PUBLIC_JOB_HTTP_SERVER_H_

#include <cstdint>
#include <memory>
#include <string>

#include "absl/strings/string_view.h"
#include "job_service/public/job_service.h"
#include "job_service/public/job_types.h"
#include "net_http/public/response_code_enum.h"
#include "net_http/server/public/httpserver_interface.h"
#include "net_http/server/public/server_request_interface.h"

namespace job_service {

// Maps domain ErrorCode values to google/net_http HTTPStatusCode values
// according to the v1 REST API specification.
inline net_http::HTTPStatusCode ErrorCodeToHttpStatus(ErrorCode code) {
  switch (code) {
    case ErrorCode::kMalformedJson:
    case ErrorCode::kInvalidHeader:
      return net_http::HTTPStatusCode::BAD_REQUEST;
    case ErrorCode::kJobNotFound:
      return net_http::HTTPStatusCode::NOT_FOUND;
    case ErrorCode::kJobNotCompleted:
    case ErrorCode::kJobAlreadyTerminal:
    case ErrorCode::kJobStillActive:
    case ErrorCode::kIdempotencyInProgress:
      return net_http::HTTPStatusCode::CONFLICT;
    case ErrorCode::kUnknownJobType:
    case ErrorCode::kInvalidJobInput:
    case ErrorCode::kInvalidOptions:
    case ErrorCode::kInvalidCallbackUrl:
    case ErrorCode::kIdempotencyKeyConflict:
      return net_http::HTTPStatusCode::UNPROC_ENTITY;
    case ErrorCode::kInternalError:
      return net_http::HTTPStatusCode::ERROR;
    case ErrorCode::kQueueSaturated:
    case ErrorCode::kShuttingDown:
      return net_http::HTTPStatusCode::SERVICE_UNAV;
  }
  return net_http::HTTPStatusCode::ERROR;
}

// Configuration for wiring JobServiceInterface onto a google/net_http server.
struct JobHttpServerOptions {
  // Base URI path for v1 job endpoints (must start with '/', no trailing '/').
  std::string api_base_path = "/v1";
  // URI path for the liveness/readiness endpoint.
  std::string healthz_path = "/healthz";
  // Maximum accepted HTTP request body size in bytes (e.g. POST /v1/jobs).
  int64_t max_request_body_bytes = 1024 * 1024;  // 1 MiB
  // Handler options passed to net_http::HTTPServerInterface registrations.
  net_http::RequestHandlerOptions request_handler_options;
  // Optional non-owning executor for offloading HTTP handler execution from
  // the net_http I/O thread. If nullptr, handlers run inline on the net_http
  // event executor (appropriate when backed by the fast in-memory JobService).
  net_http::EventExecutor* handler_executor = nullptr;
};

// Pure interface binding JobServiceInterface to google/net_http's
// HTTPServerInterface and ServerRequestInterface.
//
// Routes registered by RegisterOn():
//   POST   <api_base_path>/jobs                 -> HandleSubmitJob
//   GET    <api_base_path>/jobs/{job_id}        -> HandleGetJob
//   GET    <api_base_path>/jobs/{job_id}/result -> HandleGetJobResult
//   POST   <api_base_path>/jobs/{job_id}/cancel -> HandleCancelJob
//   DELETE <api_base_path>/jobs/{job_id}        -> HandleDeleteJob
//   GET    <api_base_path>/job-types            -> HandleListJobTypes
//   GET    <healthz_path>                       -> HandleHealthz
//
// Lifetime & thread-safety:
// - The underlying JobServiceInterface and JobHttpHandlerInterface must outlive
//   the net_http::HTTPServerInterface (WaitForTermination() must complete
//   before destroying either object).
// - All Handle* methods are thread-safe and non-blocking, and always complete
//   `request` via Reply() / ReplyWithStatus().
class JobHttpHandlerInterface {
 public:
  virtual ~JobHttpHandlerInterface() = default;

  JobHttpHandlerInterface(const JobHttpHandlerInterface&) = delete;
  JobHttpHandlerInterface& operator=(const JobHttpHandlerInterface&) = delete;

  // Registers exact-path handlers and a RequestDispatcher on `server` for all
  // v1 job routes and healthz. `server` must be non-null.
  virtual void RegisterOn(net_http::HTTPServerInterface* server) = 0;

  // Individual HTTP endpoint handlers matching the v1 REST API contract.
  // Exposed directly for custom routing or unit testing with fake
  // net_http::ServerRequestInterface instances.
  virtual void HandleSubmitJob(net_http::ServerRequestInterface* request) = 0;
  virtual void HandleGetJob(absl::string_view job_id,
                            net_http::ServerRequestInterface* request) = 0;
  virtual void HandleGetJobResult(
      absl::string_view job_id, net_http::ServerRequestInterface* request) = 0;
  virtual void HandleCancelJob(absl::string_view job_id,
                               net_http::ServerRequestInterface* request) = 0;
  virtual void HandleDeleteJob(absl::string_view job_id,
                               net_http::ServerRequestInterface* request) = 0;
  virtual void HandleListJobTypes(
      net_http::ServerRequestInterface* request) = 0;
  virtual void HandleHealthz(net_http::ServerRequestInterface* request) = 0;

 protected:
  JobHttpHandlerInterface() = default;
};

// Factory for the google/net_http REST/JSON handler adapter (implementation in
// Milestone 1C).
// `job_service` is non-owning and must outlive the returned handler and any
// net_http::HTTPServerInterface registered with it.
std::unique_ptr<JobHttpHandlerInterface> CreateJobHttpHandler(
    JobServiceInterface* job_service,
    const JobHttpServerOptions& options = JobHttpServerOptions{});

}  // namespace job_service

#endif  // JOB_SERVICE_PUBLIC_JOB_HTTP_SERVER_H_
