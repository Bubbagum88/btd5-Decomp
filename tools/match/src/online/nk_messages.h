// What the game sends to Ninja Kiwi's servers and gets back, and how it is written as JSON. The response types are named in the binary,
// the request types follow the same pattern (names chosen).
#pragma once
#include <stdint.h>
#include <map>
#include <string>
#include <vector>
#include <json/json.h>
#define JSON_SPIRIT_MVALUE_ENABLED
#include <json_spirit_value.h>
#include "json_wrapper.h"

struct SNKSession {
  SNKSession();  // 0x810304
  std::string token;
  long expires;    // +0x18
};

struct NKRequestAuth {
  std::string session;  // +0x0
  std::string device;   // +0x18
  int appID;            // +0x30
  int skuID;            // +0x34
};
struct NKMessageRequest {
  NKRequestAuth auth;  // +0x0
  std::string data;    // +0x38
  std::string sig;     // +0x50
  std::string nonce;   // +0x68
};

struct NKRequestUtilityTime {};
struct NKResponseUtilityTimeDate { uint64_t time; };
struct NKResponseUtilityTime { NKResponseUtilityTimeDate date; };

// What a request starts with; an answer starts empty (NKResponseStorageSaveStorageStorageOptions).
struct NKStorageOptions {
  NKStorageOptions() : isPublic(false), compress(false), decode(false), reducedRedundancy(false), expiresIn(0), render("plain"), contentType("application/json"), stephen(false) {}
  bool isPublic;             // +0x0
  bool compress;             // +0x1
  bool decode;               // +0x2
  bool reducedRedundancy;    // +0x3
  uint64_t expiresIn;        // +0x8
  std::string render;        // +0x10
  std::string contentType;   // +0x28
  bool stephen;              // +0x40, the game's own encryption
};
struct NKRequestStorageSaveStorageOptions : NKStorageOptions {};
struct NKRequestStorageSaveStorage {
  std::string filename;                        // +0x0
  std::string data;                            // +0x18
  NKRequestStorageSaveStorageOptions options;  // +0x30
};
struct NKResponseStorageSaveStorageStorageOptions {
  bool isPublic;             // +0x0
  bool compress;             // +0x1
  bool decode;               // +0x2
  bool reducedRedundancy;    // +0x3
  uint64_t expiresIn;        // +0x8
  std::string render;        // +0x10
  std::string contentType;   // +0x28
  bool stephen;              // +0x40, the game's own encryption
};
struct NKResponseStorageSaveStorage {
  std::string filename;                                       // +0x0
  std::string data;                                           // +0x18
  bool success;                                               // +0x30
  NKResponseStorageSaveStorageStorageOptions storageOptions;  // +0x38
  std::string url;                                            // +0x80
  std::string etag;                                           // +0x98
};
struct NKResponseStorageSave { NKResponseStorageSaveStorage storage; };

struct NKRequestStorageLoadStorage {
  std::string filename;  // +0x0
  std::string owner;     // +0x18
  bool includeBody;      // +0x30
};
struct NKResponseStorageLoadStorageStorageOptions {
  bool isPublic;            // +0x0
  bool compress;            // +0x1
  bool decode;              // +0x2
  bool reducedRedundancy;   // +0x3
  std::string contentType;  // +0x8
  std::string render;       // +0x20
  bool stephen;             // +0x38
  uint64_t expiresIn;       // +0x40
};
struct NKResponseStorageLoadStorage {
  std::string filename;                                       // +0x0
  std::string data;                                           // +0x18
  bool success;                                               // +0x30
  NKResponseStorageLoadStorageStorageOptions storageOptions;  // +0x38
  std::string url;                                            // +0x80
  std::string etag;                                           // +0x98
};
struct NKResponseStorageLoad { NKResponseStorageLoadStorage storage; };

struct NKRequestStorageUploadStorageOptions : NKStorageOptions {};
struct NKRequestStorageUploadStorage {
  std::string filename;                          // +0x0
  std::string data;                              // +0x18
  NKRequestStorageUploadStorageOptions options;  // +0x30
  std::string storageEngine;                     // +0x78
  uint64_t maximumBufferDuration;                // +0x90
};

struct NKRequestStorageSave { std::string identifier; std::string data; };
struct NKRequestStorageLoad { std::string identifier; };

struct NKRequestUserLinkGoogleplayIds { std::string accessToken; std::string googleplayID; };
struct NKResponseUserLinkGoogleplayIds {};

struct NKRequestPaymentVerifyAndroid {
  std::string itemid;             // +0x0
  bool isRestore;                 // +0x18
  bool isSubscription;            // +0x19
  std::string identifier;         // +0x20
  std::string receipt;            // +0x38
  std::string signature;          // +0x50
  std::string currency;           // +0x68
  uint64_t price;                 // +0x80
  std::string nexusCreator;       // +0x88
};
struct NKResponsePaymentVerifyAndroidReceipt { bool valid; };
struct NKResponsePaymentVerifyAndroid { NKResponsePaymentVerifyAndroidReceipt receipt; };

struct NKMessageErrorDetails { std::string reason; std::string fix; };
struct NKMessageError {
  std::string type;               // +0x0
  NKMessageErrorDetails details;  // +0x18
};
struct NKMessageResponse {
  NKMessageError error;  // +0x0
  std::string data;      // +0x48
  std::string sig;       // +0x60
};

