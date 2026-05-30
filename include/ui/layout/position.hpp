#ifndef UILIB_UI_LAYOUT_POSITION_HPP
#define UILIB_UI_LAYOUT_POSITION_HPP

#include <memory>

#include "ui/components/component.hpp"
#include "ui/layout/alignment.hpp"

struct PositionProps
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float minWidth = 0.0f;
    float maxWidth = 0.0f;
    float minHeight = 0.0f;
    float maxHeight = 0.0f;
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    PositionAnchor anchor = PositionAnchor::TopLeft;
    EdgeInsets margin = EdgeInsets::All(0.0f);
};

class Position : public UIComponent
{
public:
    explicit Position(PositionProps props = PositionProps());

    void SetChild(std::unique_ptr<UIComponent> child);

    UISize Measure(const TextRenderer &textRenderer) const override;
    void Update(GLFWwindow *window) override;
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) override;

private:
    float m_Width;
    float m_Height;
    float m_MinWidth;
    float m_MaxWidth;
    float m_MinHeight;
    float m_MaxHeight;
    float m_OffsetX;
    float m_OffsetY;
    PositionAnchor m_Anchor;
    std::unique_ptr<UIComponent> m_Child;
};

#endif // UILIB_UI_LAYOUT_POSITION_HPP