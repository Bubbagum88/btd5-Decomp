// The shaders that are part of the program, in the start-up code of every file that includes them. The texts are in the binary, the
// names are ours. Only `default`, `default_premultiplyalpha`, `coloured` and `overdraw` are used.
#pragma once
#include <string>

// Texture and colour.
static const std::string kDefaultVertexShader =
    "attribute vec4 Pos; attribute lowp vec4 SrcColour; varying lowp vec4 DstColour; uniform mat4 ModelViewProj; "
    "attribute vec2 TexCoordIn; varying vec2 TexCoordOut; void main(void) { DstColour = SrcColour; "
    "gl_Position = ModelViewProj * Pos; TexCoordOut = TexCoordIn; }";

static const std::string kDefaultFragmentShader =
    "varying lowp vec4 DstColour; varying highp vec2 TexCoordOut; uniform sampler2D Texture; void main(void) { "
    "gl_FragColor = DstColour * texture2D(Texture, TexCoordOut); }";

static const std::string kBrightnessVertexShader =
    "attribute vec4 Pos; attribute lowp vec4 SrcColour; varying lowp vec4 DstColour; uniform mat4 ModelViewProj; "
    "uniform float Brightness; attribute vec2 TexCoordIn; varying vec2 TexCoordOut; void main(void) { DstColour = SrcColour; "
    "DstColour.rgb *= Brightness; gl_Position = ModelViewProj * Pos; TexCoordOut = TexCoordIn; }";

// The colours are multiplied by their alpha.
static const std::string kPremultiplyAlphaVertexShader =
    "attribute vec4 Pos; attribute lowp vec4 SrcColour; varying lowp vec4 DstColour; uniform mat4 ModelViewProj; "
    "attribute vec2 TexCoordIn; varying vec2 TexCoordOut; void main(void) { DstColour = SrcColour; "
    "DstColour.rgb *= SrcColour.a; gl_Position = ModelViewProj * Pos; TexCoordOut = TexCoordIn; }";

static const std::string kPremultiplyAlphaFragmentShader = kDefaultFragmentShader;

// Texture only.
static const std::string kTextureVertexShader =
    "attribute vec4 Pos; uniform mat4 ModelViewProj; attribute vec2 TexCoordIn; varying vec2 TexCoordOut; void main(void) { "
    "gl_Position = ModelViewProj * Pos; TexCoordOut = TexCoordIn; }";

static const std::string kTextureFragmentShader =
    "varying highp vec2 TexCoordOut; uniform sampler2D Texture; void main(void) { "
    "gl_FragColor = texture2D(Texture, TexCoordOut); }";

// Moved by up to 40 bones.
static const std::string kBonesVertexShader =
    "attribute vec4 Pos; uniform mat4 ModelViewProj; attribute vec2 TexCoordIn; uniform mat4 Bones[40]; "
    "attribute vec4 MatrixIndices; attribute vec4 BoneWeights; varying vec2 TexCoordOut; void main(void) { "
    "mat4 _matTransform = ( (Bones[ int( MatrixIndices.x ) ] * BoneWeights.x) + (Bones[ int( MatrixIndices.y ) ] * BoneWeights.y) + (Bones[ int( MatrixIndices.z ) ] * BoneWeights.z) + (Bones[ int( MatrixIndices.w ) ] * BoneWeights.w) ); "
    "gl_Position = ModelViewProj * (_matTransform * Pos); TexCoordOut = TexCoordIn; }";

static const std::string kBonesFragmentShader =
    "varying highp vec2 TexCoordOut; uniform sampler2D Texture; void main(void) { "
    "gl_FragColor = texture2D(Texture, TexCoordOut); }";

// Colour only.
static const std::string kColouredVertexShader =
    "attribute vec4 Pos; attribute lowp vec4 SrcColour; varying lowp vec4 DstColour; uniform mat4 ModelViewProj; "
    "void main(void) { DstColour = SrcColour; gl_Position = ModelViewProj * Pos; }";

static const std::string kColouredFragmentShader =
    "varying lowp vec4 DstColour; void main(void) { gl_FragColor = DstColour; }";

// Shows how often a pixel is drawn.
static const std::string kOverdrawVertexShader =
    "attribute vec4 Pos; attribute lowp vec4 SrcColour; varying lowp vec4 DstColour; uniform mat4 ModelViewProj; "
    "void main(void) { DstColour = SrcColour; gl_Position = ModelViewProj * Pos; }";

static const std::string kOverdrawFragmentShader =
    "varying lowp vec4 DstColour; void main(void) { gl_FragColor = vec4(0.1,1.0,0.0,0.1); }";