struct NKEndpointFileOptions { bool isPublic, compress, decode, reducedRedundancy; };
struct NKMessageResponseFileStorage {
  std::string filename;           // +0x0
  std::string data;               // +0x18
  bool success;                   // +0x30
  std::string url;                // +0x38
  std::string etag;               // +0x50
  NKEndpointFileOptions options;  // +0x68
  uint64_t unknown70;
};
struct NKMessageResponseFile {
  NKMessageResponseFileStorage storage;
  // Written out in the source: the compiler keeps the moves of the strings apart (0x7ee7d4).
  NKMessageResponseFile() = default;
  NKMessageResponseFile(const NKMessageResponseFile &) = default;
  NKMessageResponseFile &operator=(const NKMessageResponseFile &) = default;
  NKMessageResponseFile &operator=(NKMessageResponseFile &&) = default;
};

struct NKRequestPushRegister {
  std::string accessToken;                 // +0x0
  std::map<std::string, uint64_t> cohort;  // +0x18
  std::string identifier;                  // +0x30
};
struct NKResponsePushRegister { bool success; };

namespace NKJSON {
void Write(const NKRequestAuth &message, json_spirit::mObject &object);                        // 0x7f7178
void Write(const NKMessageRequest &message, json_spirit::mObject &object);                     // 0x7f762c
void Write(const NKRequestStorageSaveStorageOptions &message, json_spirit::mObject &object);   // 0x7f83e0
void Write(const NKRequestStorageSaveStorage &message, json_spirit::mObject &object);          // 0x7f8c68
void Write(const NKRequestStorageSave &message, json_spirit::mObject &object);                 // 0x7f9ad8
void Write(const NKRequestStorageUploadStorageOptions &message, json_spirit::mObject &object); // 0x7f9d50
void Write(const NKRequestStorageUploadStorage &message, json_spirit::mObject &object);        // 0x7fa5d8
void Write(const NKRequestStorageLoadStorage &message, json_spirit::mObject &object);          // 0x7fac04
void Write(const NKRequestStorageLoad &message, json_spirit::mObject &object);                 // 0x7faf84
void Write(const NKRequestUserLinkGoogleplayIds &message, json_spirit::mObject &object);       // 0x7fbc2c
void Write(const NKRequestPaymentVerifyAndroid &message, json_spirit::mObject &object);        // 0x7fbec0

void Write(const NKRequestUtilityTime &message, json_spirit::mObject &object);  // 0x7f80dc
const bool TryParse(NKResponseUtilityTimeDate &message, const json_spirit::mObject &object);                  // 0x7f80e0
const bool TryParse(NKResponseUtilityTime &message, const json_spirit::mObject &object);                      // 0x7f81e4
const bool TryParse(NKResponseStorageSaveStorageStorageOptions &message, const json_spirit::mObject &object); // 0x7f9080
const bool TryParse(NKResponseStorageSaveStorage &message, const json_spirit::mObject &object);               // 0x7f9478
const bool TryParse(NKResponseStorageSave &message, const json_spirit::mObject &object);                      // 0x7f98d0
const bool TryParse(NKResponseStorageLoadStorageStorageOptions &message, const json_spirit::mObject &object); // 0x7fb0f4
const bool TryParse(NKResponseStorageLoadStorage &message, const json_spirit::mObject &object);               // 0x7fb4ec
const bool TryParse(NKResponseStorageLoad &message, const json_spirit::mObject &object);                      // 0x7fb944
const bool TryParse(NKResponseUserLinkGoogleplayIds &message, const json_spirit::mObject &object);            // 0x7fbeb8
const bool TryParse(NKResponsePaymentVerifyAndroidReceipt &message, const json_spirit::mObject &object);      // 0x7fc85c
const bool TryParse(NKResponsePaymentVerifyAndroid &message, const json_spirit::mObject &object);             // 0x7fc968
const bool TryParse(NKMessageErrorDetails &message, const json_spirit::mObject &object);                      // 0x7fcb70
const bool TryParse(NKMessageError &message, const json_spirit::mObject &object);                             // 0x7fceb0
const bool TryParse(NKMessageResponse &message, const json_spirit::mObject &object);                          // 0x7fd1f4
const bool TryParse(NKMessageResponseFileStorage &message, const json_spirit::mObject &object);               // 0x7fd6d0
const bool TryParse(NKEndpointFileOptions &message, const json_spirit::mObject &object);                      // 0x7fdf14
const bool TryParse(NKMessageResponseFile &message, const json_spirit::mObject &object);                      // 0x7fe3b0

// 0x7f23e4, 0x802e00, 0x803bf4, 0x8040a8, 0x806058, 0x8073f0
template <class T> bool Parse(T &message, const std::string &text) {
  if (text.empty()) return false;
  try {
    json_spirit::mValue value;
    CJSONWrapper reader(NULL);
    if (!reader.ParseUnencryptedJSONData(text.data(), text.length(), value, true)) return false;
    return TryParse(message, value.get_obj());
  } catch (const std::exception &) {
    return false;
  }
}

std::string GetString(const json_spirit::mObject &object, std::string key);  // 0x7f7b20
uint64_t GetUInt(const json_spirit::mObject &object, std::string key);       // 0x7f7d3c
bool GetBool(const json_spirit::mObject &object, std::string key);           // 0x7f7f0c
}

namespace NKJSONCPP {
bool GetBool(const Json::Value &object, std::string key);                    // 0x7fe56c
void Write(const NKRequestPushRegister &message, Json::Value &object);       // 0x7fe728
const bool TryParse(NKResponsePushRegister &message, const Json::Value &object);  // 0x7fe8c4

// 0x81e39c
template <class T> bool Parse(T &message, const std::string &text) {
  if (text.empty()) return false;
  try {
    Json::Value value;
    CJSONWrapper reader(NULL);
    if (!reader.ParseJSONData(text.data(), text.length(), value, true)) return false;
    return TryParse(message, value);
  } catch (const std::exception &) {
    return false;
  }
}
}
