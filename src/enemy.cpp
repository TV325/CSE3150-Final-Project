#include "enemy.h"
#include "raymath.h"
#include <algorithm>


Enemy::Enemy(Player &p, float x_coord, float y_coord) : target(&p){
    Reset();
    speed = 0.0f;
    size = 0.0f;
    damage = 0;
    hp = 0;
    position.x = x_coord;
    position.y = y_coord;
}

Enemy::~Enemy(){
    }

void Enemy::Update() {
    float dt = GetFrameTime();
    hitFlashTime = std::max(0.0f, hitFlashTime - dt);
    Vector2 relative_to_plr = Vector2Subtract(target->GetPosition(), position);
    float dist = Vector2Length(relative_to_plr);
    if(dist > 1.0f)
    {
        Vector2 direction = Vector2Normalize(relative_to_plr);
        position = Vector2Add(position, Vector2Scale(direction, speed * dt));
    }
    const Texture2D &img = GetImage();
    center.x = position.x + img.width / 2.0f;
    center.y = position.y + img.height / 2.0f;
}

void Enemy::Draw() const{
    DrawCircleV(center, size, BLACK);
    DrawTextureV(GetImage(), position, IsHitFlashing() ? Color{255, 132, 112, 255} : WHITE);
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
    hitFlashTime = 0.14f;
}

bool Enemy::IsHitFlashing() const
{
    return hitFlashTime > 0.0f;
}

bool Enemy::IsAlive() const{
    return hp > 0;
}

int Enemy::GetScore() const{
    return score;
}

void Enemy::SetScore(int _score){
    score = _score;
}


EasyEnemy::EasyEnemy(Player &p, float x_coord, float y_coord) : Enemy(p, x_coord, y_coord)
{
    Reset();
    speed = 125.0f;
    size = 50.0f;
    damage = 1;
    hp = 3;
    position.x = x_coord;
    position.y = y_coord;
    const Texture2D &img = GetImage();
    center.x = position.x + image.width / 2.0f;
    center.y = position.y + image.height / 2.0f;
    score = 5;
}

Texture2D EasyEnemy::image{};

const Texture2D &EasyEnemy::GetImage() const
{
    return image;
}

void EasyEnemy::LoadAssets()
{
    image = LoadTexture("graphics/enemy_easy.png");
}
void EasyEnemy::UnloadAssets()
{
    UnloadTexture(image);
}

MediumEnemy::MediumEnemy(Player &p, float x_coord, float y_coord) : Enemy(p, x_coord, y_coord)
{
    Reset();
    speed = 155.0f;
    size = 50.0f;
    damage = 2;
    hp = 5;
    position.x = x_coord;
    position.y = y_coord;
    const Texture2D &img = GetImage();
    center.x = position.x + img.width / 2.0f;
    center.y = position.y + img.height / 2.0f;
    score = 10;
}

Texture2D MediumEnemy::image{};

const Texture2D &MediumEnemy::GetImage() const
{
    return image;
}

void MediumEnemy::LoadAssets()
{
    image = LoadTexture("graphics/enemy_medium.png");
}
void MediumEnemy::UnloadAssets()
{
    UnloadTexture(image);
}


HardEnemy::HardEnemy(Player &p, float x_coord, float y_coord) : Enemy(p, x_coord, y_coord)
{
    Reset();
    speed = 175.0f;
    size = 50.0f;
    damage = 3;
    hp = 7;
    position.x = x_coord;
    position.y = y_coord;
    const Texture2D &img = GetImage();
    center.x = position.x + img.width / 2.0f;
    center.y = position.y + img.height / 2.0f;
    score = 20;
}

Texture2D HardEnemy::image{};

const Texture2D &HardEnemy::GetImage() const
{
    return image;
}

void HardEnemy::LoadAssets()
{
    image = LoadTexture("graphics/enemy_hard.png");
}
void HardEnemy::UnloadAssets()
{
    UnloadTexture(image);
}
