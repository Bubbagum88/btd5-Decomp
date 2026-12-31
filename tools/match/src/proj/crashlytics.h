// Google's C++ interface to Crashlytics (crashlytics.h of the Android NDK package), written again from the binary:
// the names of the namespaces, of Log, SetUserId, SetCustomKey and __crashlytics_context are in it, the rest is ours.
#pragma once
#include <dlfcn.h>
#include <functional>
#include <memory>

namespace firebase {
namespace crashlytics {
namespace detail {

struct __crashlytics_unspecified;
typedef __crashlytics_unspecified *(*initialize_t)();
typedef void (*set_t)(__crashlytics_unspecified *, const char *, const char *);
typedef void (*log_t)(__crashlytics_unspecified *, const char *);
typedef void (*set_user_id_t)(__crashlytics_unspecified *, const char *);
typedef void (*dispose_t)(__crashlytics_unspecified **);

struct __crashlytics_context {
  set_t set;
  log_t log;
  set_user_id_t set_user_id;
  __crashlytics_unspecified *ctx;
  dispose_t dispose;
};

__attribute__((always_inline)) inline __crashlytics_context *Load() {
  void *lib = dlopen("libcrashlytics.so", RTLD_LAZY | RTLD_LOCAL);
  if (!lib) return nullptr;
  initialize_t initialize = (initialize_t)dlsym(lib, "external_api_initialize");
  if (!initialize) return nullptr;
  set_t set = (set_t)dlsym(lib, "external_api_set");
  if (!set) return nullptr;
  log_t log = (log_t)dlsym(lib, "external_api_log");
  if (!log) return nullptr;
  dispose_t dispose = (dispose_t)dlsym(lib, "external_api_dispose");
  if (!dispose) return nullptr;
  set_user_id_t set_user_id = (set_user_id_t)dlsym(lib, "external_api_set_user_id");
  if (!set_user_id) return nullptr;
  __crashlytics_unspecified *ctx = initialize();
  if (!ctx) return nullptr;
  return new __crashlytics_context{set, log, set_user_id, ctx, dispose};
}

__attribute__((always_inline)) inline __crashlytics_context *Context() {
  static std::unique_ptr<__crashlytics_context> context(Load());
  return context.get();
}

__attribute__((always_inline)) inline void Do(std::function<void(const __crashlytics_context *)> f) {
  __crashlytics_context *context = Context();
  if (context) f(context);
}

}  // namespace detail

inline bool Initialize() { return detail::Context() != nullptr; }

inline void SetCustomKey(const char *key, const char *value) {
  detail::Do([&](const detail::__crashlytics_context *context) { context->set(context->ctx, key, value); });
}
inline void Log(const char *text) {
  detail::Do([&](const detail::__crashlytics_context *context) { context->log(context->ctx, text); });
}
inline void SetUserId(const char *id) {
  detail::Do([&](const detail::__crashlytics_context *context) { context->set_user_id(context->ctx, id); });
}

}  // namespace crashlytics
}  // namespace firebase
