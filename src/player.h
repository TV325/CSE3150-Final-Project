#pragma once
#include "raylib.h"
#include <vector>
#include "gun.h"
using namespace std;

class Player{
    public:
        static constexpr int MAX_FIRE_RATE_UPGRADES = 3;
        static constexpr int MAX_BULLET_SIZE_UPGRADES = 3;
        static constexpr int MAX_BULLET_VELOCITY_UPGRADES = 3;
        static constexpr int MAX_BULLET_DAMAGE_UPGRADES = 3;
        static constexpr int MAX_MOVEMENT_SPEED_UPGRADES = 3;

        Player(float spawn_x, float spawn_y);
        ~Player();

        //movement for the player
        void Update(Vector2 aimTarget, std::vector<Bullet>& bullets, bool allowShooting = true);
        //drawing the player and health on the screen
        void Draw() const;
        //when restarting the game
        void Reset();

        //for collision detection
        Vector2 GetCenter() const;
        float GetSize() const;

        //for enemy tracking;
        Vector2 GetPosition() const;

        int GetHP() const;
        void SetHP(int damage);

        int GetFrameCount() const;
        void SetFrameCount(int new_count);

        int GetScore() const;
        void SetScore(int _score);

        bool UpgradeFireRate();
        bool UpgradeBulletSize();
        bool UpgradeBulletVelocity();
        bool UpgradeBulletDamage();
        bool UpgradeMovementSpeed();
        bool RestoreHP();


    private:
        Texture2D image_neutral;
        Texture2D image_iframe;
        vector<Texture2D> healthbars;
        Vector2 position;
        float speed;
        float baseSpeed = 100.0f;
        int fireRateUpgrades = 0;
        int bulletSizeUpgrades = 0;
        int bulletVelocityUpgrades = 0;
        int bulletDamageUpgrades = 0;
        int movementSpeedUpgrades = 0;
        int hp = 4;
        int frame_count = 100;
        float spawn_x;
        float spawn_y;
        //collision detection variables
        Vector2 center;
        float size;
        int score;

        Gun gun;

};
