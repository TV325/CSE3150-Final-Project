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
    max_round = 10;
    EasyEnemy::LoadAssets();
    MediumEnemy::LoadAssets();
    HardEnemy::LoadAssets();

}
Game::~Game()
{
    EasyEnemy::UnloadAssets();
    MediumEnemy::UnloadAssets();
    HardEnemy::UnloadAssets();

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
    if(countdown == 0)
    {
        for(auto &enemy: enemies)
        {
        enemy->Draw();
        }
    }
    
}

int Game::GetEnemyLen() const
{
    return enemies.size();
}

void Game::Update()
{
    if(countdown == 0)
    {
        for(auto &enemy: enemies)
        {
            enemy->Update();
        }
        
        if(GetEnemyLen() == 0)
        {
            round++;
            int medium_count = 0;
            int hard_count = 0;
            for(int i = 0; i <= round; i++)
            {
                //push a new enemy onto the stack
                Vector2 pos = GetOffscreenPosition(100);
                SetEnemies(make_unique<EasyEnemy>(p, pos.x, pos.y));
                if(medium_count == 2)
                {
                    SetEnemies(make_unique<MediumEnemy>(p, pos.x, pos.y));
                    medium_count = 0;
                }
                else if(hard_count == 3)
                {
                    SetEnemies(make_unique<HardEnemy>(p, pos.x, pos.y));
                    hard_count = 0;
                }
                medium_count++;
                hard_count++;

            }

        }
        else{
            enemies.erase(remove_if(enemies.begin(), enemies.end(),[](const unique_ptr<Enemy> &e) { return !e->IsAlive(); }), enemies.end());
        }
    }
}
int  Game::GetCountdown() const
{
    return countdown;
}
void Game::DecrementCountdown()
{
    countdown--;
}

void Game::HandleCoundown(bool paused)
{
    if (paused) return;
    if(GetEnemyLen() == 0 && round >= 1 && countdown == 0 && round < max_round)
    {
        countdown = 360; //countdown is 360 since the application is in 60 frames per second
        
    }else if(countdown > 0 && round < max_round)
        {
            DrawText(TextFormat("Next Round In: %i", GetCountdown()/60), 500, 70, 30, RAYWHITE);
            DecrementCountdown();
        }
}

void Game::Reset()
{
    round = 0;
    countdown = 0;
    ClearEnemies();
}
