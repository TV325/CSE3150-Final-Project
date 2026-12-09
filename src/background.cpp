#include "background.h"

#include <cmath>

namespace{
constexpr Color deepSpace{10, 14, 31, 255};
constexpr Color gridColor{32, 52, 79, 110};

float StarPulse(int index, float timeSeconds){
    const float phase = index * 1.731f;
    return 0.55f + 0.45f * std::sin(timeSeconds * 1.4f + phase);
}
}

void ArenaBackground::Draw(float timeSeconds) const{
    const int width = GetScreenWidth();
    const int height = GetScreenHeight();

    // Layered dark blue field with a softly shifting violet/teal glow.
    DrawRectangleGradientV(0, 0, width, height, Color{16, 25, 50, 255}, deepSpace);
    const float glowX = width * (0.52f + 0.035f * std::sin(timeSeconds * 0.18f));
    const float glowY = height * 0.46f;
    for (int ring = 9; ring >= 0; --ring){
        const float radius = (width * 0.095f) + ring * 31.0f;
        const unsigned char alpha = static_cast<unsigned char>(4 + (9 - ring) * 2);
        DrawCircleGradient(Vector2{glowX, glowY}, radius, Color{53, 100, 147, alpha}, Color{28, 35, 74, 0});
    }

    // Sparse, deterministic stars with a gentle pulse.
    for (int i = 0; i < 42; ++i){
        const int x = (i * 197 + 43) % (width > 0 ? width : 1);
        const int y = (i * 131 + 29) % (height > 0 ? height : 1);
        const unsigned char alpha = static_cast<unsigned char>(75 + 160 * StarPulse(i, timeSeconds));
        const float radius = (i % 7 == 0) ? 2.0f : 1.0f;
        DrawCircleV(Vector2{static_cast<float>(x), static_cast<float>(y)}, radius, Color{157, 211, 239, alpha});
    }

    // Faint technical grid and inset frame give the play area a contained arena feel.
    const float drift = std::fmod(timeSeconds * 5.0f, 64.0f);
    for (float x = -64.0f + drift; x < width + 64.0f; x += 64.0f)
        DrawLine(static_cast<int>(x), 0, static_cast<int>(x), height, gridColor);
    for (int y = 0; y < height; y += 64)
        DrawLine(0, y, width, y, gridColor);

    DrawRectangleLinesEx(Rectangle{18, 18, static_cast<float>(width - 36), static_cast<float>(height - 36)}, 2.0f, Color{73, 134, 176, 105});
    DrawLine(18, 76, 18, 150, Color{101, 222, 222, 190});
    DrawLine(width - 18, height - 150, width - 18, height - 76, Color{184, 111, 240, 190});
}
