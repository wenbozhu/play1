# Asynchronous Job Submission System (C++ / `google/net_http`)

This repository contains the demo asynchronous job submission service built in C++ with CMake on top of [`google/net_http`](https://github.com/google/net_http).

## Formal C++ Job Service API (Review PR)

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

### Build & Verify API Headers (CMake)

Prerequisites: CMake >= 3.16, a C++17 compiler, and Abseil (`libabsl-dev` on Debian/Ubuntu). `google/net_http` is fetched automatically via CMake `FetchContent` (or pass `-DNET_HTTP_SOURCE_DIR=/path/to/net_http` to use a local checkout).

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
