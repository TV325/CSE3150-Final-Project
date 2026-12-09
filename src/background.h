#pragma once

#include "raylib.h"

// Procedural arena backdrop: owns no GPU resources and scales to the window.
class ArenaBackground {
public:
    void Draw(float timeSeconds) const;
};
