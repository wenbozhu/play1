workspace(name = "play1_job_service")

load("@bazel_tools//tools/build_defs/repo:git.bzl", "git_repository")

git_repository(
    name = "net_http",
    commit = "6ea3caad27fbfe0612f1fe4f3cc6a739284865f4",
    remote = "https://github.com/google/net_http.git",
)

load("@net_http//bazel:net_http_deps.bzl", "net_http_deps")

net_http_deps()

load("@net_http//bazel:extra_deps.bzl", "net_http_extra_deps")

net_http_extra_deps()
