#include "ui/components/image.hpp"

#include <algorithm>
#include <utility>

Image::Image(ImageProps props)
    : UIComponent(props.x, props.y),
      m_Source(std::move(props.source)),
    m_RequestedWidth(props.width),
    m_RequestedHeight(props.height),
    m_RenderWidth(props.width),
    m_RenderHeight(props.height),
      m_ObjectFit(props.objectFit),
      m_ObjectPosition(props.objectPosition)
{
    SetMargin(props.margin);
}

UISize Image::Measure(const TextRenderer &textRenderer) const
{
    (void)textRenderer;

    int intrinsicW = 0;
    int intrinsicH = 0;
    const bool hasIntrinsic = ImageRenderer::Instance().QueryImageSize(m_Source, false, intrinsicW, intrinsicH) && intrinsicW > 0 && intrinsicH > 0;

    float width = m_RequestedWidth;
    float height = m_RequestedHeight;

    if (hasIntrinsic)
    {
        if (width <= 0.0f && height <= 0.0f)
        {
            width = static_cast<float>(intrinsicW);
            height = static_cast<float>(intrinsicH);
        }
        else if (width > 0.0f && height <= 0.0f)
        {
            height = width * (static_cast<float>(intrinsicH) / static_cast<float>(intrinsicW));
        }
        else if (height > 0.0f && width <= 0.0f)
        {
            width = height * (static_cast<float>(intrinsicW) / static_cast<float>(intrinsicH));
        }
    }

    if (width <= 0.0f && height <= 0.0f)
        return UISize{220.0f, 140.0f};
    if (width <= 0.0f)
        width = height;
    if (height <= 0.0f)
        height = width;

    return UISize{width, height};
}

void Image::SetLayoutRect(const UIRect &rect)
{
    UIComponent::SetLayoutRect(rect);
    m_RenderWidth = rect.width;
    m_RenderHeight = rect.height;
}

void Image::Render(TextRenderer &textRenderer, int screenWidth, int screenHeight)
{
    (void)textRenderer;

    const MediaDrawParams params{
        .x = x,
        .y = y,
        .width = m_RenderWidth,
        .height = m_RenderHeight,
        .fit = m_ObjectFit,
        .position = m_ObjectPosition,
    };

    ImageRenderer::Instance().Render(m_Source, false, params, screenWidth, screenHeight);
}

void Image::SetSource(std::string source)
{
    m_Source = std::move(source);
}

void Image::SetObjectFit(ObjectFit fit)
{
    m_ObjectFit = fit;
}

void Image::SetObjectPosition(ObjectPosition position)
{
    m_ObjectPosition.x = std::clamp(position.x, 0.0f, 1.0f);
    m_ObjectPosition.y = std::clamp(position.y, 0.0f, 1.0f);
}
