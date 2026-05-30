#include "ui/layout/column.hpp"

#include <algorithm>

namespace
{
float BaseMainContentHeight(const std::vector<std::unique_ptr<UIComponent>> &children,
                           const TextRenderer &textRenderer,
                           float baseSpacing,
                           float &outMaxWidth)
{
    float totalHeight = 0.0f;
    float maxWidth = 0.0f;
    for (std::size_t i = 0; i < children.size(); ++i)
    {
        const UIComponent &child = *children[i];
        const UISize childSize = child.Measure(textRenderer);
        const EdgeInsets margin = child.Margin();
        totalHeight += margin.top + childSize.height + margin.bottom;
        maxWidth = std::max(maxWidth, margin.left + childSize.width + margin.right);
        if (i + 1 < children.size())
            totalHeight += baseSpacing;
    }

    outMaxWidth = maxWidth;
    return totalHeight;
}
}

Column::Column(ColumnProps props)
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

void Column::AddChild(std::unique_ptr<UIComponent> child)
{
    m_Children.emplace_back(std::move(child));
}

UISize Column::Measure(const TextRenderer &textRenderer) const
{
    float maxWidth = 0.0f;
    const float contentHeight = BaseMainContentHeight(m_Children, textRenderer, m_Spacing, maxWidth);

    return UISize{
        m_Width > 0.0f ? m_Width : m_Padding.left + maxWidth + m_Padding.right,
        m_Height > 0.0f ? m_Height : m_Padding.top + contentHeight + m_Padding.bottom,
    };
}

void Column::Update(GLFWwindow *window)
{
    for (const auto &child : m_Children)
        child->Update(window);
}

void Column::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    const UISize measured = Measure(textRenderer);
    const float ownWidth = m_Width > 0.0f ? m_Width : (m_LayoutWidth > 0.0f ? m_LayoutWidth : measured.width);
    const float ownHeight = m_Height > 0.0f ? m_Height : (m_LayoutHeight > 0.0f ? m_LayoutHeight : measured.height);

    const float contentX = x + m_Padding.left;
    const float contentY = y + m_Padding.top;
    const float contentWidth = std::max(0.0f, ownWidth - m_Padding.left - m_Padding.right);
    const float contentHeight = std::max(0.0f, ownHeight - m_Padding.top - m_Padding.bottom);

    float fixedHeight = 0.0f;
    int totalFlex = 0;
    for (std::size_t i = 0; i < m_Children.size(); ++i)
    {
        const UIComponent &child = *m_Children[i];
        const UISize childSize = child.Measure(textRenderer);
        const EdgeInsets margin = child.Margin();
        if (child.FlexFactor() > 0)
            totalFlex += child.FlexFactor();
        else
            fixedHeight += margin.top + childSize.height + margin.bottom;
        if (i + 1 < m_Children.size())
            fixedHeight += m_Spacing;
    }

    const float availableForFlex = std::max(0.0f, contentHeight - fixedHeight);

    std::vector<float> childHeights(m_Children.size(), 0.0f);
    float occupiedHeight = 0.0f;
    for (std::size_t i = 0; i < m_Children.size(); ++i)
    {
        const UIComponent &child = *m_Children[i];
        const UISize childSize = child.Measure(textRenderer);
        const EdgeInsets margin = child.Margin();
        float mainSize = childSize.height;
        if (child.FlexFactor() > 0 && totalFlex > 0)
        {
            const float allocated = availableForFlex * static_cast<float>(child.FlexFactor()) / static_cast<float>(totalFlex);
            mainSize = child.IsTightFlex() ? allocated : std::min(childSize.height, allocated);
        }

        childHeights[i] = std::max(0.0f, mainSize);
        occupiedHeight += margin.top + childHeights[i] + margin.bottom;
        if (i + 1 < m_Children.size())
            occupiedHeight += m_Spacing;
    }

    float spacing = m_Spacing;
    float cursorY = contentY;
    const std::size_t gaps = m_Children.size() > 1 ? m_Children.size() - 1 : 0;
    const float childrenNoGapHeight = occupiedHeight - m_Spacing * static_cast<float>(gaps);

    if (m_MainAlignment == MainAxisAlignment::Center)
        cursorY = contentY + (contentHeight - occupiedHeight) * 0.5f;
    else if (m_MainAlignment == MainAxisAlignment::End)
        cursorY = contentY + (contentHeight - occupiedHeight);
    else if (m_MainAlignment == MainAxisAlignment::SpaceBetween && gaps > 0)
        spacing = std::max(0.0f, (contentHeight - childrenNoGapHeight) / static_cast<float>(gaps));
    else if (m_MainAlignment == MainAxisAlignment::SpaceAround && !m_Children.empty())
    {
        spacing = std::max(0.0f, (contentHeight - childrenNoGapHeight) / static_cast<float>(m_Children.size()));
        cursorY = contentY + spacing * 0.5f;
    }
    else if (m_MainAlignment == MainAxisAlignment::SpaceEvenly && !m_Children.empty())
    {
        spacing = std::max(0.0f, (contentHeight - childrenNoGapHeight) / static_cast<float>(m_Children.size() + 1));
        cursorY = contentY + spacing;
    }

    for (std::size_t i = 0; i < m_Children.size(); ++i)
    {
        auto &child = m_Children[i];
        const UISize childSize = child->Measure(textRenderer);
        const EdgeInsets margin = child->Margin();

        cursorY += margin.top;
        float childWidth = childSize.width > 0.0f ? childSize.width : std::max(0.0f, contentWidth - margin.left - margin.right);
        float childX = contentX + margin.left;

        if (m_CrossAlignment == CrossAxisAlignment::Stretch)
            childWidth = std::max(0.0f, contentWidth - margin.left - margin.right);
        else if (m_CrossAlignment == CrossAxisAlignment::Center)
            childX = contentX + (contentWidth - childWidth) * 0.5f;
        else if (m_CrossAlignment == CrossAxisAlignment::End)
            childX = contentX + contentWidth - childWidth - margin.right;

        child->SetLayoutRect(UIRect{childX, cursorY, childWidth, childHeights[i]});
        child->Render(textRenderer, screenWidth, screenHeight);
        cursorY += childHeights[i] + margin.bottom + spacing;
    }
}
