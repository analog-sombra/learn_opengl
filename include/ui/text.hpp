#ifndef UILIB_UI_TEXT_HPP
#define UILIB_UI_TEXT_HPP

#include <string>
#include <unordered_map>
#include <utility>

#include <glad/glad.h>

#include "shader.hpp"
#include "ui/color.hpp"

struct TextMetrics
{
    float width;
    float lineHeight;
    float ascent;
};

class TextRenderer;

class Text
{
public:
    std::string value;
    float x;
    float y;
    float fontSize;
    Color color;

    Text(std::string textValue = "", float xPos = 0.0f, float yPos = 0.0f, float size = 18.0f, Color textColor = Color::White())
        : value(std::move(textValue)), x(xPos), y(yPos), fontSize(size), color(textColor)
    {
    }

    void Render(TextRenderer &renderer, int screenWidth, int screenHeight) const;
};

class TextRenderer
{
public:
    explicit TextRenderer(unsigned int pixelHeight = 48);
    TextRenderer(const std::string &fontPath, unsigned int pixelHeight);
    ~TextRenderer();

    bool IsReady() const;

    void RenderText(const Text &text, int screenWidth, int screenHeight);
    TextMetrics MeasureText(const Text &text) const;

    float ScaleForFontSize(float fontSize) const;

private:
    void RenderText(const std::string &text,
                    float x,
                    float y,
                    float scale,
                    Color color,
                    int screenWidth,
                    int screenHeight);

    TextMetrics MeasureText(const std::string &text, float scale) const;

    struct Glyph
    {
        unsigned int textureID;
        int width;
        int height;
        int bearingX;
        int bearingY;
        unsigned int advance;
    };

    bool LoadGlyphs(const std::string &fontPath, unsigned int pixelHeight);
    void DestroyGlyphs();

    std::unordered_map<char, Glyph> m_Glyphs;
    Shader m_Shader;
    unsigned int m_VAO;
    unsigned int m_VBO;
    unsigned int m_BasePixelHeight;
    float m_LineHeight;
    float m_Ascent;
    bool m_IsReady;
};

#endif // UILIB_UI_TEXT_HPP