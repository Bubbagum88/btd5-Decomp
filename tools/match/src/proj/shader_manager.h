// The shaders. CShaderManager, SShaderParameter and the names of AddShader, CompileShader, GetParameterSize,
// UseShader and SetParameter are in the binary, the other names are ours.
#pragma once
#include <boost/unordered_map.hpp>
#include <map>
#include <stdint.h>
#include <string>
#include "file_io.h"

typedef uint32_t uint32;
typedef int32_t int32;

// A uniform of a shader and the value that it gets the next time that the shader is used.
struct SShaderParameter {
  void SetValue(const void *data, uint32 size, uint32 offset);  // 0x82f9c0

  int32 location;
  uint32 type;   // +0x4, of OpenGL
  int32 count;   // +0x8, more than 1 for an array
  void *value;   // +0x10
  uint32 size;   // +0x18, of the value in bytes
  bool changed;  // +0x1c
};

// Parameters that are looked up once, when the shader is made.
enum eShaderParameter { PARAMETER_MODEL_VIEW_PROJECTION = 0, PARAMETER_COUNT = 1 };

struct CShader {
  typedef boost::unordered_map<std::string, SShaderParameter *> Parameters;
  typedef boost::unordered_map<size_t, SShaderParameter *> ParametersById;

  SShaderParameter *Find(const std::string &name) const;      // 0x82fa18
  SShaderParameter *Find(size_t id) const;                    // 0x82fac8
  SShaderParameter *Get(eShaderParameter parameter) const;    // 0x82fb38

  uint32 program;
  std::string name;                            // +0x8
  size_t id;                                   // +0x20, hash of its name
  Parameters parameters;                       // +0x28
  ParametersById parametersById;               // +0x58
  SShaderParameter *common[PARAMETER_COUNT];   // +0x88
};

// What the shader manager is made from. Only the files are known.
struct SShaderSystems {
  char pad0[0x28];
  CBaseFileIO *files;  // +0x28
};

class CShaderManager {
public:
  CShaderManager(SShaderSystems *systems, const std::string &variant);  // 0x82fb44
  virtual ~CShaderManager();                                            // 0x82fb78
  bool AddShader(const std::string &name);                              // 0x82fd50
  CShader *GetShader(size_t id);                                        // 0x830298
  bool AddShader(const std::string &name, const std::string &vertex, const std::string &fragment);  // 0x8302e0
  bool UseShader(const size_t id);                                      // 0x8316c4
  void Apply(CShader *shader);                                          // 0x831794
  static void SetParameter(const SShaderParameter *parameter);          // 0x8317e0

private:
  uint32 CompileShader(const std::string &name, uint32 type, const std::string &source);  // 0x830da8
  static const uint32 GetParameterSize(const uint32 type, const int32 count);             // 0x8312b0

  SShaderSystems *systems;
  CBaseFileIO *files;                // +0x10
  std::string variant;               // +0x18, ending of the shader files that are tried first
  std::map<size_t, CShader> shaders;  // +0x30
};
