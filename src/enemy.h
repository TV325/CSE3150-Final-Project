#include "raylib.h"
#include "player.h"
class Enemy{
    public:
        Enemy(Player &p);
        ~Enemy();

        //virtual void Update();
        //drawing the enemy on the screen
        virtual void Draw() const;
        //when restarting the game
        void Reset();

        //for collision detection
        Vector2 GetCenter() const;
        float GetSize() const;

        //for enemy player tracking
        void SetPosition(float x_coord, float y_coord);

        void SetCenter(float x_coord, float y_coord);

        virtual void Update();

        
    private:
        float speed;
        Vector2 position;
        Texture2D image;

        //collision detection variables
        Vector2 center;
        float size;
        
        //player tracking var
        Player &target;

};