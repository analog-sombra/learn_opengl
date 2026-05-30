#ifndef UILIB_UI_LAYOUT_FLEX_HPP
#define UILIB_UI_LAYOUT_FLEX_HPP

#include <memory>

#include "ui/components/component.hpp"

class Flexible : public UIComponent
{
public:
    explicit Flexible(int flex = 1, bool tight = false);

    void SetChild(std::unique_ptr<UIComponent> child);

    UISize Measure(const TextRenderer &textRenderer) const override;
    void SetLayoutRect(const UIRect &rect) override;
    void Update(GLFWwindow *window) override;
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) override;

    int FlexFactor() const override;
    bool IsTightFlex() const override;

private:
    int m_Flex;
    bool m_Tight;
    std::unique_ptr<UIComponent> m_Child;
};

class Expanded : public Flexible
{
public:
    explicit Expanded(int flex = 1);
};

#endif // UILIB_UI_LAYOUT_FLEX_HPP