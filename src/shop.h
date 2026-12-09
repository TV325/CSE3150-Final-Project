#pragma once

#include "player.h"
#include <array>

class Shop {
public:
    explicit Shop(Player& player);
    ~Shop();

    // Returns true once the player steps onto the exit stand.
    bool Update(Vector2 aimTarget, std::vector<Bullet>& bullets);
    void Draw() const;

    // Prices are grouped here so the shop economy is easy to tune.
    static constexpr int FIRE_RATE_COST = 40;
    static constexpr int BULLET_SIZE_COST = 30;
    static constexpr int BULLET_VELOCITY_COST = 30;
    static constexpr int BULLET_DAMAGE_COST = 45;
    static constexpr int MOVEMENT_SPEED_COST = 35;
    static constexpr int HP_COST = 50;

private:
    struct Stand {
        Rectangle bounds;
        const char* label;
        const char* detail;
        int cost;
    };

    Player& player;
    Texture2D shopkeeper{};
    std::array<Stand, 7> stands;

    bool Purchase(size_t standIndex);
};
