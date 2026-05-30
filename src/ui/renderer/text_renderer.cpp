#include "ui/renderer/text_renderer.hpp"

#include <cmath>
#include <filesystem>

#include <ft2build.h>
#include FT_FREETYPE_H

#include <fmt/core.h>

#include "ui/components/text.hpp"

namespace
{
constexpr unsigned int kAsciiGlyphCount = 128;

float SnapPixel(float value)
{
    return std::round(value);
}

std::string ResolveDefaultFontPath()
{
    const std::filesystem::path preferredArial = "C:/Windows/Fonts/arial.ttf";
    if (std::filesystem::exists(preferredArial))
        return preferredArial.string();

    const std::filesystem::path fallbackFonts[] = {
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/tahoma.ttf",
    };

    for (const auto &path : fallbackFonts)
    {
        if (std::filesystem::exists(path))
            return path.string();
    }

    return {};
}
}

TextRenderer::TextRenderer(unsigned int pixelHeight)
    : TextRenderer(ResolveDefaultFontPath(), pixelHeight)
{
}

TextRenderer::TextRenderer(const std::string &fontPath, unsigned int pixelHeight)
    : m_Shader("shader/text.vert", "shader/text.frag"),
      m_VAO(0),
      m_VBO(0),
      m_BasePixelHeight(pixelHeight),
      m_LineHeight(0.0f),
      m_Ascent(0.0f),
      m_IsReady(false)
{
    if (fontPath.empty())
    {
        fmt::print("No default font file found. Expected Arial at C:/Windows/Fonts/arial.ttf or a supported fallback.\n");
        return;
    }

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void *>(0));
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    m_IsReady = LoadGlyphs(fontPath, pixelHeight);
}

TextRenderer::~TextRenderer()
{
    DestroyGlyphs();
    if (m_VBO != 0)
        glDeleteBuffers(1, &m_VBO);
    if (m_VAO != 0)
        glDeleteVertexArrays(1, &m_VAO);
}

bool TextRenderer::IsReady() const
{
    return m_IsReady;
}

void TextRenderer::RenderText(const Text &text, int screenWidth, int screenHeight)
{
    const float scale = ScaleForFontSize(text.fontSize);
    const float baselineY = SnapPixel(text.y + m_Ascent * scale);
    RenderText(text.value, SnapPixel(text.x), baselineY, scale, text.color, screenWidth, screenHeight);
}

TextMetrics TextRenderer::MeasureText(const Text &text) const
{
    return MeasureText(text.value, ScaleForFontSize(text.fontSize));
}

float TextRenderer::ScaleForFontSize(float fontSize) const
{
    if (m_BasePixelHeight == 0)
        return 1.0f;
    return fontSize / static_cast<float>(m_BasePixelHeight);
}

void TextRenderer::RenderText(const std::string &text,
                              float x,
                              float y,
                              float scale,
                              Color color,
                              int screenWidth,
                              int screenHeight)
{
    if (!m_IsReady)
        return;

    m_Shader.Bind();
    m_Shader.SetUniform2f("u_ScreenSize", static_cast<float>(screenWidth), static_cast<float>(screenHeight));
    m_Shader.SetUniform4f("u_TextColor", color.r, color.g, color.b, color.a);
    m_Shader.SetUniform1i("u_Text", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(m_VAO);

    float cursorX = x;
    for (const char c : text)
    {
        const auto glyphIt = m_Glyphs.find(c);
        if (glyphIt == m_Glyphs.end())
            continue;

        const Glyph &glyph = glyphIt->second;
        const float xpos = SnapPixel(cursorX + static_cast<float>(glyph.bearingX) * scale);
        const float ypos = SnapPixel(y - static_cast<float>(glyph.bearingY) * scale);
        const float w = static_cast<float>(glyph.width) * scale;
        const float h = static_cast<float>(glyph.height) * scale;

        const float vertices[6][4] = {
            {xpos, ypos + h, 0.0f, 1.0f},
            {xpos, ypos, 0.0f, 0.0f},
            {xpos + w, ypos, 1.0f, 0.0f},

            {xpos, ypos + h, 0.0f, 1.0f},
            {xpos + w, ypos, 1.0f, 0.0f},
            {xpos + w, ypos + h, 1.0f, 1.0f},
        };

        glBindTexture(GL_TEXTURE_2D, glyph.textureID);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        cursorX = SnapPixel(cursorX + static_cast<float>(glyph.advance >> 6) * scale);
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

TextMetrics TextRenderer::MeasureText(const std::string &text, float scale) const
{
    TextMetrics metrics{0.0f, m_LineHeight * scale, m_Ascent * scale};
    for (const char c : text)
    {
        const auto glyphIt = m_Glyphs.find(c);
        if (glyphIt == m_Glyphs.end())
            continue;

        metrics.width += static_cast<float>(glyphIt->second.advance >> 6) * scale;
    }
    return metrics;
}

bool TextRenderer::LoadGlyphs(const std::string &fontPath, unsigned int pixelHeight)
{
    FT_Library library = nullptr;
    if (FT_Init_FreeType(&library) != 0)
    {
        fmt::print("Failed to initialize FreeType\n");
        return false;
    }

    FT_Face face = nullptr;
    if (FT_New_Face(library, fontPath.c_str(), 0, &face) != 0)
    {
        fmt::print("Failed to load font: {}\n", fontPath);
        FT_Done_FreeType(library);
        return false;
    }

    FT_Set_Pixel_Sizes(face, 0, pixelHeight);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    m_LineHeight = static_cast<float>(face->size->metrics.height >> 6);
    m_Ascent = static_cast<float>(face->size->metrics.ascender >> 6);
    if (m_LineHeight <= 0.0f)
        m_LineHeight = static_cast<float>(pixelHeight);
    if (m_Ascent <= 0.0f)
        m_Ascent = m_LineHeight * 0.8f;

    for (unsigned char c = 0; c < kAsciiGlyphCount; ++c)
    {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER) != 0)
            continue;

        unsigned int textureID = 0;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D,
                     0,
                     GL_RED,
                     face->glyph->bitmap.width,
                     face->glyph->bitmap.rows,
                     0,
                     GL_RED,
                     GL_UNSIGNED_BYTE,
                     face->glyph->bitmap.buffer);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        m_Glyphs.emplace(static_cast<char>(c),
                         Glyph{
                             textureID,
                             static_cast<int>(face->glyph->bitmap.width),
                             static_cast<int>(face->glyph->bitmap.rows),
                             face->glyph->bitmap_left,
                             face->glyph->bitmap_top,
                             static_cast<unsigned int>(face->glyph->advance.x),
                         });
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    FT_Done_Face(face);
    FT_Done_FreeType(library);
    return true;
}

void TextRenderer::DestroyGlyphs()
{
    for (const auto &[_, glyph] : m_Glyphs)
        glDeleteTextures(1, &glyph.textureID);
    m_Glyphs.clear();
}
