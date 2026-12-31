// hashlib++ 0.3.4, as far as the game uses it.
#pragma once
#include <stdint.h>
#include <string>

struct HL_MD5_CTX {
  unsigned long state[4];
  unsigned long count[2];
  unsigned char buffer[64];
};
class MD5;
class hashwrapper {
protected:
  virtual std::string hashIt() = 0;
  virtual std::string convToString(unsigned char *data) = 0;
  virtual void updateContext(unsigned char *data, unsigned int len) = 0;
  virtual void resetContext() = 0;
  std::string teststring;

public:
  hashwrapper() {}
  virtual ~hashwrapper() {}
  virtual std::string getHashFromString(std::string text) {
    resetContext();
    updateContext((unsigned char *)text.c_str(), text.length());
    return hashIt();
  }
};
class md5wrapper : public hashwrapper {
public:
  md5wrapper();           // 0x8887b8
  virtual ~md5wrapper();  // 0x888848
protected:
  virtual std::string hashIt();
  virtual std::string convToString(unsigned char *data);
  virtual void updateContext(unsigned char *data, unsigned int len);
  virtual void resetContext();
  MD5 *md5;
  HL_MD5_CTX ctx;
};
struct HL_SHA1_CTX {
  unsigned int hash[5];
  unsigned int lengthLow, lengthHigh;
  int16_t index;
  unsigned char block[64];
  int computed;
  int corrupted;
};
class SHA1;
class sha1wrapper : public hashwrapper {
public:
  sha1wrapper();           // 0x8890c0
  virtual ~sha1wrapper();  // 0x889150
protected:
  virtual std::string hashIt();
  virtual std::string convToString(unsigned char *data);
  virtual void updateContext(unsigned char *data, unsigned int len);
  virtual void resetContext();
  SHA1 *sha1;
  HL_SHA1_CTX context;
};
