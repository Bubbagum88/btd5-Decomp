// The list of maps (Game/Managers/TrackList.cpp): which there are, their difficulty and what unlocks them.
// MATCH 0x4440ec _GLOBAL__sub_I_TrackList.cpp
// MATCH 0x44424c _ZN10CTrackListC2Ev
// MATCH 0x444260 _ZN10CTrackList3HasERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x444460 _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE6STrackED2Ev
// MATCH 0x444510 _ZN6STrackC2ERKS_
// MATCH 0x444660 _ZN10CTrackList9GetTracksEv
// MATCH 0x4447e4 _ZN10CTrackList4LoadEP11CFileSystemRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE
// MATCH 0x444b14 _ZN10CTrackList8ReadFileENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEP11CFileSystem
// MATCH 0x4452e4 _ZN6STrackD2Ev
// MATCH 0x44537c _ZN19JSON_PropertyReader14TryReadElementINSt6__ndk16vectorIN11json_spirit10Value_implINS3_10Config_mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEEENS9_ISD_EEEEEEbRT_i
// MATCH 0x445420 _ZN10CTrackList22ParseTrackFromListJsonENSt6__ndk16vectorIN11json_spirit10Value_implINS2_10Config_mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEEEENS8_ISC_EEEE
// MATCH 0x4457dc _ZNSt6__ndk14pairIb6STrackED2Ev
// MATCH 0x445874 _ZN19JSON_PropertyReader14TryReadElementIiEEbRT_i
// MATCH 0x445918 _ZN19JSON_PropertyReader14TryReadElementIbEEbRT_i
// MATCH 0x4459bc _ZN19JSON_PropertyReader14TryReadElementINSt6__ndk16vectorINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEENS6_IS8_EEEEEEbRT_i
// MATCH 0x445a60 _ZNSt6__ndk16vectorI6STrackNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x445cd0 _ZNSt6__ndk114__split_bufferI6STrackRNS_9allocatorIS1_EEED2Ev
// MATCH 0x445cf8 _ZNSt6__ndk114__split_bufferI6STrackRNS_9allocatorIS1_EEE17__destruct_at_endEPS1_
// MATCH 0x445dc0 _ZNSt6__ndk16vectorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE6STrackEENS5_IS9_EEE21__push_back_slow_pathIS9_EEvOT_
// MATCH 0x446014 _ZNSt6__ndk16vectorI7CColourNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x446184 _ZNSt6__ndk114__split_bufferI7CColourRNS_9allocatorIS1_EEED2Ev
// MATCH 0x39fec0 _ZNSt6__ndk19allocatorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS0_IcEEEE6STrackEEE7destroyEPS8_
// MATCH 0x418dd8 _ZNSt6__ndk16vectorI6STrackNS_9allocatorIS1_EEED2Ev
// MATCH 0x4194dc _ZNSt6__ndk113__vector_baseI6STrackNS_9allocatorIS1_EEE5clearEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "track_list.h"

CTrackList::CTrackList() : width(0), height(0) {}

bool CTrackList::Has(const std::string &id) {
  for (std::pair<std::string, STrack> track : tracks) {
    if (track.first == id) return true;
  }
  return false;
}

std::vector<STrack> CTrackList::GetTracks() {
  std::vector<STrack> all;
  for (std::pair<std::string, STrack> track : tracks) all.push_back(track.second);
  return all;
}

void CTrackList::Load(CFileSystem *files, const std::string &name) {
  std::vector<STrack> all = ReadFile(name, files);
  for (STrack track : all) tracks.push_back(std::pair<std::string, STrack>(track.id, track));
}

std::vector<STrack> CTrackList::ReadFile(std::string name, CFileSystem *files) {
  std::vector<STrack> all;
  CJSONWrapper json(files);
  json_spirit::mObject file = json.ReadObject("Assets/JSON/" + name);
  JSON_PropertyReader reader;
  reader.SetObject(file);
  {
    json_spirit::mArray size;
    reader.Read(size, "Size");
    reader.SetArray(size);
    reader.ReadElement(width, 0);
    reader.ReadElement(height, 1);
  }
  reader.SetObject(file);
  {
    json_spirit::mArray colours;
    reader.Read(colours, "DifficultyColours");
    reader.SetArray(colours);
    for (size_t i = 0; i < colours.size(); i++) {
      reader.SetArray(colours);
      json_spirit::mArray colour;
      reader.ReadElement(colour, i);
      reader.SetArray(colour);
      float rgb[3];
      rgb[0] = 0;
      rgb[1] = 0;
      rgb[2] = 0;
      reader.ReadElement(rgb[0], 0);
      reader.ReadElement(rgb[1], 1);
      reader.ReadElement(rgb[2], 2);
      difficultyColours.push_back(CColour(rgb[0], rgb[1], rgb[2], 255));
    }
  }
  reader.SetObject(file);
  reader.Read(difficultyDescriptions, "DifficultyDescriptions");
  json_spirit::mArray list;
  if (reader.TryRead(list, "Tracks")) {
    for (size_t i = 0; i < list.size(); i++) {
      reader.SetArray(list);
      json_spirit::mArray track;
      if (reader.TryReadElement(track, i)) {
        std::pair<bool, STrack> parsed = ParseTrackFromListJson(track);
        if (parsed.first) all.push_back(parsed.second);
      }
    }
  }
  return all;
}

std::pair<bool, STrack> CTrackList::ParseTrackFromListJson(const json_spirit::mArray json) {
  STrack track;
  JSON_PropertyReader reader;
  reader.SetArray(const_cast<json_spirit::mArray &>(json));
#line 218 "Game/Managers/TrackList.cpp"
  bool ok = CHECK(reader.TryReadElement(track.difficulty, 0), "Failed to read track DIFFICULTY");
  ok &= CHECK(reader.TryReadElement(track.id, 1), "Failed to read track ID");
  ok &= CHECK(reader.TryReadElement(track.name, 2), "Failed to read track NAME_LOC_ID");
  ok &= CHECK(reader.TryReadElement(track.unlockRequirement, 3), "Failed to read track UNLOCK_REQUIREMENT");
  ok &= CHECK(reader.TryReadElement(track.rankRequirement, 4), "Failed to read track RANK_REQUIREMENT");
  ok &= CHECK(reader.TryReadElement(track.hasWater, 5), "Failed to read track HAS_WATER");
  ok &= CHECK(reader.TryReadElement(track.isNew, 6), "Failed to read track IS_NEW");
  reader.TryReadElement(track.unknown42, 7);
  reader.TryReadElement(track.unknown48, 8);
  return std::pair<bool, STrack>(ok, track);
}
