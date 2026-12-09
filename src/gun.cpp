#include "gun.h"
#include "raymath.h"

#include <algorithm>
#include <cmath>
#include <vector>

Bullet::Bullet(Vector2 _pos, Vector2 _dir, float _speed, float _size, int _damage):pos(_pos), vel(Vector2Scale(_dir, _speed)), size(_size), damage(_damage){

} 


Bullet::~Bullet(){

}

void Bullet::Update(){
    float dt = GetFrameTime();
    pos = Vector2Add(pos, Vector2Scale(vel, dt));
    life -= dt;
}

void Bullet::Draw() const{
    DrawCircleV(pos, size, ORANGE); 
}

Vector2 Bullet::GetPos() const{
    return pos;
}

float Bullet::GetSize() const{
    return size;
}

void Bullet::SetSize(float newSize) {
    size = newSize;
}

int Bullet::GetDamage() const{
    return damage;
}

void Bullet::SetLife(float _life){
    life = _life;
}

bool Bullet::IsAlive() const{ 
    return life > 0.0f;
}

Gun::Gun(float _orbitRadius, float _length, float _thickness, float _fireRate){
    orbitRadius = _orbitRadius;
    length = _length;
    thickness = _thickness;
    fireRate = _fireRate;
    defaultFireRate = _fireRate;
}

Gun::~Gun(){
}

void Gun::Update(Vector2 playerCenter, Vector2 target){
    float dt = GetFrameTime();

    // Aim from the player's center
    Vector2 toTarget = Vector2Subtract(target, playerCenter);
    if (Vector2LengthSqr(toTarget) > 0.0001f) {
        dir = Vector2Normalize(toTarget);
        angle = std::atan2(dir.y, dir.x) * RAD2DEG;
    }

    // Put the gun on a circle around the player
    pivot = Vector2Add(playerCenter, Vector2Scale(dir, orbitRadius));

    timer -= dt;;
}

bool Gun::CanFire() const{
    return timer <= 0.0f;;
}

void Gun::Draw() const{
    Rectangle barrel = { pivot.x, pivot.y, length, thickness };
    Vector2 origin = { 0.0f, thickness / 2.0f };
    DrawRectanglePro(barrel, origin, angle, DARKGRAY);

    //DrawCircleV(Muzzle(), 3.0f, RED); // debug dot, remove when done
}

void Gun::SetFireRate(float _fireRate){
    fireRate = _fireRate;
}

float Gun::GetFireRate() const{
    return fireRate;
}

void Gun::UpgradeBulletSize(float amount) {
    bulletSize += amount;
}

void Gun::UpgradeBulletVelocity(float amount) {
    bulletVelocity += amount;
}

void Gun::UpgradeBulletDamage(int amount) {
    bulletDamage += amount;
}

void Gun::ResetUpgrades() {
    fireRate = defaultFireRate;
    bulletSize = 3.0f;
    bulletVelocity = 700.0f;
    bulletDamage = 1;
    timer = 0.0f;
}

Bullet Gun::Fire(){
    timer = fireRate;
    return Bullet(Muzzle(), dir, bulletVelocity, bulletSize, bulletDamage);
}

Vector2 Gun::Muzzle() const{
    return Vector2Add(pivot, Vector2Scale(dir, length));
}

float Gun::GetAngle() const{
    return angle;
}
