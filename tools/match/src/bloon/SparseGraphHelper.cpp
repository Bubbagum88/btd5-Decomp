// Reads the graph of a track from its .path file.
// MATCH 0x5896a4 _GLOBAL__sub_I_SparseGraphHelper.cpp
// MATCH 0x589be8 _ZN18CSparseGraphHelper4LoadER12CJSONWrapperRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEER12CSparseGraphRK4Vec2b
// MATCH 0x58a01c _ZN18CSparseGraphHelper10JSONToNodeER12CJSONWrapperRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEER10SGraphNode
// MATCH 0x58a3b0 _ZN18CSparseGraphHelper10JSONToLinkER12CJSONWrapperRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEER10SGraphLink
// MATCH 0x58a5c8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE4findIS7_EENS_15__tree_iteratorISD_PNS_11__tree_nodeISD_PvEElEERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "sparse_graph_helper.h"
#include "bloon_manager.h"
#include "logger.h"

const bool CSparseGraphHelper::Load(CJSONWrapper &json, const std::string &name, CSparseGraph &graph,
                                    const CVec2 &offset, bool reversed) {
  graph.Clear();
  try {
    json_spirit::mObject file = json.ReadObject(name);
    json_spirit::mObject::const_iterator nodes = file.find("Nodes");
    bool found = nodes != file.end();
    if (!found) {
      Logger::Get().Log("Game/Objects/Maps/Paths/Graph/SparseGraphHelper.cpp", __PRETTY_FUNCTION__, 0x2a,
                        "Graph contains no nodes");
      return false;
    }
    const json_spirit::mArray &array = nodes->second.get_array();
    for (size_t i = 0; i < array.size(); ++i) {
      SGraphNode node;
      node.flags = 0;
      JSONToNode(json, array[i].get_obj(), node);
      for (unsigned j = 0; j < node.points.size(); ++j) node.points[j] += offset;
      graph.AddNode(node);
    }
    json_spirit::mObject::const_iterator links = file.find("Links");
    if (links != file.end()) {
      const json_spirit::mArray &array = links->second.get_array();
      const unsigned count = array.size();
      for (unsigned i = 0; i < count; ++i) {
        SGraphLink link;
        JSONToLink(json, array[i].get_obj(), link);
        graph.AddLink(link);
      }
    }
    if (reversed) graph.Reverse();
  } catch (std::exception &e) {
    Logger::Get().Log("Game/Objects/Maps/Paths/Graph/SparseGraphHelper.cpp", __PRETTY_FUNCTION__, 0x49, "Failed to load graph. %s", e.what());
    return false;
  }
  return true;
}

void CSparseGraphHelper::JSONToNode(CJSONWrapper &, const json_spirit::mObject &object, SGraphNode &node) {
  json_spirit::mObject::const_iterator points = object.find("Points");
  if (points != object.end()) {
    json_spirit::mArray array = points->second.get_array();
    for (size_t i = 0; i < array.size(); ++i) {
      json_spirit::mArray &point = array[i].get_array();
      double x = point[0].get_real();
      float y = point[1].get_real();
      node.points.push_back(Vec2(x, y) * GetScreenSize().scale);
    }
  }
  json_spirit::mObject::const_iterator flags = object.find("Flags");
  if (flags != object.end()) node.flags = flags->second.get_int();
  json_spirit::mObject::const_iterator speed = object.find("SpeedMult");
  if (speed != object.end()) node.speed = speed->second.get_real();
}

void CSparseGraphHelper::JSONToLink(CJSONWrapper &, const json_spirit::mObject &object, SGraphLink &link) {
  json_spirit::mObject::const_iterator from = object.find("Start");
  json_spirit::mObject::const_iterator to = object.find("End");
  json_spirit::mObject::const_iterator flags = object.find("Flags");
  json_spirit::mObject::const_iterator kind = object.find("DrawLayer");
  if (from == object.end() || to == object.end() || flags == object.end()) {
    Logger::Get().Log("Game/Objects/Maps/Paths/Graph/SparseGraphHelper.cpp", __PRETTY_FUNCTION__, 0x89,
                      "Link object does not contain all requirements");
    return;
  }
  link.from = from->second.get_int();
  link.to = to->second.get_int();
  link.flags = flags->second.get_int();
  if (kind != object.end()) link.kind = kind->second.get_int();
}
