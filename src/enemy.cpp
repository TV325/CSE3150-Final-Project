#include "enemy.h"
#include "raymath.h"

Texture2D Enemy::image{};

void Enemy::LoadAssets()
{
    image = LoadTexture("graphics/enemy_easy.png");
}

void Enemy::UnloadAssets()
{
    UnloadTexture(image);
}
Enemy::Enemy(Player &p, float x_coord, float y_coord) : target(&p){
    //placeholder image, this will change when we add more enemies
    Reset();
    speed = 125.0f;
    size = 50.0f;
    position.x = x_coord;
    position.y = y_coord;

    center.x = position.x + image.width / 2.0f;
    center.y = position.y + image.height / 2.0f;
}

Enemy::~Enemy(){
    }

void Enemy::Update() {
    float dt = GetFrameTime();
    Vector2 relative_to_plr = Vector2Subtract(target->GetPosition(), position);
    float dist = Vector2Length(relative_to_plr);
    if(dist > 1.0f)
    {
        Vector2 direction = Vector2Normalize(relative_to_plr);
        position = Vector2Add(position, Vector2Scale(direction, speed * dt));
    }
    center.x = position.x + image.width / 2.0f;
    center.y = position.y + image.height / 2.0f;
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
    hp = 3;
}

int Enemy::GetDamage() const
{
    return damage;
}

int Enemy::GetHP() const
{
    return hp;
}
void Enemy::SetHP(int damage)
{
    hp -= damage;
}

bool Enemy::IsAlive() const{
    return hp > 0;
}


