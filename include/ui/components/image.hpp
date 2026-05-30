#ifndef UILIB_UI_COMPONENTS_IMAGE_HPP
#define UILIB_UI_COMPONENTS_IMAGE_HPP

#include <string>

#include "ui/components/component.hpp"
#include "ui/renderer/image_renderer.hpp"

struct ImageProps
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    std::string source;
    ObjectFit objectFit = ObjectFit::Contain;
    ObjectPosition objectPosition = ObjectPosition::Center();
    EdgeInsets margin = EdgeInsets::All(0.0f);
};

class Image : public UIComponent
{
public:
    explicit Image(ImageProps props = ImageProps());

    UISize Measure(const TextRenderer &textRenderer) const override;
    void SetLayoutRect(const UIRect &rect) override;
    void Render(TextRenderer &textRenderer, int screenWidth, int screenHeight) override;

    void SetSource(std::string source);
    void SetObjectFit(ObjectFit fit);
    void SetObjectPosition(ObjectPosition position);

private:
    std::string m_Source;
    float m_RequestedWidth;
    float m_RequestedHeight;
    float m_RenderWidth;
    float m_RenderHeight;
    ObjectFit m_ObjectFit;
    ObjectPosition m_ObjectPosition;
};

#endif // UILIB_UI_COMPONENTS_IMAGE_HPP
