#include "raylib.h"
#include "player.h"
class Enemy{
    public:
        Enemy(Player &p);
        Enemy(Player &p, float x_coord, float y_coord);
        ~Enemy();

        //virtual void Update();
        //drawing the enemy on the screen
        virtual void Draw() const;
        //when restarting the game
        void Reset();

        //for collision detection
        Vector2 GetCenter() const;
        float GetSize() const;

        
        void SetPosition(float x_coord, float y_coord);

        void SetCenter(float x_coord, float y_coord);

        //enemy movement with player tracking
        virtual void Update();

        //returns the amount of damage an enemy does
        int GetDamage() const;

        int GetHP() const;
        void SetHP(int damage);

        bool IsAlive() const;
        
    private:
        float speed;
        Vector2 position;
        Texture2D image;

        //collision detection variables
        Vector2 center;
        float size;
        
        //player tracking var
        Player *target;
        int damage = 1;
        int hp = 3;


};