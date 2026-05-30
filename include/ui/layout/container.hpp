#ifndef UILIB_UI_LAYOUT_CONTAINER_HPP
#define UILIB_UI_LAYOUT_CONTAINER_HPP

#include <memory>

#include "shader.hpp"
#include "ui/components/component.hpp"
#include "ui/layout/alignment.hpp"
#include "ui/utils/color.hpp"

struct ContainerProps
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float minWidth = 0.0f;
    float maxWidth = 0.0f;
    float minHeight = 0.0f;
    float maxHeight = 0.0f;
    float radius = 14.0f;
    Color backgroundColor = Color(0.0f, 0.0f, 0.0f, 0.0f);
    AxisAlignment childHorizontalAlignment = AxisAlignment::Start;
    AxisAlignment childVerticalAlignment = AxisAlignment::Start;
    bool clipContent = true;
    EdgeInsets padding = EdgeInsets::All(0.0f);
    EdgeInsets margin = EdgeInsets::All(0.0f);
};

class Container : public UIComponent
{
public:
    explicit Container(ContainerProps props = ContainerProps());
    ~Container() override;

    void SetChild(std::unique_ptr<UIComponent> child);

    UISize Measure(const TextRenderer &textRenderer) const override;
    void Update(GLFWwindow *window) override;
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) override;

private:
    void UpdateGeometry(float width, float height);

    float m_Width;
    float m_Height;
    float m_MinWidth;
    float m_MaxWidth;
    float m_MinHeight;
    float m_MaxHeight;
    float m_Radius;
    Color m_BackgroundColor;
    AxisAlignment m_ChildHorizontalAlignment;
    AxisAlignment m_ChildVerticalAlignment;
    bool m_ClipContent;
    EdgeInsets m_Padding;
    std::unique_ptr<UIComponent> m_Child;

    Shader m_Shader;
    unsigned int m_VAO;
    unsigned int m_VBO;
    unsigned int m_EBO;
};

#endif // UILIB_UI_LAYOUT_CONTAINER_HPP