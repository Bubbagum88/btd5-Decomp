// The game's way to the file client. File name chosen, class name from the binary.
// MATCH 0x7e22a0 _GLOBAL__sub_I_NKFileClient.cpp
// MATCH 0x7e2504 _ZN12NKFileClientD2Ev
// MATCH 0x7e2564 _ZN12NKFileClient7GetEtagERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e256c _ZN12NKFileClient11GetChecksumERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e2574 _ZN12NKFileClient8DownloadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_bb28eNKFileClientFilePermissionsN5boost9function4IvbS8_S8_PK7NKErrorEEb
// MATCH 0x7e2688 _ZN12NKFileClient8DownloadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN5boost9function4IvbS8_S8_PK7NKErrorEE19SHttpTimeoutOptionsbb
// MATCH 0x7e277c _ZN12NKFileClient8DownloadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE19SHttpTimeoutOptions23NKResponseRenderOptionsN5boost9function4IvbS8_S8_PK7NKErrorEEb
// MATCH 0x7e286c _ZN12NKFileClient5SetUpEP11CFileSystemP15CTextureManager
// MATCH 0x7e2874 _ZNK12NKFileClient13IsDownloadingERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e28bc _ZN5boost6detail20sp_pointer_constructI16NKFileClientImplS2_EEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x7e2980 _ZN5boost6detail17sp_counted_impl_pI16NKFileClientImplED0Ev
// MATCH 0x7e2984 _ZN5boost6detail17sp_counted_impl_pI16NKFileClientImplE7disposeEv
// MATCH 0x7e29ac _ZN5boost6detail17sp_counted_impl_pI16NKFileClientImplE11get_deleterERKSt9type_info
// MATCH 0x7e29b4 _ZN5boost6detail17sp_counted_impl_pI16NKFileClientImplE19get_untyped_deleterEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "nk_file_client_impl.h"

NKFileClient fileClient;  // 0xbf90e0

NKFileClient::NKFileClient() : impl(new NKFileClientImpl) {}

// 0x7e2564
std::string NKFileClient::GetEtag(const std::string &path) { return impl->GetEtag(path); }

// 0x7e256c
std::string NKFileClient::GetChecksum(const std::string &path) { return impl->GetChecksum(path); }

// 0x7e2574
bool NKFileClient::Download(const std::string &group, const std::string &owner, const std::string &file, bool raw, bool packed,
                            eNKFileClientFilePermissions permissions, NKFileClientCallback_t callback, bool encrypted) {
  return impl->Download(group, owner, file, raw, packed, permissions, callback, encrypted);
}

// 0x7e2688
bool NKFileClient::Download(const std::string &path, NKFileClientCallback_t callback, SHttpTimeoutOptions timeouts, bool packed, bool encrypted) {
  NKResponseRenderOptions options = {false, packed};
  return Download(path, timeouts, options, callback, encrypted);
}

// 0x7e277c
bool NKFileClient::Download(const std::string &path, SHttpTimeoutOptions timeouts, NKResponseRenderOptions options, NKFileClientCallback_t callback,
                            bool encrypted) {
  return impl->Download(path, callback, timeouts, options, encrypted);
}

// 0x7e286c
bool NKFileClient::SetUp(CFileSystem *files, CTextureManager *textures) { return impl->SetUp(files, textures); }

// 0x7e2874
bool NKFileClient::IsDownloading(const std::string &file) const { return impl->IsDownloading(file); }
