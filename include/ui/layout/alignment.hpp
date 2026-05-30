#ifndef UILIB_UI_LAYOUT_ALIGNMENT_HPP
#define UILIB_UI_LAYOUT_ALIGNMENT_HPP

enum class MainAxisAlignment
{
    Start,
    Center,
    End,
    SpaceBetween,
    SpaceAround,
    SpaceEvenly,
};

enum class CrossAxisAlignment
{
    Start,
    Center,
    End,
    Stretch,
};

enum class AxisAlignment
{
    Start,
    Center,
    End,
    Stretch,
};

enum class PositionAnchor
{
    TopLeft,
    TopCenter,
    TopRight,
    CenterLeft,
    Center,
    CenterRight,
    BottomLeft,
    BottomCenter,
    BottomRight,
};

#endif // UILIB_UI_LAYOUT_ALIGNMENT_HPP