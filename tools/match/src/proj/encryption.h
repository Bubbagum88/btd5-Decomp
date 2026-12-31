// How files are encrypted. Class names are in the binary, the rest are ours.
#pragma once
#include <cstddef>
#include <string>

class IEncryption {
public:
  IEncryption(const std::string &name, const int &version);  // 0x839de8
  virtual ~IEncryption();
  virtual void Encrypt(unsigned char *data, size_t length) = 0;
  virtual void Decrypt(unsigned char *data, size_t length) = 0;

private:
  std::string name;  // +0x8
  int version;       // +0x20
};

class CStephenEncryption : public IEncryption {
public:
  CStephenEncryption();                                       // 0x8397f8
  virtual ~CStephenEncryption();
  virtual void Encrypt(unsigned char *data, size_t length);  // 0x839898
  virtual void Decrypt(unsigned char *data, size_t length);  // 0x839b28
};
