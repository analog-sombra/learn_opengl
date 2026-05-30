#ifndef UILIB_UI_LAYOUT_COLUMN_HPP
#define UILIB_UI_LAYOUT_COLUMN_HPP

#include <memory>
#include <vector>

#include "ui/components/component.hpp"
#include "ui/layout/alignment.hpp"

struct ColumnProps
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float spacing = 0.0f;
    MainAxisAlignment mainAlignment = MainAxisAlignment::Start;
    CrossAxisAlignment crossAlignment = CrossAxisAlignment::Start;
    EdgeInsets padding = EdgeInsets::All(0.0f);
    EdgeInsets margin = EdgeInsets::All(0.0f);
};

class Column : public UIComponent
{
public:
    explicit Column(ColumnProps props = ColumnProps());

    void AddChild(std::unique_ptr<UIComponent> child);

    UISize Measure(const TextRenderer &textRenderer) const override;
    void Update(GLFWwindow *window) override;
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) override;

private:
    float m_Width;
    float m_Height;
    float m_Spacing;
    MainAxisAlignment m_MainAlignment;
    CrossAxisAlignment m_CrossAlignment;
    EdgeInsets m_Padding;
    std::vector<std::unique_ptr<UIComponent>> m_Children;
};

#endif // UILIB_UI_LAYOUT_COLUMN_HPP