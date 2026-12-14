#pragma once

using u8 = unsigned char;
using u32 = unsigned int;

namespace art {

struct Color final {

    static Color fromARGB(u32 argb) {
        return Color{.alpha = static_cast<u8>((argb >> 24) & 0xFF),
                     .red = static_cast<u8>((argb >> 16) & 0xFF),
                     .green = static_cast<u8>((argb >> 8) & 0xFF),
                     .blue = static_cast<u8>((argb >> 0) & 0xFF)};
    }

    static Color fromARGB(u8 a, u8 r, u8 g, u8 b) {
        return Color{.alpha = a, .red = r, .green = g, .blue = b};
    }

    static Color fromRGB(u32 rgb) {
        return Color{.alpha = 0xFF,
                     .red = static_cast<u8>((rgb >> 16) & 0xFF),
                     .green = static_cast<u8>((rgb >> 8) & 0xFF),
                     .blue = static_cast<u8>((rgb >> 0) & 0xFF)};
    }

    static Color fromRGB(u8 r, u8 g, u8 b) {
        return Color{.alpha = 0xFF, .red = r, .green = g, .blue = b};
    }

    static Color BLACK() {
        return Color::fromRGB(0);
    }

    static Color RED() {
        return Color::fromRGB(0xFF0000);
    }

    static Color GREEN() {
        return Color::fromRGB(0x00FF00);
    }

    static Color BLUE() {
        return Color::fromRGB(0x0000FF);
    }

    static Color WHITE() {
        return Color::fromRGB(0xFFFFFF);
    }

    inline u32 argb() {
        return (alpha << 24) | (red << 16) | (green << 8) | blue;
    }
    inline u32 rgba() {
        return (red << 24) | (green << 16) | (blue << 8) | alpha;
    }

    u8 alpha, red, green, blue;
};

} // namespace art
