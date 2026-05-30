#ifndef UILIB_UI_LAYOUT_SCROLLBOX_HPP
#define UILIB_UI_LAYOUT_SCROLLBOX_HPP

#include <memory>

#include "ui/components/component.hpp"

struct ScrollBoxProps
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float scrollSpeed = 20.0f;
    EdgeInsets padding = EdgeInsets::All(0.0f);
    EdgeInsets margin = EdgeInsets::All(0.0f);
};

class ScrollBox : public UIComponent
{
public:
    explicit ScrollBox(ScrollBoxProps props = ScrollBoxProps());

    void SetChild(std::unique_ptr<UIComponent> child);

    UISize Measure(const TextRenderer &textRenderer) const override;
    void Update(GLFWwindow *window) override;
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) override;

private:
    float m_Width;
    float m_Height;
    float m_ScrollSpeed;
    EdgeInsets m_Padding;
    float m_OffsetY;
    std::unique_ptr<UIComponent> m_Child;
};

#endif // UILIB_UI_LAYOUT_SCROLLBOX_HPP