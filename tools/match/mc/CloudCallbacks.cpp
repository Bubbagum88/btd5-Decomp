// What happens after the profile was sent. The parameters that nobody uses are guesses.
// MATCH 0x6b35a4 _ZN14UploadCallbackC2EP11GameSystems
// MATCH 0x6b35ac _ZN14UploadCallbackclEbRK6NKFileRKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEPK7NKError
// MATCH 0x6b3748 _ZN22UploadConflictCallbackC2EP11GameSystems
// MATCH 0x6b3750 _ZN22UploadConflictCallbackclERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK6NKFileS8_N5boost8functionIFviEEE
// MATCH 0x6b3620 _ZN22ProfileUploadCompletedC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEbPK7NKError
// MATCH 0x6b389c _ZN23ProfileUploadConflictedC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_N5boost8functionIFviEEE
#include <boost/function.hpp>
#include "cloud.h"

UploadCallback::UploadCallback(GameSystems *s) : systems(s) {}
void UploadCallback::operator()(bool ok, const NKFile &, const std::string &id, const NKError *error) {
  systems->bus->Post(new ProfileUploadCompleted(id, ok, error));
}
UploadConflictCallback::UploadConflictCallback(GameSystems *s) : systems(s) {}
void UploadConflictCallback::operator()(const std::string &a, const NKFile &, const std::string &b, ResolveConflict resolve) {
  systems->bus->Later(new ProfileUploadConflicted(a, b, resolve));
}

ProfileUploadCompleted::ProfileUploadCompleted(const std::string &i, bool o, const NKError *e)
    : id(i), ok(o), error(e ? *e : NKError()) {}
ProfileUploadConflicted::ProfileUploadConflicted(const std::string &a, const std::string &b, ResolveConflict r)
    : local(a), remote(b), resolve(r) {}