static const std::string kBlurHorizontalVertexShader =
    "attribute vec4 Pos; attribute vec2 TexCoordIn; uniform mat4 ModelViewProj; varying vec2 TexCoordOut; "
    "varying vec2 v_blurTexCoords[14]; void main() { gl_Position = ModelViewProj * Pos; TexCoordOut = TexCoordIn; "
    "float mult = 1.0; v_blurTexCoords[ 0] = TexCoordOut + vec2(-0.028 * mult, 0.0); "
    "v_blurTexCoords[ 1] = TexCoordOut + vec2(-0.024 * mult, 0.0); "
    "v_blurTexCoords[ 2] = TexCoordOut + vec2(-0.020 * mult, 0.0); "
    "v_blurTexCoords[ 3] = TexCoordOut + vec2(-0.016 * mult, 0.0); "
    "v_blurTexCoords[ 4] = TexCoordOut + vec2(-0.012 * mult, 0.0); "
    "v_blurTexCoords[ 5] = TexCoordOut + vec2(-0.008 * mult, 0.0); "
    "v_blurTexCoords[ 6] = TexCoordOut + vec2(-0.004 * mult, 0.0); "
    "v_blurTexCoords[ 7] = TexCoordOut + vec2( 0.004 * mult, 0.0); "
    "v_blurTexCoords[ 8] = TexCoordOut + vec2( 0.008 * mult, 0.0); "
    "v_blurTexCoords[ 9] = TexCoordOut + vec2( 0.012 * mult, 0.0); "
    "v_blurTexCoords[10] = TexCoordOut + vec2( 0.016 * mult, 0.0); "
    "v_blurTexCoords[11] = TexCoordOut + vec2( 0.020 * mult, 0.0); "
    "v_blurTexCoords[12] = TexCoordOut + vec2( 0.024 * mult, 0.0); "
    "v_blurTexCoords[13] = TexCoordOut + vec2( 0.028 * mult, 0.0); }";

static const std::string kBlurVerticalVertexShader =
    "attribute vec4 Pos; attribute vec2 TexCoordIn; uniform mat4 ModelViewProj; varying vec2 TexCoordOut; "
    "varying vec2 v_blurTexCoords[14]; void main() { gl_Position = ModelViewProj * Pos; TexCoordOut = TexCoordIn; "
    "float mult = 1.0; v_blurTexCoords[ 0] = TexCoordOut + vec2(0.0, -0.028 * mult); "
    "v_blurTexCoords[ 1] = TexCoordOut + vec2(0.0, -0.024 * mult); "
    "v_blurTexCoords[ 2] = TexCoordOut + vec2(0.0, -0.020 * mult); "
    "v_blurTexCoords[ 3] = TexCoordOut + vec2(0.0, -0.016 * mult); "
    "v_blurTexCoords[ 4] = TexCoordOut + vec2(0.0, -0.012 * mult); "
    "v_blurTexCoords[ 5] = TexCoordOut + vec2(0.0, -0.008 * mult); "
    "v_blurTexCoords[ 6] = TexCoordOut + vec2(0.0, -0.004 * mult); "
    "v_blurTexCoords[ 7] = TexCoordOut + vec2(0.0, 0.004 * mult); "
    "v_blurTexCoords[ 8] = TexCoordOut + vec2(0.0, 0.008 * mult); "
    "v_blurTexCoords[ 9] = TexCoordOut + vec2(0.0, 0.012 * mult); "
    "v_blurTexCoords[10] = TexCoordOut + vec2(0.0, 0.016 * mult); "
    "v_blurTexCoords[11] = TexCoordOut + vec2(0.0, 0.020 * mult); "
    "v_blurTexCoords[12] = TexCoordOut + vec2(0.0, 0.024 * mult); "
    "v_blurTexCoords[13] = TexCoordOut + vec2(0.0, 0.028 * mult); }";

static const std::string kBlurFragmentShader =
    "uniform sampler2D Texture; varying highp vec2 TexCoordOut; varying mediump vec2 v_blurTexCoords[14]; void main() { "
    "gl_FragColor = vec4(0.0); gl_FragColor += texture2D(Texture, v_blurTexCoords[ 0])*0.0044299121055113265; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 1])*0.00895781211794; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 2])*0.0215963866053; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 3])*0.0443683338718; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 4])*0.0776744219933; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 5])*0.115876621105; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 6])*0.147308056121; "
    "gl_FragColor += texture2D(Texture, TexCoordOut )*0.159576912161; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 7])*0.147308056121; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 8])*0.115876621105; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[ 9])*0.0776744219933; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[10])*0.0443683338718; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[11])*0.0215963866053; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[12])*0.00895781211794; "
    "gl_FragColor += texture2D(Texture, v_blurTexCoords[13])*0.0044299121055113265; }";

static const std::string kAlphaTestFragmentShader =
    "precision highp float; uniform sampler2D u_tex0; uniform bool u_alphatestenable; varying vec2 v_texCoord; "
    "varying vec4 v_color; void main() { vec4 basecolor = texture2D( u_tex0, v_texCoord ) * v_color; if(u_alphatestenable) { "
    "if(basecolor.a < 0.2) { discard; } } gl_FragColor = basecolor; }";

