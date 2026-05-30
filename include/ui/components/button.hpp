#ifndef UILIB_UI_COMPONENTS_BUTTON_HPP
#define UILIB_UI_COMPONENTS_BUTTON_HPP

#include <functional>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "shader.hpp"
#include "ui/components/component.hpp"
#include "ui/components/text.hpp"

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

struct ButtonProps
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    Text child = Text("Button");
    ButtonStyle style = ButtonStyle();
    std::function<void()> onClick = nullptr;
    EdgeInsets margin = EdgeInsets::All(0.0f);
};

class Button : public UIComponent
{
public:
    float width;
    float height;

    bool hovered;
    bool pressed;

    Text child;
    ButtonStyle style;

    std::function<void()> onClick;

    Button(float xPos, float yPos, float buttonWidth, float buttonHeight, Text textChild = Text("Button"), ButtonStyle buttonStyle = ButtonStyle());
    explicit Button(ButtonProps props);
    ~Button();

    UISize Measure(const TextRenderer &textRenderer) const override;
    void SetLayoutRect(const UIRect &rect) override;
    void Update(GLFWwindow *window) override;
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) override;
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

#endif // UILIB_UI_COMPONENTS_BUTTON_HPP
