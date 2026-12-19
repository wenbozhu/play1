#ifndef JOB_SERVICE_PUBLIC_WEBHOOK_DISPATCHER_H_
#define JOB_SERVICE_PUBLIC_WEBHOOK_DISPATCHER_H_

#include <functional>
#include <memory>
#include <string>

#include "absl/time/time.h"
#include "absl/types/optional.h"
#include "job_service/public/job_types.h"

namespace job_service {

// Configuration for the Phase 1 HTTP webhook dispatcher.
struct WebhookDispatcherOptions {
  // Maximum total delivery attempts per terminal job event.
  int max_attempts = limits::kDefaultWebhookMaxAttempts;
  // Per-attempt HTTP POST timeout.
  absl::Duration request_timeout =
      absl::Seconds(limits::kDefaultWebhookTimeoutSeconds);
  // Initial delay before retrying a transient delivery failure.
  absl::Duration initial_backoff = absl::Seconds(2);
  double backoff_multiplier = 2.0;
  // Dedicated background threads for outbound webhook delivery so slow or
  // unreachable callback endpoints never block job execution workers.
  int num_worker_threads = 2;
};

// Snapshot of a single terminal event to deliver via HTTP POST.
struct WebhookDeliveryRequest {
  CallbackConfig config;
  WebhookPayload payload;
};

// Outcome reported after each delivery attempt.
struct WebhookAttemptResult {
  // True if the receiver returned any HTTP 2xx response.
  bool delivered = false;
  // True if the failure is transient (network error, timeout, 408, 429, 5xx)
  // and another retry attempt has been scheduled.
  bool retryable = false;
  // 1-based attempt number.
  int attempt_number = 0;
  absl::optional<int> http_status;
  absl::Time attempted_at;
  absl::optional<absl::Time> next_attempt_at;
  absl::optional<std::string> error_message;
};

// Invoked after each delivery attempt so JobService can update in-memory
// CallbackDelivery status visible on GET /v1/jobs/{job_id}.
using WebhookStatusCallback = std::function<void(const WebhookAttemptResult&)>;

// Pure interface for asynchronous push delivery of terminal job events.
// Phase 1 keeps delivery simple for client receivers: a plain JSON HTTP POST
// with X-Job-Event, X-Job-Id, X-Delivery-Id, and any optional static headers.
//
// Implementations must be thread-safe.
class WebhookDispatcherInterface {
 public:
  virtual ~WebhookDispatcherInterface() = default;

  WebhookDispatcherInterface(const WebhookDispatcherInterface&) = delete;
  WebhookDispatcherInterface& operator=(const WebhookDispatcherInterface&) =
      delete;

  // Enqueues a terminal event for asynchronous delivery. Must be non-blocking.
  // `on_attempt` may be invoked multiple times (once per attempt) from
  // dispatcher background threads.
  virtual void Enqueue(WebhookDeliveryRequest request,
                       WebhookStatusCallback on_attempt) = 0;

  // Stops accepting new deliveries and waits for in-flight attempts to finish
  // or cancel. Safe to call multiple times.
  virtual void Shutdown() = 0;

 protected:
  WebhookDispatcherInterface() = default;
};

// Factory for the default HTTP POST webhook dispatcher (implementation in
// Milestone 1C).
std::unique_ptr<WebhookDispatcherInterface> CreateHttpWebhookDispatcher(
    const WebhookDispatcherOptions& options = WebhookDispatcherOptions{});

}  // namespace job_service

#endif  // JOB_SERVICE_PUBLIC_WEBHOOK_DISPATCHER_H_
