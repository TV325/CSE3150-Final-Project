#pragma once
#include "raylib.h"



class Player{
    public:

        Player();
        ~Player();

        //movement for the player
        void Update();
        //drawing the player on the screen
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
        Texture2D image;
        Vector2 position;
        float speed;
        int hp = 5;
        int frame_count = 0;
        //collision detection variables
        Vector2 center;
        float size;
};