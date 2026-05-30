#ifndef UILIB_UI_UTILS_SPACING_HPP
#define UILIB_UI_UTILS_SPACING_HPP

struct UISize
{
    float width;
    float height;
};

struct UIRect
{
    float x;
    float y;
    float width;
    float height;
};

struct EdgeInsets
{
    float left;
    float top;
    float right;
    float bottom;

    static constexpr EdgeInsets All(float value)
    {
        return EdgeInsets{value, value, value, value};
    }

    static constexpr EdgeInsets Symmetric(float horizontal, float vertical)
    {
        return EdgeInsets{horizontal, vertical, horizontal, vertical};
    }

    static constexpr EdgeInsets Only(float leftValue, float topValue, float rightValue, float bottomValue)
    {
        return EdgeInsets{leftValue, topValue, rightValue, bottomValue};
    }
};

#endif // UILIB_UI_UTILS_SPACING_HPP