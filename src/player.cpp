#include "player.h"
#include <algorithm>


Player::Player(float _spawn_x, float _spawn_y): gun(50.0f, 34.0f, 20.0f, 0.5f){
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
    speed = baseSpeed;
    size = 50.0f;
    center.x = position.x + image_neutral.width / 2.0f;
    center.y = position.y + image_neutral.height / 2.0f;

    score = 0;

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
    DrawText(TextFormat("Score: %i", GetScore()), 15, 110, 28, GOLD);

    gun.Draw();
    
}

void Player:: Update(Vector2 aimTarget, std::vector<Bullet>& bullets, bool allowShooting){
     float dt = GetFrameTime();

    if (IsKeyDown(KEY_W) && center.y > size) position.y -= speed * dt;
    if (IsKeyDown(KEY_S) && center.y < GetScreenHeight()-size) position.y += speed * dt;
    if (IsKeyDown(KEY_A) && center.x > size) position.x -= speed * dt;
    if (IsKeyDown(KEY_D) && center.x < GetScreenWidth()-size) position.x += speed * dt;
    if (IsKeyDown(KEY_LEFT_SHIFT)) speed = baseSpeed * 2.0f;
    else if (IsKeyDown(KEY_LEFT_CONTROL)) speed = baseSpeed * 0.75f;
    else speed = baseSpeed;

    center.x = position.x + image_neutral.width / 2.0f;
    center.y = position.y + image_neutral.height / 2.0f;

    gun.Update(center, aimTarget);

    if (allowShooting && IsMouseButtonDown(MOUSE_BUTTON_LEFT) && gun.CanFire())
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
    score = 0;
    baseSpeed = 100.0f;
    fireRateUpgrades = 0;
    bulletSizeUpgrades = 0;
    bulletVelocityUpgrades = 0;
    bulletDamageUpgrades = 0;
    movementSpeedUpgrades = 0;
    gun.ResetUpgrades();
}

int Player::GetHP() const
{
    return hp;
}
void Player::SetHP(int damage)
{
    hp -= damage;
    if (hp < 0) hp = 0;
}

int  Player::GetFrameCount() const
{
    return frame_count;
}

void Player::SetFrameCount(int new_count)
{
    frame_count = new_count;
}

int Player::GetScore() const
{
    return score;
}

void Player::SetScore(int _score){
    score = _score;
}

bool Player::UpgradeFireRate() {
    if (fireRateUpgrades >= MAX_FIRE_RATE_UPGRADES) return false;
    gun.SetFireRate(std::max(0.04f, gun.GetFireRate() - 0.02f));
    ++fireRateUpgrades;
    return true;
}

bool Player::UpgradeBulletSize() {
    if (bulletSizeUpgrades >= MAX_BULLET_SIZE_UPGRADES) return false;
    gun.UpgradeBulletSize(1.0f);
    ++bulletSizeUpgrades;
    return true;
}

bool Player::UpgradeBulletVelocity() {
    if (bulletVelocityUpgrades >= MAX_BULLET_VELOCITY_UPGRADES) return false;
    gun.UpgradeBulletVelocity(100.0f);
    ++bulletVelocityUpgrades;
    return true;
}

bool Player::UpgradeBulletDamage() {
    if (bulletDamageUpgrades >= MAX_BULLET_DAMAGE_UPGRADES) return false;
    gun.UpgradeBulletDamage(1);
    ++bulletDamageUpgrades;
    return true;
}

bool Player::UpgradeMovementSpeed() {
    if (movementSpeedUpgrades >= MAX_MOVEMENT_SPEED_UPGRADES) return false;
    baseSpeed += 20.0f;
    ++movementSpeedUpgrades;
    return true;
}

bool Player::RestoreHP() {
    if (hp >= 4) return false;
    ++hp;
    return true;
}
