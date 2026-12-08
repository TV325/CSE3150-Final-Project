#include "raylib.h"
#pragma once

class Bullet{
    public:
        Bullet(Vector2 _pos, Vector2 _dir, float _speed);
        ~Bullet();

        void Update();
        void Draw() const;

        Vector2 GetPos() const;
        float GetSize() const;
        int GetDamage() const;
        void SetLife(float _life);
        
        bool IsAlive() const;


    private:
        Vector2 pos;
        Vector2 vel;
        float life = 2.0f; // seconds
        float size = 3.0f;
        int damage = 1.0;
};


class Gun{
    public:
        Gun(float _orbitRadius, float _length, float _thickness, float _fireRate);
        ~Gun();
        
        void Update(Vector2 playerPos, Vector2 target);
        bool CanFire() const;
        void Draw() const;

        void SetFireRate(float _fireRate);
        float GetFireRate() const;

        Bullet Fire();

        Vector2 Muzzle() const;
        float GetAngle() const;

    private:
        float orbitRadius;    
        Vector2 pivot{0, 0 };     
        Vector2 dir{1, 0 };      
        float angle = 0.0f;       
        float length;
        float thickness;
        float fireRate;            
        float timer = 0.0f;

};