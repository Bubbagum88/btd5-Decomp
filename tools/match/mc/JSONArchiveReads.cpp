// Reading named values: one copy of the same code per type. SavedVersion is our name.
// MATCH 0x678308 _ZN13JSONInArchive5FieldINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEERS_RK10NamedValueIT_E
// MATCH 0x678c00 _ZN13JSONInArchive5FieldIiEERS_RK10NamedValueIT_E
// MATCH 0x6794f8 _ZN13JSONInArchive5FieldIjEERS_RK10NamedValueIT_E
// MATCH 0x69ee88 _ZN13JSONInArchive5FieldIbEERS_RK10NamedValueIT_E
// MATCH 0x69f780 _ZN13JSONInArchive5FieldImEERS_RK10NamedValueIT_E
// MATCH 0x749298 _ZN13JSONInArchive5FieldIlEERS_RK10NamedValueIT_E
// MATCH 0x7d6884 _ZN13JSONInArchive5FieldIfEERS_RK10NamedValueIT_E
// MATCH 0x810aac _ZN13JSONInArchive5FieldI12SavedVersionEERS_RK10NamedValueIT_E
// MATCH 0x8393e0 _ZN13JSONInArchive4LoadI12SavedVersionEEvRT_
// MATCH 0x839574 _ZN12SavedVersion9SerializeI13JSONInArchiveEEvRT_S3_
// MATCH 0x677558 _ZN11JSONArchive11LeaveObjectEv
// MATCH 0x67772c _ZN11JSONArchive10LeaveArrayEv
#include "save_archive.h"
#include "profile_parts.h"


template <class A> void SavedVersion::Serialize(A &a, A &) {
  a.Field(NamedValue<int>("Major", major));
  a.Field(NamedValue<int>("Minor", minor));
  a.Field(NamedValue<int>("Revision", revision));
}

template JSONInArchive &JSONInArchive::Field(const NamedValue<std::string> &);
template JSONInArchive &JSONInArchive::Field(const NamedValue<int> &);
template JSONInArchive &JSONInArchive::Field(const NamedValue<unsigned> &);
template JSONInArchive &JSONInArchive::Field(const NamedValue<bool> &);
template JSONInArchive &JSONInArchive::Field(const NamedValue<unsigned long> &);
template JSONInArchive &JSONInArchive::Field(const NamedValue<long> &);
template JSONInArchive &JSONInArchive::Field(const NamedValue<float> &);
template JSONInArchive &JSONInArchive::Field(const NamedValue<SavedVersion> &);
