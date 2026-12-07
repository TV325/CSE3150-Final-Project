#include "player.h"


Player::Player(float _spawn_x, float _spawn_y): gun(50.0f, 34.0f, 8.0f, 0.12f){
    image_neutral = LoadTexture("graphics/player.png");
    image_iframe = LoadTexture("graphics/iframe.png");
    Texture2D bar1 = LoadTexture("graphics/health_bar_1.png");
    Texture2D bar2 = LoadTexture("graphics/health_bar_2.png");
    Texture2D bar3 = LoadTexture("graphics/health_bar_3.png");
    Texture2D bar4 = LoadTexture("graphics/health_bar_4.png");
    Texture2D bar5 = LoadTexture("graphics/health_bar_5.png");
    healthbars.push_back(bar1);
    healthbars.push_back(bar2);
    healthbars.push_back(bar3);
    healthbars.push_back(bar4);
    healthbars.push_back(bar5);
    spawn_x = position.x = _spawn_x;
    spawn_y = position.y = _spawn_y;
    Reset();
    speed = 100.0f;
    size = 50.0f;
    center.x = position.x + image_neutral.width / 2.0f;
    center.y = position.y + image_neutral.height / 2.0f;

}

Player::~Player(){
    UnloadTexture(image_neutral);
    UnloadTexture(image_iframe);
    for(auto texture: healthbars)
    {
        UnloadTexture(texture);
    }
    healthbars.clear();
}

void Player::Draw() const{
    DrawCircleV(center, size, BLACK);
    if(frame_count >= 100){
        DrawTextureV(image_neutral, position, WHITE);
    }
    else{
        DrawTextureV(image_iframe, position, WHITE);
    }
    Vector2 position = {0.0f, 0.0f};
    float rotation = 0.0f;
    float scale = 5.0f;
    DrawTextureEx(healthbars[hp], position, rotation, scale, WHITE);

    gun.Draw();
    
}

void Player:: Update(Vector2 aimTarget, std::vector<Bullet>& bullets){
     float dt = GetFrameTime();

    if (IsKeyDown(KEY_W) && center.y > size) position.y -= speed * dt;
    if (IsKeyDown(KEY_S) && center.y < GetScreenHeight()-size) position.y += speed * dt;
    if (IsKeyDown(KEY_A) && center.x > size) position.x -= speed * dt;
    if (IsKeyDown(KEY_D) && center.x < GetScreenWidth()-size) position.x += speed * dt;
    if (IsKeyDown(KEY_LEFT_SHIFT)) speed = 200;
    else if (IsKeyDown(KEY_LEFT_CONTROL)) speed = 75;
    else speed = 100;

    center.x = position.x + image_neutral.width / 2.0f;
    center.y = position.y + image_neutral.height / 2.0f;

    gun.Update(center, aimTarget);

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && gun.CanFire())
        bullets.push_back(gun.Fire());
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
    position.x = spawn_x;
    position.y = spawn_y;
    hp = 4;
    frame_count = 100;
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