#pragma once

#include "raylib.h"

// Presents the title screen and owns its logo texture.
class StartScreen {
public:
    StartScreen();
    ~StartScreen();

    StartScreen(const StartScreen&) = delete;
    StartScreen& operator=(const StartScreen&) = delete;

    // Returns true when the player activates the Start button.
    bool Update(Vector2 mousePosition) const;
    void Draw(float timeSeconds) const;
    void Unload();

private:
    Rectangle GetStartButton() const;

    Texture2D logo{};
};
