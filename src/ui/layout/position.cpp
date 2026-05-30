#include "ui/layout/position.hpp"

#include <algorithm>

namespace
{
float ClampWithBounds(float value, float minValue, float maxValue)
{
    const float upper = maxValue > 0.0f ? maxValue : value;
    return std::clamp(value, minValue, upper);
}
}

Position::Position(PositionProps props)
    : UIComponent(props.x, props.y),
      m_Width(props.width),
      m_Height(props.height),
      m_MinWidth(props.minWidth),
      m_MaxWidth(props.maxWidth),
      m_MinHeight(props.minHeight),
      m_MaxHeight(props.maxHeight),
      m_OffsetX(props.offsetX),
      m_OffsetY(props.offsetY),
      m_Anchor(props.anchor)
{
    SetMargin(props.margin);
}

void Position::SetChild(std::unique_ptr<UIComponent> child)
{
    m_Child = std::move(child);
}

UISize Position::Measure(const TextRenderer &textRenderer) const
{
    if (!m_Child)
        return UISize{ClampWithBounds(m_Width, m_MinWidth, m_MaxWidth), ClampWithBounds(m_Height, m_MinHeight, m_MaxHeight)};

    const UISize childSize = m_Child->Measure(textRenderer);
    return UISize{
        ClampWithBounds(m_Width > 0.0f ? m_Width : childSize.width, m_MinWidth, m_MaxWidth),
        ClampWithBounds(m_Height > 0.0f ? m_Height : childSize.height, m_MinHeight, m_MaxHeight),
    };
}

void Position::Update(GLFWwindow *window)
{
    if (m_Child)
        m_Child->Update(window);
}

void Position::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    if (!m_Child)
        return;

    const UISize measured = Measure(textRenderer);
    const float ownWidth = ClampWithBounds(m_Width > 0.0f ? m_Width : (m_LayoutWidth > 0.0f ? m_LayoutWidth : measured.width), m_MinWidth, m_MaxWidth);
    const float ownHeight = ClampWithBounds(m_Height > 0.0f ? m_Height : (m_LayoutHeight > 0.0f ? m_LayoutHeight : measured.height), m_MinHeight, m_MaxHeight);

    const UISize childSize = m_Child->Measure(textRenderer);
    const float childWidth = childSize.width;
    const float childHeight = childSize.height;

    float childX = x;
    float childY = y;

    switch (m_Anchor)
    {
    case PositionAnchor::TopLeft:
        childX = x;
        childY = y;
        break;
    case PositionAnchor::TopCenter:
        childX = x + (ownWidth - childWidth) * 0.5f;
        childY = y;
        break;
    case PositionAnchor::TopRight:
        childX = x + ownWidth - childWidth;
        childY = y;
        break;
    case PositionAnchor::CenterLeft:
        childX = x;
        childY = y + (ownHeight - childHeight) * 0.5f;
        break;
    case PositionAnchor::Center:
        childX = x + (ownWidth - childWidth) * 0.5f;
        childY = y + (ownHeight - childHeight) * 0.5f;
        break;
    case PositionAnchor::CenterRight:
        childX = x + ownWidth - childWidth;
        childY = y + (ownHeight - childHeight) * 0.5f;
        break;
    case PositionAnchor::BottomLeft:
        childX = x;
        childY = y + ownHeight - childHeight;
        break;
    case PositionAnchor::BottomCenter:
        childX = x + (ownWidth - childWidth) * 0.5f;
        childY = y + ownHeight - childHeight;
        break;
    case PositionAnchor::BottomRight:
        childX = x + ownWidth - childWidth;
        childY = y + ownHeight - childHeight;
        break;
    }

    childX += m_OffsetX;
    childY += m_OffsetY;

    m_Child->SetLayoutRect(UIRect{childX, childY, std::max(0.0f, childWidth), std::max(0.0f, childHeight)});
    m_Child->Render(textRenderer, screenWidth, screenHeight);
}
