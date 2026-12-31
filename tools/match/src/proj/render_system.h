// What the game calls to change how things are drawn. The namespace of the console commands is in the binary, the rest of the names is ours.
#pragma once
#include <string>
#include "vec2.h"

class CTexture;
void LoadTexture(const std::string &name);                                             // 0x829728
void UnloadTexture(const std::string &name);                                           // 0x8298d4
void BindTexture(CTexture *texture, int slot);                                         // 0x82993c
void PushScissor(float x, float y, float width, float height);                                                  // 0x8299ac
void PopScissor();                                                                     // 0x829a50
void RenderCommand4();                                                                 // 0x829aac
void RenderCommand7(int a, int b);                                                     // 0x829b08
void RenderCommand8(const std::string &a, const std::string &b, const std::string &c); // 0x829ba0
void SetUniform(size_t shader, const std::string &name, void *value, int size, int kind);   // 0x829d18, takes over `value`
