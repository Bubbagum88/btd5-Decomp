// Reading named values: one copy of the same code per type. SavedVersion is our name.
// MATCH 0x678308 _ZN13JSONInArchive4ReadINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEERS_RK10NamedValueIT_E
// MATCH 0x678c00 _ZN13JSONInArchive4ReadIiEERS_RK10NamedValueIT_E
// MATCH 0x6794f8 _ZN13JSONInArchive4ReadIjEERS_RK10NamedValueIT_E
// MATCH 0x69ee88 _ZN13JSONInArchive4ReadIbEERS_RK10NamedValueIT_E
// MATCH 0x69f780 _ZN13JSONInArchive4ReadImEERS_RK10NamedValueIT_E
// MATCH 0x749298 _ZN13JSONInArchive4ReadIlEERS_RK10NamedValueIT_E
// MATCH 0x7d6884 _ZN13JSONInArchive4ReadIfEERS_RK10NamedValueIT_E
// MATCH 0x810aac _ZN13JSONInArchive4ReadI12SavedVersionEERS_RK10NamedValueIT_E
// MATCH 0x8393e0 _ZN13JSONInArchive4LoadI12SavedVersionEEvRT_
// MATCH 0x839574 _ZN12SavedVersion9SerializeI13JSONInArchiveEEvRT_S3_
// MATCH 0x677558 _ZN13JSONInArchive11LeaveObjectEv
// MATCH 0x67772c _ZN13JSONInArchive10LeaveArrayEv
#include "json_archive.h"

struct SavedVersion {
  int major, minor, revision;
  template <class A> void Serialize(A &a, A &) {
    a.Read(NamedValue<int>("Major", major));
    a.Read(NamedValue<int>("Minor", minor));
    a.Read(NamedValue<int>("Revision", revision));
  }
};

template JSONInArchive &JSONInArchive::Read(const NamedValue<std::string> &);
template JSONInArchive &JSONInArchive::Read(const NamedValue<int> &);
template JSONInArchive &JSONInArchive::Read(const NamedValue<unsigned> &);
template JSONInArchive &JSONInArchive::Read(const NamedValue<bool> &);
template JSONInArchive &JSONInArchive::Read(const NamedValue<unsigned long> &);
template JSONInArchive &JSONInArchive::Read(const NamedValue<long> &);
template JSONInArchive &JSONInArchive::Read(const NamedValue<float> &);
template JSONInArchive &JSONInArchive::Read(const NamedValue<SavedVersion> &);
