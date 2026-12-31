// Objects in files: "DGDATA", eight hexadecimal digits of the CRC32, then the text, each byte moved. The function
// name is in the binary.
#pragma once
#include "file_system.h"
#include <cstdio>
#include <stdexcept>
#include "logger.h"
#include "save_archive.h"
#include "string_helper.h"

// The class names are in the binary.
class IEncryption {
public:
  IEncryption(const std::string &name, const int &version);
  virtual ~IEncryption();
  virtual void Encrypt(char *data, unsigned long size) = 0;
  virtual void Decrypt(char *data, unsigned long size) = 0;
  std::string name;                       // +0x8
  int version;                            // +0x20
};

class CStephenEncryption : public IEncryption {
public:
  CStephenEncryption();                                    // 0xc789f8
  virtual ~CStephenEncryption();                           // 0xc78a98
  virtual void Encrypt(char *data, unsigned long size);    // 0xc78ac0
  virtual void Decrypt(char *data, unsigned long size);    // 0xc78b80
};

unsigned Crc32(const char *data, unsigned long size);      // 0xca5f34

// Log text of the original build; it holds a path on the developer's computer, so it isn't written out here.
extern __attribute__((visibility("hidden"))) const char kArchiveUtilitiesPath[];

template <class Obj> bool JSONArchive::Deserialize(Obj &object, const std::string &text, bool versioned) {
  JSONInArchive &in = static_cast<JSONInArchive &>(*this);
  try {
    in.SetText(text);
    if (versioned) in.Load(version);
    in.Load(object);
    return true;
  } catch (std::exception &) {
    return false;
  }
}

template <class Obj> bool JSONArchive::Serialize(const Obj &object, const float &v, std::string &text) {
  JSONOutArchive &out = static_cast<JSONOutArchive &>(*this);
  version = v;
  Clear();
  try {
    if (v >= 0) {
      out.BeginObject();
      out.Field(Named("version", version));
    }
    out.Save(object);
    text = Text();
    return true;
  } catch (std::exception &) {
    return false;
  }
}

template <class Archive, class Obj> bool decrypt_and_deserialize(Obj &object, std::string text, bool versioned) {
  if (text.substr(0, 6) == "DGDATA") {
    unsigned crc;
    sscanf(text.substr(6, 8).c_str(), "%x", &crc);
    CStephenEncryption encryption;
    text = text.substr(14);
    encryption.Decrypt(const_cast<char *>(text.data()), text.size());
    if (Crc32(text.data(), text.size()) != crc) {
      Logger::Get().Log(kArchiveUtilitiesPath, __PRETTY_FUNCTION__, 254, "Invalid File");
      return false;
    }
  }
  Archive archive;
  return archive.Deserialize(object, text, versioned);
}

template <class Archive, class Obj> bool serialize_and_encrypt(const Obj &object, std::string &text) {
  Archive archive;
  float version = 1;
  if (archive.Serialize(object, version, text)) {
    int crc = Crc32(text.data(), unsigned(text.size()));
    std::string header = "DGDATA";
    header += StringHelper::Format("%08x", crc);
    CStephenEncryption encryption;
    encryption.Encrypt(const_cast<char *>(text.data()), text.size());
    text = header + text;
    return true;
  }
  return false;
}

// From a file; `decrypt_and_deserialize` above does the work.
template <class Archive, class Obj> bool decrypt_and_deserialize(Obj &object, IFile *file, bool versioned) {
  if (!file) return false;
  std::string text;
  file->ReadAll(text);
  return decrypt_and_deserialize<Archive>(object, text, versioned);
}

template <class Archive, class Obj>
bool decrypt_and_deserialize(Obj &object, class CBaseFileIO *const files, const std::string &path, CFilePolicy &policy, bool versioned) {
  if (!files) {
    Logger::Get().Log(kArchiveUtilitiesPath, __PRETTY_FUNCTION__, 201,
                      "Couldn't load file %s: No file manager has been set in CJSONWrapper instance.", path.c_str());
    return false;
  }
  IFile *file = files->OpenFile(path, policy, 1);
  if (!file) return false;
  bool ok = decrypt_and_deserialize<Archive>(object, file, versioned);
  delete file;
  return ok;
}

template <class Archive, class Obj> bool serialize_and_encrypt(const Obj &object, IFile *file) {
  if (!file) return false;
  Archive archive;  // not used
  std::string text;
  if (serialize_and_encrypt<Archive>(object, text)) return file->WriteAll(text, 0);
  return false;
}

template <class Archive, class Obj>
void serialize_and_encrypt(const Obj &object, CBaseFileIO *files, const std::string &path, const CFilePolicy &policy) {
  if (files->Exists(path, policy)) files->FileDelete(path, policy);
  IFile *file = files->OpenFile(path, policy, 2);
  if (file) {
    serialize_and_encrypt<Archive>(object, file);
    delete file;
  }
}
