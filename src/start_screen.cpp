#include "start_screen.h"

#include <algorithm>
#include <cmath>

namespace {
constexpr Color cyan{62, 224, 244, 255};
constexpr Color panel{8, 15, 34, 205};
}

StartScreen::StartScreen() : logo(LoadTexture("graphics/start.png")) {}

StartScreen::~StartScreen() {
    Unload();
}

void StartScreen::Unload() {
    if (logo.id != 0) {
        UnloadTexture(logo);
        logo = {};
    }
}

Rectangle StartScreen::GetStartButton() const {
    const float width = 260.0f;
    const float height = 66.0f;
    return {GetScreenWidth() * 0.70f - width * 0.5f,
            GetScreenHeight() * 0.72f - height * 0.5f, width, height};
}

bool StartScreen::Update(Vector2 mousePosition) const {
    const bool hovering = CheckCollisionPointRec(mousePosition, GetStartButton());
    return (hovering && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);
}

void StartScreen::Draw(float timeSeconds) const {
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());

    Rectangle contentPanel{width * 0.49f, height * 0.14f, width * 0.45f, height * 0.72f};
    DrawRectangleRounded(contentPanel, 0.08f, 12, panel);
    DrawRectangleRoundedLinesEx(contentPanel, 0.08f, 12, 2.0f, Color{74, 183, 220, 150});

    // Preserve the supplied art's square aspect ratio and fit it inside the left half.
    if (logo.id != 0) {
        const float maxSize = std::min(width * 0.39f, height * 0.72f);
        const float imageScale = std::min(maxSize / logo.width, maxSize / logo.height);
        const float imageWidth = logo.width * imageScale;
        const float imageHeight = logo.height * imageScale;
        Rectangle source{0.0f, 0.0f, static_cast<float>(logo.width), static_cast<float>(logo.height)};
        Rectangle destination{width * 0.25f - imageWidth * 0.5f, height * 0.50f - imageHeight * 0.5f, imageWidth, imageHeight};
        DrawTexturePro(logo, source, destination, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }

    const char* title = "GEOMETRY BASH";
    const int titleSize = static_cast<int>(std::clamp(width * 0.043f, 38.0f, 58.0f));
    const int titleX = static_cast<int>(width * 0.535f);
    const int titleY = static_cast<int>(height * 0.27f);
    DrawText(title, titleX + 3, titleY + 4, titleSize, Color{1, 8, 22, 200});
    DrawText(title, titleX, titleY, titleSize, cyan);
    DrawText("A geometrical arena survival game", titleX + 2, titleY + titleSize + 18, 22,
             Color{184, 207, 226, 255});

    const Rectangle button = GetStartButton();
    const bool hovering = CheckCollisionPointRec(GetMousePosition(), button);
    const float pulse = 0.5f + 0.5f * sinf(timeSeconds * 3.0f);
    const Color buttonFill = hovering ? Color{44, 201, 229, 255}: Color{28, 120, 165, static_cast<unsigned char>(220 + 35 * pulse)};
    DrawRectangleRounded(button, 0.30f, 12, Color{41, 224, 246, 35});
    Rectangle inner = {button.x + 2, button.y + 2, button.width - 4, button.height - 4};
    DrawRectangleRounded(inner, 0.30f, 12, buttonFill);
    DrawRectangleRoundedLinesEx(button, 0.30f, 12, 2.0f, cyan);

    const char* buttonText = "START GAME";
    const int buttonFontSize = 27;
    DrawText(buttonText, static_cast<int>(button.x + (button.width - MeasureText(buttonText, buttonFontSize)) * 0.5f), static_cast<int>(button.y + (button.height - buttonFontSize) * 0.5f), buttonFontSize, WHITE);

    const char* controls = "WASD  MOVE     MOUSE  AIM     CLICK  FIRE     PAUSE  P";
    const int controlsFontSize = 16;
    DrawText(controls, static_cast<int>(width * 0.535f), static_cast<int>(height * 0.82f), controlsFontSize, Color{154, 178, 204, 255});
    DrawText("PRESS ENTER OR SPACE", static_cast<int>(width * 0.535f), static_cast<int>(height * 0.88f), 15, Color{93, 151, 183, 255});
}
