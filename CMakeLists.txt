cmake_minimum_required(VERSION 3.16)
project(play1_job_service LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(JOB_SERVICE_BUILD_TESTS "Build job_service tests" ON)

# Abseil (system package via find_package, e.g. libabsl-dev on Debian/Ubuntu)
find_package(absl REQUIRED)

# google/net_http (fetched automatically unless NET_HTTP_SOURCE_DIR is provided)
set(NET_HTTP_SOURCE_DIR "" CACHE PATH "Optional local checkout of google/net_http")
if(NET_HTTP_SOURCE_DIR STREQUAL "")
  include(FetchContent)
  FetchContent_Declare(
    google_net_http
    GIT_REPOSITORY https://github.com/google/net_http.git
    GIT_TAG 6ea3caad27fbfe0612f1fe4f3cc6a739284865f4
    GIT_SHALLOW TRUE
  )
  FetchContent_GetProperties(google_net_http)
  if(NOT google_net_http_POPULATED)
    FetchContent_Populate(google_net_http)
  endif()
  set(NET_HTTP_ROOT "${google_net_http_SOURCE_DIR}")
else()
  set(NET_HTTP_ROOT "${NET_HTTP_SOURCE_DIR}")
endif()

# Header-only target exposing google/net_http's public HTTP server API.
add_library(net_http_server_api INTERFACE)
add_library(net_http::http_server_api ALIAS net_http_server_api)
target_include_directories(net_http_server_api INTERFACE "${NET_HTTP_ROOT}")
target_link_libraries(net_http_server_api INTERFACE
  absl::strings
  absl::time
)

if(JOB_SERVICE_BUILD_TESTS)
  enable_testing()
endif()

add_subdirectory(job_service/public)
