#ifndef UILIB_UI_COMPONENTS_COMPONENT_HPP
#define UILIB_UI_COMPONENTS_COMPONENT_HPP

class TextRenderer;
struct GLFWwindow;

#include <string>

#include "ui/utils/spacing.hpp"

class UIComponent
{
public:
    float x;
    float y;

    UIComponent(float xPos = 0.0f, float yPos = 0.0f)
        : x(xPos), y(yPos)
    {
    }

    virtual ~UIComponent();

    virtual void Update(GLFWwindow *window)
    {
        (void)window;
    }

    virtual UISize Measure(const TextRenderer &textRenderer) const = 0;

    virtual int FlexFactor() const
    {
        return 0;
    }

    virtual bool IsTightFlex() const
    {
        return false;
    }

    virtual void SetLayoutRect(const UIRect &rect)
    {
        x = rect.x;
        y = rect.y;
        m_LayoutWidth = rect.width;
        m_LayoutHeight = rect.height;
    }

    UIRect LayoutRect() const
    {
        return UIRect{x, y, m_LayoutWidth, m_LayoutHeight};
    }

    void SetMargin(const EdgeInsets &margin)
    {
        m_Margin = margin;
    }

    const EdgeInsets &Margin() const
    {
        return m_Margin;
    }

    void SetKey(const std::string &key);
    const std::string &Key() const;

    void SetId(const std::string &id)
    {
        SetKey(id);
    }

    const std::string &Id() const
    {
        return Key();
    }

    virtual void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) = 0;

protected:
    float m_LayoutWidth = 0.0f;
    float m_LayoutHeight = 0.0f;
    EdgeInsets m_Margin = EdgeInsets::All(0.0f);
    std::string m_Key;
};

#endif // UILIB_UI_COMPONENTS_COMPONENT_HPP