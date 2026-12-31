// The hashlib++ library (hashwrapper.h, md5wrapper.h), as far as the game's code uses it inline.
#pragma once
#include <string>

class hashwrapper {
protected:
  virtual std::string hashIt() = 0;
  virtual std::string convToString(unsigned char *data) = 0;
  virtual void updateContext(unsigned char *data, unsigned int len) = 0;
  virtual void resetContext() = 0;
  virtual std::string getTestHash() = 0;
  std::string teststring;

public:
  virtual ~hashwrapper() {}
  virtual std::string getHashFromString(std::string text) {
    resetContext();
    updateContext((unsigned char *)text.c_str(), text.length());
    return hashIt();
  }
};

class md5wrapper : public hashwrapper {
public:
  md5wrapper();                                                                  // 0x8887b8
  virtual ~md5wrapper();                                                         // 0x888848

protected:
  virtual std::string hashIt();
  virtual std::string convToString(unsigned char *data);
  virtual void updateContext(unsigned char *data, unsigned int len);
  virtual void resetContext();
  virtual std::string getTestHash();
  char unknown20[0x78];
};
