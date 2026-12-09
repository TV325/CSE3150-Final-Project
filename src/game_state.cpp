#include "game_state.h"
#include <algorithm>
using namespace std;


Vector2 GetOffscreenPosition(int margin)
{
    int w = GetScreenWidth();
    int h = GetScreenHeight();

    switch (GetRandomValue(0, 3))
    {
        case 0:  // top
            return { (float)GetRandomValue(0, w), (float)-margin };
        case 1:  // bottom
            return { (float)GetRandomValue(0, w), (float)(h + margin) };
        case 2:  // left
            return { (float)-margin, (float)GetRandomValue(0, h) };
        default: // right
            return { (float)(w + margin), (float)GetRandomValue(0, h) };
    }
}

Game::Game(Player &player) :p(player)
{
    round = 0;
    max_round = 5;
    Enemy::LoadAssets();
}
Game::~Game()
{
    Enemy::UnloadAssets();
}
void Game::SetRound(int new_round)
{
    round = new_round;
}

int Game::GetRound() const
{
    return round;
}

int Game::GetMaxRound() const
{
    return max_round;
}

vector<unique_ptr<Enemy>>& Game::GetEnemies()
{
    return enemies;
}

void Game::SetEnemies(unique_ptr<Enemy> enemyType)
{
    enemies.push_back(move(enemyType));
}

void Game::ClearEnemies()
{
    enemies.clear();
}

void Game::Draw()
{
    for(auto &enemy: enemies)
    {
        enemy->Draw();
    }
    DrawText(TextFormat("Round: %i", round), 15, 65, 30, BLACK);
    
}

int Game::GetEnemyLen() const
{
    return enemies.size();
}

void Game::Update()
{
    for(auto &enemy: enemies)
    {
        enemy->Update();
    }

    if(GetEnemyLen() == 0)
    {
        round++;
        for(int i = 0; i <= round; i++)
        {
            //push a new enemy onto the stack
            Vector2 pos = GetOffscreenPosition(100);
            SetEnemies(make_unique<Enemy>(p, pos.x, pos.y));
        }
    }
    else{
        enemies.erase(remove_if(enemies.begin(), enemies.end(),[](const unique_ptr<Enemy> &e) { return !e->IsAlive(); }), enemies.end());
    }
}

void Game::Reset()
{
    round = 0;
    
    ClearEnemies();
}