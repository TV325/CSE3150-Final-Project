#include "shop.h"

#include <algorithm>

namespace {
constexpr float STAND_WIDTH = 160.0f;
constexpr float STAND_HEIGHT = 116.0f;
constexpr float STAND_GAP = 18.0f;
constexpr float STAND_START_X = 27.0f;
constexpr float STAND_Y = 475.0f;
}

Shop::Shop(Player& player)
    : player(player),
      stands{{
          {{STAND_START_X + 0 * (STAND_WIDTH + STAND_GAP), STAND_Y, STAND_WIDTH, STAND_HEIGHT}, "Fire rate", "Shoot faster", FIRE_RATE_COST},
          {{STAND_START_X + 1 * (STAND_WIDTH + STAND_GAP), STAND_Y, STAND_WIDTH, STAND_HEIGHT}, "Bullet size", "Larger shots", BULLET_SIZE_COST},
          {{STAND_START_X + 2 * (STAND_WIDTH + STAND_GAP), STAND_Y, STAND_WIDTH, STAND_HEIGHT}, "Bullet speed", "Faster shots", BULLET_VELOCITY_COST},
          {{STAND_START_X + 3 * (STAND_WIDTH + STAND_GAP), STAND_Y, STAND_WIDTH, STAND_HEIGHT}, "Bullet damage", "Hit harder", BULLET_DAMAGE_COST},
          {{STAND_START_X + 4 * (STAND_WIDTH + STAND_GAP), STAND_Y, STAND_WIDTH, STAND_HEIGHT}, "Move speed", "Move faster", MOVEMENT_SPEED_COST},
          {{STAND_START_X + 5 * (STAND_WIDTH + STAND_GAP), STAND_Y, STAND_WIDTH, STAND_HEIGHT}, "Restore HP", "+1 health", HP_COST},
          {{STAND_START_X + 6 * (STAND_WIDTH + STAND_GAP), STAND_Y, STAND_WIDTH, STAND_HEIGHT}, "Leave shop", "Resume round", 0}
      }} {
    shopkeeper = LoadTexture("graphics/shopkeep.png");
}

Shop::~Shop() {
    if (shopkeeper.id != 0) UnloadTexture(shopkeeper);
}

bool Shop::Update(Vector2 aimTarget, std::vector<Bullet>& bullets) {
    player.Update(aimTarget, bullets, false);
    const Vector2 playerCenter = player.GetCenter();
    bool shouldExit = false;

    for (size_t i = 0; i < stands.size(); ++i) {
        Stand& stand = stands[i];
        const bool occupied = CheckCollisionPointRec(playerCenter, stand.bounds);
        if (occupied && IsKeyPressed(KEY_E)) {
            if (i == stands.size() - 1) shouldExit = true;
            else Purchase(i);
        }
    }
    return shouldExit;
}

bool Shop::Purchase(size_t standIndex) {
    if (player.GetScore() < stands[standIndex].cost) return false;

    bool purchased = false;
    switch (standIndex) {
        case 0: purchased = player.UpgradeFireRate(); break;
        case 1: purchased = player.UpgradeBulletSize(); break;
        case 2: purchased = player.UpgradeBulletVelocity(); break;
        case 3: purchased = player.UpgradeBulletDamage(); break;
        case 4: purchased = player.UpgradeMovementSpeed(); break;
        case 5: purchased = player.RestoreHP(); break;
        default: break;
    }
    if (purchased) player.SetScore(player.GetScore() - stands[standIndex].cost);
    return purchased;
}

void Shop::Draw() const {
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{16, 20, 34, 235});
    DrawText("ROUND SHOP", 510, 28, 42, RAYWHITE);
    DrawText(TextFormat("Score: %i", player.GetScore()), 30, 35, 28, GOLD);
    DrawText("Stand on a wares sign and press E to buy or leave", 360, 85, 24, LIGHTGRAY);

    if (shopkeeper.id != 0) {
        const float scale = std::min(1.0f, 180.0f / std::max(shopkeeper.width, shopkeeper.height));
        const Vector2 size{shopkeeper.width * scale, shopkeeper.height * scale};
        DrawTextureEx(shopkeeper, Vector2{GetScreenWidth() / 2.0f - size.x / 2.0f, 130.0f}, 0.0f, scale, WHITE);
    }

    for (const Stand& stand : stands) {
        const bool occupied = CheckCollisionPointRec(player.GetCenter(), stand.bounds);
        DrawRectangleRec(stand.bounds, occupied ? Color{67, 103, 91, 255} : Color{43, 52, 69, 255});
        DrawRectangleLinesEx(stand.bounds, 3.0f, occupied ? LIME : SKYBLUE);
        DrawText(stand.label, static_cast<int>(stand.bounds.x + 8), static_cast<int>(stand.bounds.y + 13), 17, RAYWHITE);
        DrawText(stand.detail, static_cast<int>(stand.bounds.x + 8), static_cast<int>(stand.bounds.y + 43), 15, LIGHTGRAY);
        if (stand.cost > 0)
            DrawText(TextFormat("Cost: %i", stand.cost), static_cast<int>(stand.bounds.x + 10), static_cast<int>(stand.bounds.y + 75), 17, GOLD);
    }
}
