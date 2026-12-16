# Asynchronous Job Submission System (C++ / `google/net_http`)

This repository contains the demo asynchronous job submission service built in C++ on top of [`google/net_http`](https://github.com/google/net_http).

## Milestone 1A — Formal C++ Job Service API

The public C++ interface lives under `job_service/public/` and maps 1:1 to the `v1` JSON REST API specification:

| Header | Responsibility |
|---|---|
| `job_service/public/job_types.h` | Domain & wire-model types (`JobRecord`, `JobResult`, `JobOptions`, `RetryPolicy`, `CallbackConfig`, `CallbackDelivery`, `JobProgress`, `JobError`, `ServiceError`, `ServiceResult<T>`, request/response structs, enums, and option bounds). |
| `job_service/public/job_handler.h` | Pluggable typed job handler interface (`JobHandler`, `JobExecutionContext`, `JobExecutionOutcome`). |
| `job_service/public/webhook_dispatcher.h` | Asynchronous push delivery interface (`WebhookDispatcherInterface`) for simplified Phase 1 JSON HTTP `POST` callbacks. |
| `job_service/public/job_service.h` | Core in-process service interface (`JobServiceInterface`) and `JobServiceOptions`. |
| `job_service/public/job_http_server.h` | `google/net_http` integration (`JobHttpHandlerInterface`, `JobHttpServerOptions`, `ErrorCodeToHttpStatus`) binding `JobServiceInterface` onto `net_http::HTTPServerInterface` and `net_http::ServerRequestInterface`. |

### REST-to-C++ Mapping

| REST Endpoint | `JobHttpHandlerInterface` | `JobServiceInterface` |
|---|---|---|
| `POST /v1/jobs` | `HandleSubmitJob` | `SubmitJob(SubmitJobRequest)` |
| `GET /v1/jobs/{job_id}` | `HandleGetJob` | `GetJob(GetJobRequest)` |
| `GET /v1/jobs/{job_id}/result` | `HandleGetJobResult` | `GetJobResult(GetJobResultRequest)` |
| `POST /v1/jobs/{job_id}/cancel` | `HandleCancelJob` | `CancelJob(CancelJobRequest)` |
| `DELETE /v1/jobs/{job_id}` | `HandleDeleteJob` | `DeleteJob(DeleteJobRequest)` |
| `GET /v1/job-types` | `HandleListJobTypes` | `ListJobTypes()` |
| `GET /healthz` | `HandleHealthz` | `IsHealthy()` |

### Build & Verify API Headers

With Bazel:

```bash
bazel test //job_service/public:api_compile_test
```
