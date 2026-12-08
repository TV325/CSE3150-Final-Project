#pragma once
#include "raylib.h"
#include <vector>
#include "gun.h"
using namespace std;

class Player{
    public:

        Player(float spawn_x, float spawn_y);
        ~Player();

        //movement for the player
        void Update(Vector2 aimTarget, std::vector<Bullet>& bullets);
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

    private:
        Texture2D image_neutral;
        Texture2D image_iframe;
        vector<Texture2D> healthbars;
        Vector2 position;
        float speed;
        int hp = 4;
        int frame_count = 100;
        float spawn_x;
        float spawn_y;
        //collision detection variables
        Vector2 center;
        float size;

        Gun gun;
};