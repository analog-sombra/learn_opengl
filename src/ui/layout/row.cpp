#include "ui/layout/row.hpp"

#include <algorithm>

Row::Row(RowProps props)
    : UIComponent(props.x, props.y),
      m_Width(props.width),
      m_Height(props.height),
      m_Spacing(props.spacing),
      m_MainAlignment(props.mainAlignment),
      m_CrossAlignment(props.crossAlignment),
      m_Padding(props.padding)
{
    SetMargin(props.margin);
}

void Row::AddChild(std::unique_ptr<UIComponent> child)
{
    m_Children.emplace_back(std::move(child));
}

UISize Row::Measure(const TextRenderer &textRenderer) const
{
    float totalWidth = m_Padding.left + m_Padding.right;
    float maxHeight = 0.0f;
    for (std::size_t i = 0; i < m_Children.size(); ++i)
    {
        const UIComponent &child = *m_Children[i];
        const UISize childSize = child.Measure(textRenderer);
        const EdgeInsets margin = child.Margin();
        maxHeight = std::max(maxHeight, margin.top + childSize.height + margin.bottom);
        totalWidth += margin.left + childSize.width + margin.right;
        if (i + 1 < m_Children.size())
            totalWidth += m_Spacing;
    }

    return UISize{
        m_Width > 0.0f ? m_Width : totalWidth,
        m_Height > 0.0f ? m_Height : m_Padding.top + maxHeight + m_Padding.bottom,
    };
}

void Row::Update(GLFWwindow *window)
{
    for (const auto &child : m_Children)
        child->Update(window);
}

void Row::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    const UISize measured = Measure(textRenderer);
    const float ownWidth = m_Width > 0.0f ? m_Width : (m_LayoutWidth > 0.0f ? m_LayoutWidth : measured.width);
    const float ownHeight = m_Height > 0.0f ? m_Height : (m_LayoutHeight > 0.0f ? m_LayoutHeight : measured.height);

    float cursorX = x + m_Padding.left;
    const float contentY = y + m_Padding.top;
    const float contentWidth = std::max(0.0f, ownWidth - m_Padding.left - m_Padding.right);
    const float contentHeight = std::max(0.0f, ownHeight - m_Padding.top - m_Padding.bottom);

    float fixedWidth = 0.0f;
    int totalFlex = 0;
    for (std::size_t i = 0; i < m_Children.size(); ++i)
    {
        const UIComponent &child = *m_Children[i];
        const UISize childSize = child.Measure(textRenderer);
        const EdgeInsets margin = child.Margin();
        if (child.FlexFactor() > 0)
            totalFlex += child.FlexFactor();
        else
            fixedWidth += margin.left + childSize.width + margin.right;
        if (i + 1 < m_Children.size())
            fixedWidth += m_Spacing;
    }

    const float availableForFlex = std::max(0.0f, contentWidth - fixedWidth);

    std::vector<float> childWidths(m_Children.size(), 0.0f);
    float occupiedWidth = 0.0f;
    for (std::size_t i = 0; i < m_Children.size(); ++i)
    {
        const UIComponent &child = *m_Children[i];
        const UISize childSize = child.Measure(textRenderer);
        const EdgeInsets margin = child.Margin();
        float mainSize = childSize.width;
        if (child.FlexFactor() > 0 && totalFlex > 0)
        {
            const float allocated = availableForFlex * static_cast<float>(child.FlexFactor()) / static_cast<float>(totalFlex);
            mainSize = child.IsTightFlex() ? allocated : std::min(childSize.width, allocated);
        }

        childWidths[i] = std::max(0.0f, mainSize);
        occupiedWidth += margin.left + childWidths[i] + margin.right;
        if (i + 1 < m_Children.size())
            occupiedWidth += m_Spacing;
    }

    float spacing = m_Spacing;
    const std::size_t gaps = m_Children.size() > 1 ? m_Children.size() - 1 : 0;
    const float childrenNoGapWidth = occupiedWidth - m_Spacing * static_cast<float>(gaps);

    if (m_MainAlignment == MainAxisAlignment::Center)
        cursorX = x + m_Padding.left + (contentWidth - occupiedWidth) * 0.5f;
    else if (m_MainAlignment == MainAxisAlignment::End)
        cursorX = x + m_Padding.left + (contentWidth - occupiedWidth);
    else if (m_MainAlignment == MainAxisAlignment::SpaceBetween && gaps > 0)
        spacing = std::max(0.0f, (contentWidth - childrenNoGapWidth) / static_cast<float>(gaps));
    else if (m_MainAlignment == MainAxisAlignment::SpaceAround && !m_Children.empty())
    {
        spacing = std::max(0.0f, (contentWidth - childrenNoGapWidth) / static_cast<float>(m_Children.size()));
        cursorX = x + m_Padding.left + spacing * 0.5f;
    }
    else if (m_MainAlignment == MainAxisAlignment::SpaceEvenly && !m_Children.empty())
    {
        spacing = std::max(0.0f, (contentWidth - childrenNoGapWidth) / static_cast<float>(m_Children.size() + 1));
        cursorX = x + m_Padding.left + spacing;
    }

    for (std::size_t i = 0; i < m_Children.size(); ++i)
    {
        auto &child = m_Children[i];
        const UISize childSize = child->Measure(textRenderer);
        const EdgeInsets margin = child->Margin();

        cursorX += margin.left;
        float childHeight = childSize.height > 0.0f ? childSize.height : std::max(0.0f, contentHeight - margin.top - margin.bottom);
        float childY = contentY + margin.top;

        if (m_CrossAlignment == CrossAxisAlignment::Stretch)
            childHeight = std::max(0.0f, contentHeight - margin.top - margin.bottom);
        else if (m_CrossAlignment == CrossAxisAlignment::Center)
            childY = contentY + (contentHeight - childHeight) * 0.5f;
        else if (m_CrossAlignment == CrossAxisAlignment::End)
            childY = contentY + contentHeight - childHeight - margin.bottom;

        child->SetLayoutRect(UIRect{cursorX, childY, childWidths[i], childHeight});
        child->Render(textRenderer, screenWidth, screenHeight);
        cursorX += childWidths[i] + margin.right + spacing;
    }
}
