#include "game_state.h"

Game::Game(Player &player) :p(player)
{

}
Game::~Game()
{

}
void Game::SetRound(int new_round)
{
    round = new_round;
}

int Game::GetRound() const
{
    return round;
}

vector<Enemy*> Game::GetEnemies() const
{
    return enemies;
}

void Game::SetEnemies(Enemy *enemyType)
{
    enemies.push_back(enemyType);
}

void Game::ClearEnemies()
{
    enemies.clear();
}

void Game::Draw_Enemies()
{
    for(auto enemy: enemies)
    {
        enemy->Draw();
    }
}

int Game::GetEnemyLen() const
{
    return enemies.size();
}