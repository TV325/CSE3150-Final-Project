#include "raylib.h"
#include "player.h"
class Enemy{
    public:
        //used in the main game loop to load a singular asset all the enemies will use to prevent stuttering during round transitions
        Enemy(Player &p, float x_coord, float y_coord);
        virtual ~Enemy();

        //virtual void Update();
        //drawing the enemy on the screen
        void Draw() const;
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
        bool IsHitFlashing() const;

        bool IsAlive() const;

        int GetScore() const;
        void SetScore(int _score);
        
        
    protected:
        virtual const Texture2D& GetImage() const = 0;
        float speed;
        Vector2 position;

        //collision detection variables
        Vector2 center;
        float size;
        
        //player tracking var
        Player *target;
        int damage;
        int hp;
        float hitFlashTime = 0.0f;
        int score;
};
class EasyEnemy: public Enemy{
    public:
        static void LoadAssets();
        static void UnloadAssets();
        EasyEnemy(Player &p, float x_coord, float y_coord);

    protected:
        virtual const Texture2D& GetImage() const override;


    private:
        static Texture2D image;
};


class MediumEnemy: public Enemy{
    public:
        static void LoadAssets();
        static void UnloadAssets();
        MediumEnemy(Player &p, float x_coord, float y_coord);

    protected:
        virtual const Texture2D& GetImage() const override;


    private:
        static Texture2D image;
};

class HardEnemy: public Enemy{
    public:
        static void LoadAssets();
        static void UnloadAssets();
        HardEnemy(Player &p, float x_coord, float y_coord);

    protected:
        virtual const Texture2D& GetImage() const override;


    private:
        static Texture2D image;
};
