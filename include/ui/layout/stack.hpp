#ifndef UILIB_UI_LAYOUT_STACK_HPP
#define UILIB_UI_LAYOUT_STACK_HPP

#include <memory>
#include <vector>

#include "ui/components/component.hpp"

struct StackProps
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    EdgeInsets padding = EdgeInsets::All(0.0f);
    EdgeInsets margin = EdgeInsets::All(0.0f);
};

class Stack : public UIComponent
{
public:
    explicit Stack(StackProps props = StackProps());

    void AddChild(std::unique_ptr<UIComponent> child);

    UISize Measure(const TextRenderer &textRenderer) const override;
    void Update(GLFWwindow *window) override;
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) override;

private:
    float m_Width;
    float m_Height;
    EdgeInsets m_Padding;
    std::vector<std::unique_ptr<UIComponent>> m_Children;
};

#endif // UILIB_UI_LAYOUT_STACK_HPP