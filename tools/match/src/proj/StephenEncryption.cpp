// BTD5
// MATCH 0x8397cc _GLOBAL__sub_I_StephenEncryption.cpp
// MATCH 0x8397f8 _ZN18CStephenEncryptionC2Ev
// MATCH 0x83987c _ZN18CStephenEncryptionD2Ev
// MATCH 0x839880 _ZN18CStephenEncryptionD0Ev
// MATCH 0x839898 _ZN18CStephenEncryption7EncryptEPhm
// MATCH 0x839b28 _ZN18CStephenEncryption7DecryptEPhm
// The encryption of the profile and of the game's data files.
#include <boost/system/error_code.hpp>
#include "encryption.h"

CStephenEncryption::CStephenEncryption() : IEncryption("StephenEncryption", 1) {}

CStephenEncryption::~CStephenEncryption() {}

void CStephenEncryption::Encrypt(unsigned char *data, size_t length) {
  for (size_t i = 0; i < length; ++i) data[i] = data[i] + (i % 6 + 21);
}

void CStephenEncryption::Decrypt(unsigned char *data, size_t length) {
  for (size_t i = 0; i < length; ++i) data[i] = data[i] - (i % 6 + 21);
}
