#include "enemy.h"

Enemy::Enemy(){
    //placeholder image, this will change when we add more enemies
    image = LoadTexture("graphics/enemy_easy.png");
    Reset();
    speed = 125.0f;
    size = 50.0f;

    center.x = position.x + image.width / 2.0f;
    center.y = position.y + image.height / 2.0f;
}

Enemy::~Enemy(){
    UnloadTexture(image);
}

void Enemy::Update() {

}

void Enemy::Draw() const{
    DrawCircleV(center, size, BLACK);
    DrawTextureV(image, position, WHITE);
}

Vector2 Enemy::GetCenter() const{
    return center;
}

float Enemy::GetSize() const{
    return size;
}

void Enemy::Reset(){
    position.x = position.y = 500;
}

