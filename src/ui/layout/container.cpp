#include "ui/layout/container.hpp"

#include <algorithm>
#include <cmath>

#include <glad/glad.h>

#include "ui/components/text.hpp"

namespace
{
constexpr unsigned int kContainerIndices[] = {
    0, 1, 2,
    2, 3, 0,
};

float ClampWithBounds(float value, float minValue, float maxValue)
{
    const float upper = maxValue > 0.0f ? maxValue : value;
    return std::clamp(value, minValue, upper);
}

float SnapPixel(float value)
{
    return std::round(value);
}
}

Container::Container(ContainerProps props)
    : UIComponent(props.x, props.y),
      m_Width(props.width),
      m_Height(props.height),
      m_MinWidth(props.minWidth),
      m_MaxWidth(props.maxWidth),
      m_MinHeight(props.minHeight),
      m_MaxHeight(props.maxHeight),
      m_Radius(props.radius),
      m_BackgroundColor(props.backgroundColor),
    m_ChildHorizontalAlignment(props.childHorizontalAlignment),
    m_ChildVerticalAlignment(props.childVerticalAlignment),
            m_ClipContent(props.clipContent),
      m_Padding(props.padding),
      m_Child(nullptr),
      m_Shader("shader/ui_rect.vert", "shader/ui_rect.frag"),
      m_VAO(0),
      m_VBO(0),
      m_EBO(0)
{
    SetMargin(props.margin);

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, 16 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(kContainerIndices), kContainerIndices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void *>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void *>(2 * sizeof(float)));

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

Container::~Container()
{
    if (m_EBO != 0)
        glDeleteBuffers(1, &m_EBO);
    if (m_VBO != 0)
        glDeleteBuffers(1, &m_VBO);
    if (m_VAO != 0)
        glDeleteVertexArrays(1, &m_VAO);
}

void Container::SetChild(std::unique_ptr<UIComponent> child)
{
    m_Child = std::move(child);
}

UISize Container::Measure(const TextRenderer &textRenderer) const
{
    if (m_Width > 0.0f && m_Height > 0.0f)
        return UISize{ClampWithBounds(m_Width, m_MinWidth, m_MaxWidth), ClampWithBounds(m_Height, m_MinHeight, m_MaxHeight)};

    if (!m_Child)
        return UISize{ClampWithBounds(m_Width, m_MinWidth, m_MaxWidth), ClampWithBounds(m_Height, m_MinHeight, m_MaxHeight)};

    const UISize childSize = m_Child->Measure(textRenderer);
    return UISize{
        ClampWithBounds(m_Width > 0.0f ? m_Width : m_Padding.left + childSize.width + m_Padding.right, m_MinWidth, m_MaxWidth),
        ClampWithBounds(m_Height > 0.0f ? m_Height : m_Padding.top + childSize.height + m_Padding.bottom, m_MinHeight, m_MaxHeight),
    };
}

void Container::Update(GLFWwindow *window)
{
    if (m_Child)
        m_Child->Update(window);
}

void Container::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    const UISize measured = Measure(textRenderer);
    const float ownWidth = ClampWithBounds(m_Width > 0.0f ? m_Width : (m_LayoutWidth > 0.0f ? m_LayoutWidth : measured.width), m_MinWidth, m_MaxWidth);
    const float ownHeight = ClampWithBounds(m_Height > 0.0f ? m_Height : (m_LayoutHeight > 0.0f ? m_LayoutHeight : measured.height), m_MinHeight, m_MaxHeight);

    if (m_BackgroundColor.a > 0.0f)
    {
        UpdateGeometry(ownWidth, ownHeight);

        m_Shader.Bind();
        m_Shader.SetUniform2f("u_ScreenSize", static_cast<float>(screenWidth), static_cast<float>(screenHeight));
        m_Shader.SetUniform2f("u_Size", ownWidth, ownHeight);
        m_Shader.SetUniform1f("u_Radius", m_Radius);
        m_Shader.SetUniform4f("u_Color", m_BackgroundColor.r, m_BackgroundColor.g, m_BackgroundColor.b, m_BackgroundColor.a);

        glBindVertexArray(m_VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
        glBindVertexArray(0);
    }

    if (!m_Child)
        return;

    const float contentX = x + m_Padding.left;
    const float contentY = y + m_Padding.top;
    const float contentWidth = std::max(0.0f, ownWidth - m_Padding.left - m_Padding.right);
    const float contentHeight = std::max(0.0f, ownHeight - m_Padding.top - m_Padding.bottom);

    const UISize childMeasured = m_Child->Measure(textRenderer);
    float childWidth = childMeasured.width > 0.0f ? childMeasured.width : contentWidth;
    float childHeight = childMeasured.height > 0.0f ? childMeasured.height : contentHeight;
    float childX = contentX;
    float childY = contentY;

    if (m_ChildHorizontalAlignment == AxisAlignment::Stretch)
        childWidth = contentWidth;
    else if (m_ChildHorizontalAlignment == AxisAlignment::Center)
        childX = contentX + (contentWidth - childWidth) * 0.5f;
    else if (m_ChildHorizontalAlignment == AxisAlignment::End)
        childX = contentX + contentWidth - childWidth;

    if (m_ChildVerticalAlignment == AxisAlignment::Stretch)
        childHeight = contentHeight;
    else if (m_ChildVerticalAlignment == AxisAlignment::Center)
        childY = contentY + (contentHeight - childHeight) * 0.5f;
    else if (m_ChildVerticalAlignment == AxisAlignment::End)
        childY = contentY + contentHeight - childHeight;

    m_Child->SetLayoutRect(UIRect{childX, childY, std::max(0.0f, childWidth), std::max(0.0f, childHeight)});

    GLint priorScissorBox[4] = {0, 0, 0, 0};
    const GLboolean hadScissor = glIsEnabled(GL_SCISSOR_TEST);
    if (hadScissor)
        glGetIntegerv(GL_SCISSOR_BOX, priorScissorBox);

    if (m_ClipContent)
    {
        const int clipX = static_cast<int>(std::floor(contentX));
        const int clipY = static_cast<int>(std::floor(static_cast<float>(screenHeight) - (contentY + contentHeight)));
        const int clipW = static_cast<int>(std::ceil(contentWidth));
        const int clipH = static_cast<int>(std::ceil(contentHeight));

        if (!hadScissor)
            glEnable(GL_SCISSOR_TEST);
        glScissor(clipX, clipY, clipW, clipH);
    }

    m_Child->Render(textRenderer, screenWidth, screenHeight);

    if (m_ClipContent)
    {
        if (hadScissor)
            glScissor(priorScissorBox[0], priorScissorBox[1], priorScissorBox[2], priorScissorBox[3]);
        else
            glDisable(GL_SCISSOR_TEST);
    }
}

void Container::UpdateGeometry(float width, float height)
{
    const float snappedX = SnapPixel(x);
    const float snappedY = SnapPixel(y);
    const float snappedW = std::max(1.0f, SnapPixel(width));
    const float snappedH = std::max(1.0f, SnapPixel(height));

    const float vertices[] = {
        snappedX, snappedY, 0.0f, 0.0f,
        snappedX + snappedW, snappedY, 1.0f, 0.0f,
        snappedX + snappedW, snappedY + snappedH, 1.0f, 1.0f,
        snappedX, snappedY + snappedH, 0.0f, 1.0f,
    };

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
