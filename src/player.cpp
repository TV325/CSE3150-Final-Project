#include "player.h"


Player::Player(){
    image = LoadTexture("graphics/player.png");
    Reset();
    speed = 100.0f;
    size = 50.0f;
    center.x = position.x + image.width / 2.0f;
    center.y = position.y + image.height / 2.0f;

}

Player::~Player(){
    UnloadTexture(image);
}

void Player::Draw() const{
    DrawCircleV(center, size, BLACK);
    DrawTextureV(image, position, WHITE);
}

void Player:: Update(){
     float dt = GetFrameTime();

    if (IsKeyDown(KEY_W)) position.y -= speed * dt;
    if (IsKeyDown(KEY_S)) position.y += speed * dt;
    if (IsKeyDown(KEY_A)) position.x -= speed * dt;
    if (IsKeyDown(KEY_D)) position.x += speed * dt;
    if (IsKeyDown(KEY_LEFT_SHIFT)) speed = 200;
    else if (IsKeyDown(KEY_LEFT_CONTROL)) speed = 75;
    else speed = 100;

    center.x = position.x + image.width / 2.0f;
    center.y = position.y + image.height / 2.0f;
}

Vector2 Player::GetCenter() const{
    return center;
}

float Player::GetSize() const{
    return size;
}

Vector2  Player::GetPosition() const
{
    return position;
}

void Player::Reset(){
    position.x = position.y = 100;
    hp = 5;
}

int Player::GetHP() const
{
    return hp;
}
void Player::SetHP(int damage)
{
    hp -= damage;
}

int  Player::GetFrameCount() const
{
    return frame_count;
}

void Player::SetFrameCount(int new_count)
{
    frame_count = new_count;
}