#include "raylib.h"
#include "player.h"
#include "enemy.h"
#include <vector>

using namespace std;
class Game{
public:
    Game(Player &player);
    ~Game();
    void SetRound(int new_round);
    int GetRound() const;
    vector<Enemy*> GetEnemies() const;
    void SetEnemies(Enemy *enemyType);
    void ClearEnemies();
    void Draw_Enemies();
    int GetEnemyLen() const;

private:
    Player &p;
    vector<Enemy*> enemies;
    int round;


};