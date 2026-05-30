#include "ui/components/button.hpp"

#include "ui/renderer/text_renderer.hpp"

#include <cmath>
#include <utility>

namespace
{
constexpr unsigned int kButtonIndices[] = {
    0, 1, 2,
    2, 3, 0,
};

float SnapPixel(float value)
{
    return std::round(value);
}
}

Button::Button(float xPos, float yPos, float buttonWidth, float buttonHeight, Text textChild, ButtonStyle buttonStyle)
        : UIComponent(xPos, yPos),
      width(buttonWidth),
      height(buttonHeight),
      hovered(false),
      pressed(false),
            child(std::move(textChild)),
            style(buttonStyle),
      m_Shader("shader/ui_rect.vert", "shader/ui_rect.frag"),
      m_VAO(0),
      m_VBO(0),
      m_EBO(0),
      m_WasMouseDown(false)
{
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, 16 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(kButtonIndices), kButtonIndices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void *>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void *>(2 * sizeof(float)));

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

Button::Button(ButtonProps props)
    : Button(props.x, props.y, props.width, props.height, std::move(props.child), props.style)
{
    onClick = std::move(props.onClick);
    SetMargin(props.margin);
}

Button::~Button()
{
    if (m_EBO != 0)
        glDeleteBuffers(1, &m_EBO);
    if (m_VBO != 0)
        glDeleteBuffers(1, &m_VBO);
    if (m_VAO != 0)
        glDeleteVertexArrays(1, &m_VAO);
}

void Button::Update(GLFWwindow *window)
{
    double mouseX = 0.0;
    double mouseY = 0.0;
    glfwGetCursorPos(window, &mouseX, &mouseY);

    hovered = Contains(mouseX, mouseY);

    const bool mouseDown = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    if (hovered && mouseDown && !m_WasMouseDown)
        pressed = true;

    if (!mouseDown && m_WasMouseDown)
    {
        const bool shouldTriggerClick = pressed && hovered;
        pressed = false;
        if (shouldTriggerClick && onClick)
            onClick();
    }

    if (!hovered && !mouseDown)
        pressed = false;

    m_WasMouseDown = mouseDown;
}

UISize Button::Measure(const TextRenderer &textRenderer) const
{
    if (width > 0.0f && height > 0.0f)
        return UISize{width, height};

    const TextMetrics textMetrics = textRenderer.MeasureText(child);
    return UISize{
        width > 0.0f ? width : textMetrics.width + 36.0f,
        height > 0.0f ? height : textMetrics.lineHeight + 24.0f,
    };
}

void Button::SetLayoutRect(const UIRect &rect)
{
    UIComponent::SetLayoutRect(rect);
    width = rect.width;
    height = rect.height;
}

void Button::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    UpdateGeometry();

    const Color fillColor = CurrentColor();
    m_Shader.Bind();
    m_Shader.SetUniform2f("u_ScreenSize", static_cast<float>(screenWidth), static_cast<float>(screenHeight));
    m_Shader.SetUniform2f("u_Size", width, height);
    m_Shader.SetUniform1f("u_Radius", style.radius);
    m_Shader.SetUniform4f("u_Color", fillColor.r, fillColor.g, fillColor.b, fillColor.a);

    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);

    CenteredText(textRenderer).Render(textRenderer, screenWidth, screenHeight);
}

bool Button::Contains(double mouseX, double mouseY) const
{
    return mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height;
}

void Button::UpdateGeometry()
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

Color Button::CurrentColor() const
{
    if (pressed)
        return style.pressColor;
    if (hovered)
        return style.hoverColor;
    return style.normalColor;
}

Text Button::CenteredText(TextRenderer &textRenderer) const
{
    Text centered = child;
    const TextMetrics metrics = textRenderer.MeasureText(centered);
    centered.x = x + (width - metrics.width) * 0.5f;
    centered.y = y + (height - metrics.lineHeight) * 0.5f;
    return centered;
}