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

    private:
        Texture2D image;
        Vector2 position;
        float speed;

        //collision detection variables
        Vector2 center;
        float size;
};