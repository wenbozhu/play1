add_library(job_types INTERFACE)
add_library(job_service::job_types ALIAS job_types)
target_include_directories(job_types INTERFACE "${PROJECT_SOURCE_DIR}")
target_link_libraries(job_types INTERFACE
  absl::optional
  absl::strings
  absl::time
)

add_library(job_handler INTERFACE)
add_library(job_service::job_handler ALIAS job_handler)
target_link_libraries(job_handler INTERFACE
  job_service::job_types
)

add_library(webhook_dispatcher INTERFACE)
add_library(job_service::webhook_dispatcher ALIAS webhook_dispatcher)
target_link_libraries(webhook_dispatcher INTERFACE
  job_service::job_types
)

add_library(job_service_api INTERFACE)
add_library(job_service::job_service_api ALIAS job_service_api)
target_link_libraries(job_service_api INTERFACE
  job_service::job_handler
  job_service::job_types
  job_service::webhook_dispatcher
)

add_library(job_http_server_api INTERFACE)
add_library(job_service::job_http_server_api ALIAS job_http_server_api)
target_link_libraries(job_http_server_api INTERFACE
  job_service::job_service_api
  job_service::job_types
  net_http::http_server_api
)

if(JOB_SERVICE_BUILD_TESTS)
  add_executable(api_compile_test api_compile_test.cc)
  target_link_libraries(api_compile_test PRIVATE
    job_service::job_http_server_api
  )
  target_compile_options(api_compile_test PRIVATE -Wall -Wextra -Werror)
  add_test(NAME api_compile_test COMMAND api_compile_test)
endif()
