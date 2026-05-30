#include "ui/layout/flex.hpp"

#include <algorithm>

Flexible::Flexible(int flex, bool tight)
    : UIComponent(0.0f, 0.0f),
      m_Flex(std::max(1, flex)),
      m_Tight(tight),
      m_Child(nullptr)
{
}

void Flexible::SetChild(std::unique_ptr<UIComponent> child)
{
    m_Child = std::move(child);
}

UISize Flexible::Measure(const TextRenderer &textRenderer) const
{
    if (!m_Child)
        return UISize{0.0f, 0.0f};
    return m_Child->Measure(textRenderer);
}

void Flexible::SetLayoutRect(const UIRect &rect)
{
    UIComponent::SetLayoutRect(rect);
    if (!m_Child)
        return;

    m_Child->SetLayoutRect(rect);
}

void Flexible::Update(GLFWwindow *window)
{
    if (m_Child)
        m_Child->Update(window);
}

void Flexible::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    if (m_Child)
        m_Child->Render(textRenderer, screenWidth, screenHeight);
}

int Flexible::FlexFactor() const
{
    return m_Flex;
}

bool Flexible::IsTightFlex() const
{
    return m_Tight;
}

Expanded::Expanded(int flex)
    : Flexible(flex, true)
{
}