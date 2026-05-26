#ifndef UILIB_UI_BUTTON_HPP
#define UILIB_UI_BUTTON_HPP

#include <functional>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "shader.hpp"
#include "ui/text.hpp"

struct ButtonStyle
{
    Color normalColor;
    Color hoverColor;
    Color pressColor;
    float radius;

    ButtonStyle()
        : normalColor(Color::FromBytes(46, 120, 224)),
          hoverColor(Color::FromBytes(61, 143, 245)),
          pressColor(Color::FromBytes(28, 87, 171)),
          radius(14.0f)
    {
    }
};

class Button
{
public:
    float x;
    float y;
    float width;
    float height;

    bool hovered;
    bool pressed;

    Text child;
    ButtonStyle style;

    std::function<void()> onClick;

    Button(float xPos, float yPos, float buttonWidth, float buttonHeight, Text textChild = Text("Button"), ButtonStyle buttonStyle = ButtonStyle());
    ~Button();

    void Update(GLFWwindow *window);
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight);
    bool Contains(double mouseX, double mouseY) const;

private:
    void UpdateGeometry();
    Color CurrentColor() const;
    Text CenteredText(TextRenderer &textRenderer) const;

    Shader m_Shader;
    unsigned int m_VAO;
    unsigned int m_VBO;
    unsigned int m_EBO;
    bool m_WasMouseDown;
};

#endif // UILIB_UI_BUTTON_HPP
