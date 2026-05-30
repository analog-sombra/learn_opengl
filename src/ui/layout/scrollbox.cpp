#include "ui/layout/scrollbox.hpp"

#include <algorithm>
#include <unordered_map>

#include <GLFW/glfw3.h>

namespace
{
struct ScrollCallbackState
{
    GLFWscrollfun previous = nullptr;
    double deltaY = 0.0;
};

std::unordered_map<GLFWwindow *, ScrollCallbackState> g_ScrollStates;

void ScrollCallback(GLFWwindow *window, double xoffset, double yoffset)
{
    (void)xoffset;
    auto it = g_ScrollStates.find(window);
    if (it == g_ScrollStates.end())
        return;

    it->second.deltaY += yoffset;
    if (it->second.previous)
        it->second.previous(window, xoffset, yoffset);
}

void EnsureScrollCallbackInstalled(GLFWwindow *window)
{
    if (!window)
        return;

    if (g_ScrollStates.find(window) != g_ScrollStates.end())
        return;

    ScrollCallbackState state;
    state.previous = glfwSetScrollCallback(window, ScrollCallback);
    g_ScrollStates.emplace(window, state);
}

double ConsumeScrollDelta(GLFWwindow *window)
{
    auto it = g_ScrollStates.find(window);
    if (it == g_ScrollStates.end())
        return 0.0;

    const double delta = it->second.deltaY;
    it->second.deltaY = 0.0;
    return delta;
}
}

ScrollBox::ScrollBox(ScrollBoxProps props)
    : UIComponent(props.x, props.y),
      m_Width(props.width),
      m_Height(props.height),
      m_ScrollSpeed(props.scrollSpeed),
      m_Padding(props.padding),
      m_OffsetY(0.0f)
{
    SetMargin(props.margin);
}

void ScrollBox::SetChild(std::unique_ptr<UIComponent> child)
{
    m_Child = std::move(child);
}

UISize ScrollBox::Measure(const TextRenderer &textRenderer) const
{
    if (m_Width > 0.0f && m_Height > 0.0f)
        return UISize{m_Width, m_Height};

    if (!m_Child)
        return UISize{m_Width, m_Height};

    const UISize childSize = m_Child->Measure(textRenderer);
    return UISize{
        m_Width > 0.0f ? m_Width : m_Padding.left + childSize.width + m_Padding.right,
        m_Height > 0.0f ? m_Height : m_Padding.top + childSize.height + m_Padding.bottom,
    };
}

void ScrollBox::Update(GLFWwindow *window)
{
    if (!m_Child)
        return;

    EnsureScrollCallbackInstalled(window);

    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        m_OffsetY += m_ScrollSpeed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        m_OffsetY -= m_ScrollSpeed;

    const double wheelDelta = ConsumeScrollDelta(window);
    if (wheelDelta != 0.0)
        m_OffsetY -= static_cast<float>(wheelDelta) * m_ScrollSpeed;

    if (m_OffsetY < 0.0f)
        m_OffsetY = 0.0f;

    m_Child->Update(window);
}

void ScrollBox::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    if (!m_Child)
        return;

    const UISize measured = Measure(textRenderer);
    const float ownWidth = m_Width > 0.0f ? m_Width : (m_LayoutWidth > 0.0f ? m_LayoutWidth : measured.width);
    const float ownHeight = m_Height > 0.0f ? m_Height : (m_LayoutHeight > 0.0f ? m_LayoutHeight : measured.height);

    const UISize childSize = m_Child->Measure(textRenderer);
    const float maxOffset = std::max(0.0f, childSize.height - std::max(0.0f, ownHeight - m_Padding.top - m_Padding.bottom));
    if (m_OffsetY > maxOffset)
        m_OffsetY = maxOffset;

    m_Child->SetLayoutRect(UIRect{
        x + m_Padding.left,
        y + m_Padding.top - m_OffsetY,
        std::max(0.0f, ownWidth - m_Padding.left - m_Padding.right),
        childSize.height,
    });
    m_Child->Render(textRenderer, screenWidth, screenHeight);
}
