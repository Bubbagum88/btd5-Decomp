// Reads the graph of a track from its .path file. Class name, Load and JSONToLink are in the binary.
#pragma once
#include "json_wrapper.h"
#include "path.h"

class CSparseGraphHelper {
public:
  static const bool Load(CJSONWrapper &json, const std::string &name, CSparseGraph &graph, const CVec2 &offset,
                         bool reversed);                                                                     // 0xa44df8
  static void JSONToNode(CJSONWrapper &json, const json_spirit::mObject &object, SGraphNode &node);          // 0xa45334
  static void JSONToLink(CJSONWrapper &json, const json_spirit::mObject &object, SGraphLink &link);          // 0xa455d0
};
