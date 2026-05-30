#include "ui/layout/stack.hpp"

#include <algorithm>

Stack::Stack(StackProps props)
    : UIComponent(props.x, props.y),
      m_Width(props.width),
      m_Height(props.height),
      m_Padding(props.padding)
{
    SetMargin(props.margin);
}

void Stack::AddChild(std::unique_ptr<UIComponent> child)
{
    m_Children.emplace_back(std::move(child));
}

UISize Stack::Measure(const TextRenderer &textRenderer) const
{
    float maxWidth = 0.0f;
    float maxHeight = 0.0f;
    for (const auto &child : m_Children)
    {
        const UISize childSize = child->Measure(textRenderer);
        const EdgeInsets margin = child->Margin();
        maxWidth = std::max(maxWidth, margin.left + childSize.width + margin.right);
        maxHeight = std::max(maxHeight, margin.top + childSize.height + margin.bottom);
    }

    return UISize{
        m_Width > 0.0f ? m_Width : m_Padding.left + maxWidth + m_Padding.right,
        m_Height > 0.0f ? m_Height : m_Padding.top + maxHeight + m_Padding.bottom,
    };
}

void Stack::Update(GLFWwindow *window)
{
    for (const auto &child : m_Children)
        child->Update(window);
}

void Stack::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    const UISize measured = Measure(textRenderer);
    const float ownWidth = m_Width > 0.0f ? m_Width : (m_LayoutWidth > 0.0f ? m_LayoutWidth : measured.width);
    const float ownHeight = m_Height > 0.0f ? m_Height : (m_LayoutHeight > 0.0f ? m_LayoutHeight : measured.height);
    const float contentWidth = std::max(0.0f, ownWidth - m_Padding.left - m_Padding.right);
    const float contentHeight = std::max(0.0f, ownHeight - m_Padding.top - m_Padding.bottom);

    for (const auto &child : m_Children)
    {
        const UISize childSize = child->Measure(textRenderer);
        const EdgeInsets margin = child->Margin();
        child->SetLayoutRect(UIRect{
            x + m_Padding.left + margin.left,
            y + m_Padding.top + margin.top,
            childSize.width > 0.0f ? childSize.width : std::max(0.0f, contentWidth - margin.left - margin.right),
            childSize.height > 0.0f ? childSize.height : std::max(0.0f, contentHeight - margin.top - margin.bottom),
        });
        child->Render(textRenderer, screenWidth, screenHeight);
    }
}
