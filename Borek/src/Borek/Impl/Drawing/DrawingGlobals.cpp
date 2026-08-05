// Copyright 2024-2025 <kamilekmensik@gmail.com>

#include "Include/Drawing/DrawingGlobals.h"
#include "Include/Graphics/Shader.h"

constexpr const char* qshader_vertex_source =
"#version 460 core\n"
"layout(location = 0) in vec3 a_Position;"
"layout(location = 1) in vec4 a_Color;"
"layout(location = 2) in vec2 a_TexCord;"
"layout(location = 3) in float a_TextureId;"
"uniform mat4 u_ProjectionView;"
"layout(location = 0) out vec4 e_Color;"
"layout(location = 1) out vec2 e_TexCord;"
"layout(location = 2) out float e_TextureId;"
"void main()"
"{"
        "e_Color = a_Color;"
        "e_TexCord = a_TexCord;"
        "e_TextureId = a_TextureId;"
        "gl_Position = u_ProjectionView * vec4(a_Position, 1.0);"
"}";

constexpr const char* qshader_fragment_source =
"#version 460 core\n"
"layout(location = 0) out vec4 color;"
"uniform sampler2D[32] u_Textures;"
"layout(location = 0) in vec4 e_Color;"
"layout(location = 1) in vec2 e_TexCord;"
"layout(location = 2) in float e_TextureId;"
"void main()"
"{"
        "vec4 res_color = e_Color;"
        "switch(int(e_TextureId)) {"
        "case 0: res_color *= texture(u_Textures[0], e_TexCord); break;"
        "case 1: res_color *= texture(u_Textures[1], e_TexCord); break;"
        "case 2: res_color *= texture(u_Textures[2], e_TexCord); break;"
        "case 3: res_color *= texture(u_Textures[3], e_TexCord); break;"
        "case 4: res_color *= texture(u_Textures[4], e_TexCord); break;"
        "case 5: res_color *= texture(u_Textures[5], e_TexCord); break;"
        "case 6: res_color *= texture(u_Textures[6], e_TexCord); break;"
        "case 7: res_color *= texture(u_Textures[7], e_TexCord); break;"
        "case 8: res_color *= texture(u_Textures[8], e_TexCord); break;"
        "case 9: res_color *= texture(u_Textures[9], e_TexCord); break;"
        "case 10: res_color *= texture(u_Textures[10], e_TexCord); break;"
        "case 11: res_color *= texture(u_Textures[11], e_TexCord); break;"
        "case 12: res_color *= texture(u_Textures[12], e_TexCord); break;"
        "case 13: res_color *= texture(u_Textures[13], e_TexCord); break;"
        "case 14: res_color *= texture(u_Textures[14], e_TexCord); break;"
        "case 15: res_color *= texture(u_Textures[15], e_TexCord); break;"
        "case 16: res_color *= texture(u_Textures[16], e_TexCord); break;"
        "case 17: res_color *= texture(u_Textures[17], e_TexCord); break;"
        "case 18: res_color *= texture(u_Textures[18], e_TexCord); break;"
        "case 19: res_color *= texture(u_Textures[19], e_TexCord); break;"
        "case 20: res_color *= texture(u_Textures[20], e_TexCord); break;"
        "case 21: res_color *= texture(u_Textures[21], e_TexCord); break;"
        "case 22: res_color *= texture(u_Textures[22], e_TexCord); break;"
        "case 23: res_color *= texture(u_Textures[23], e_TexCord); break;"
        "case 24: res_color *= texture(u_Textures[24], e_TexCord); break;"
        "case 25: res_color *= texture(u_Textures[25], e_TexCord); break;"
        "case 26: res_color *= texture(u_Textures[26], e_TexCord); break;"
        "case 27: res_color *= texture(u_Textures[27], e_TexCord); break;"
        "case 28: res_color *= texture(u_Textures[28], e_TexCord); break;"
        "case 29: res_color *= texture(u_Textures[29], e_TexCord); break;"
        "case 30: res_color *= texture(u_Textures[30], e_TexCord); break;"
        "case 31: res_color *= texture(u_Textures[31], e_TexCord); break;"
        "}"
        "color = res_color;"
"}";

constexpr const char* fshader_vertex_source =
"#version 460 core\n"
"layout(location = 0) in vec3 a_Position;"
"layout(location = 1) in vec4 a_Color;"
"layout(location = 2) in vec2 a_TexCord;"
"uniform mat4 u_ProjectionView;"
"layout(location = 0) out vec4 e_Color;"
"layout(location = 1) out vec2 e_TexCord;"
"void main()"
"{"
        "e_Color = a_Color;"
        "e_TexCord = a_TexCord;"
        "gl_Position = u_ProjectionView * vec4(a_Position, 1.0);"
"}";

constexpr const char* fshader_fragment_source =
"#version 460 core\n"
"layout(location = 0) out vec4 color;"
"uniform sampler2D u_FontTexture;"
"layout(location = 0) in vec4 e_Color;"
"layout(location = 1) in vec2 e_TexCord;"
"layout(location = 2) in float e_TextureId;"
"float median(float r, float g, float b) {"
    "return max(min(r, g), min(max(r, g), b));"
"}"
"const float pxRange = 2.0;"
"float screenPxRange() {"
    "vec2 unitRange = vec2(pxRange)/vec2(textureSize(u_FontTexture, 0));"
    "vec2 screenTexSize = vec2(1.0)/fwidth(e_TexCord);"
    "return max(0.5*dot(unitRange, screenTexSize), 1.0);"
"}"
"void main()"
"{"
        "vec3 msd = texture(u_FontTexture, e_TexCord).rgb;"
        "float sd = median(msd.r, msd.g, msd.b);"
        "float screenPxDistance = screenPxRange()*(sd - 0.5);"
        "float opacity = clamp(screenPxDistance + 0.5, 0.0, 1.0);"
        "color = e_Color;"
        "color.a = opacity;"
"}";

namespace Borek {
namespace Drawing {

void
Globals::Init()
{
        using namespace Graphics;

        static const uint8_t white_texture[] = { 0xff, 0xff, 0xff, 0xff };

        s_Data.quad_shader = Shader::Create(qshader_vertex_source, qshader_fragment_source);
        s_Data.font_shader = Shader::Create(fshader_vertex_source, fshader_fragment_source);

        s_Data.white_tex = Texture2D::Create(1, 1, white_texture);
        s_Data.white_tex->Bind(0);
}

void
Globals::Deinitialize()
{
        s_Data.white_tex = nullptr; 
        s_Data.quad_shader = nullptr;
        s_Data.font_shader = nullptr;
}

Globals::Data Globals::s_Data;


}  // namespace Drawing
}  // namespace Borek
