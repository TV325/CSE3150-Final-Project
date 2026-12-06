#include "raylib.h"

class Enemy{
    public:
        Enemy();
        ~Enemy();

        //virtual void Update();
        //drawing the enemy on the screen
        virtual void Draw() const;
        //when restarting the game
        void Reset();

        //for collision detection
        Vector2 GetCenter() const;
        float GetSize() const;

        virtual void Update();
    private:
        float speed;
        Vector2 position;
        Texture2D image;

        //collision detection variables
        Vector2 center;
        float size;


};