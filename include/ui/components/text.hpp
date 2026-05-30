#ifndef UILIB_UI_COMPONENTS_TEXT_HPP
#define UILIB_UI_COMPONENTS_TEXT_HPP

#include <string>
#include <utility>

#include "ui/components/component.hpp"
#include "ui/utils/color.hpp"

class TextRenderer;

struct TextProps
{
    std::string text = "";
    float x = 0.0f;
    float y = 0.0f;
    float fontSize = 18.0f;
    Color color = Color::White();
    EdgeInsets margin = EdgeInsets::All(0.0f);
};

class Text : public UIComponent
{
public:
    std::string value;
    float fontSize;
    Color color;

    Text(std::string textValue = "", float xPos = 0.0f, float yPos = 0.0f, float size = 18.0f, Color textColor = Color::White())
        : UIComponent(xPos, yPos),
          value(std::move(textValue)),
          fontSize(size),
          color(textColor)
    {
    }

    explicit Text(TextProps props)
        : UIComponent(props.x, props.y),
          value(std::move(props.text)),
          fontSize(props.fontSize),
          color(props.color)
    {
        SetMargin(props.margin);
    }

    UISize Measure(const TextRenderer &renderer) const override;
    void Render(TextRenderer &renderer, int screenWidth, int screenHeight) override;
};

class Title : public Text
{
public:
    explicit Title(TextProps props)
        : Text(std::move(props))
    {
    }
};

class Subtitle : public Text
{
public:
    explicit Subtitle(TextProps props)
        : Text(std::move(props))
    {
    }
};

#endif // UILIB_UI_COMPONENTS_TEXT_HPP