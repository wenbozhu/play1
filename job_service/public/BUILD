package(default_visibility = ["//visibility:public"])

licenses(["notice"])

cc_library(
    name = "job_types",
    hdrs = ["job_types.h"],
    deps = [
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/time",
        "@com_google_absl//absl/types:optional",
    ],
)

cc_library(
    name = "job_handler",
    hdrs = ["job_handler.h"],
    deps = [
        ":job_types",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/time",
        "@com_google_absl//absl/types:optional",
    ],
)

cc_library(
    name = "webhook_dispatcher",
    hdrs = ["webhook_dispatcher.h"],
    deps = [
        ":job_types",
        "@com_google_absl//absl/time",
        "@com_google_absl//absl/types:optional",
    ],
)

cc_library(
    name = "job_service_api",
    hdrs = ["job_service.h"],
    deps = [
        ":job_handler",
        ":job_types",
        ":webhook_dispatcher",
        "@com_google_absl//absl/time",
    ],
)

cc_library(
    name = "job_http_server_api",
    hdrs = ["job_http_server.h"],
    deps = [
        ":job_service_api",
        ":job_types",
        "@com_google_absl//absl/strings",
        "@net_http//net_http/public:shared_files",
        "@net_http//net_http/server/public:http_server_api",
    ],
)

cc_test(
    name = "api_compile_test",
    srcs = ["api_compile_test.cc"],
    deps = [
        ":job_handler",
        ":job_http_server_api",
        ":job_service_api",
        ":job_types",
        ":webhook_dispatcher",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/time",
        "@com_google_absl//absl/types:optional",
        "@net_http//net_http/public:shared_files",
    ],
)
