#include "raylib.h"
#include "player.h"
#include "enemy.h"
#include <vector>

using namespace std;
class Game{
public:
    Game();
    ~Game();
    void SetRound();
    int GetRound() const;
    vector<Enemy*> GetEnemies() const;
    void SetEnemies();

private:
    Player &p;
    vector<Enemy*> enemies;
    int round;


};