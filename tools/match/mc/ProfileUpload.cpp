// Sending the profile's file to Ninja Kiwi.
// MATCH 0x7f9aa0 _ZN14CPlayerProfile6UploadEb
// MATCH 0x822358 _ZN20ProfileUploadStartedD2Ev
// MATCH 0x82237c _ZN20ProfileUploadStartedD0Ev
#include <memory>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include "json_reader.h"
#include "cloud.h"
#include "profile.h"

bool CPlayerProfile::Upload(bool now) {
  CBaseFileIO *files = systems->files;
  std::unique_ptr<IFile> file(files->OpenFile(FilePath(), files->userPolicy, 1));
  if (!file) return false;
  bool ok = g_cloudFiles.Upload(id, file.get(), 0, boost::bind(UploadCallback(systems), _1, _2, _3, _4),
                                boost::bind(UploadConflictCallback(systems), _1, _2, _3, _4), 0, !now);
  if (ok) systems->bus->Send(new ProfileUploadStarted(id));
  return ok && !now;
}
