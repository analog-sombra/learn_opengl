#ifndef UILIB_UI_UTILS_COLOR_HPP
#define UILIB_UI_UTILS_COLOR_HPP

struct Color
{
    float r;
    float g;
    float b;
    float a;

    constexpr Color()
        : r(1.0f), g(1.0f), b(1.0f), a(1.0f)
    {
    }

    constexpr Color(float red, float green, float blue, float alpha = 1.0f)
        : r(red), g(green), b(blue), a(alpha)
    {
    }

    static constexpr Color FromBytes(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha = 255)
    {
        return Color(red / 255.0f, green / 255.0f, blue / 255.0f, alpha / 255.0f);
    }

    static constexpr Color White()
    {
        return Color(1.0f, 1.0f, 1.0f, 1.0f);
    }

    static constexpr Color Black()
    {
        return Color(0.0f, 0.0f, 0.0f, 1.0f);
    }
};

#endif // UILIB_UI_UTILS_COLOR_HPP