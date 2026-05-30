#include "ui/components/text.hpp"

#include "ui/renderer/text_renderer.hpp"

void Text::Render(TextRenderer &renderer, int screenWidth, int screenHeight)
{
    renderer.RenderText(*this, screenWidth, screenHeight);
}

UISize Text::Measure(const TextRenderer &renderer) const
{
    const TextMetrics metrics = renderer.MeasureText(*this);
    return UISize{metrics.width, metrics.lineHeight};
}
