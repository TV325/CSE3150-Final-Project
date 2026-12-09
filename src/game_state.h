#include "raylib.h"
#include "player.h"
#include "enemy.h"
#include <vector>
#include <memory>

using namespace std;
class Game{
public:
    Game(Player &player);
    ~Game();
    void SetRound(int new_round);
    int GetRound() const;
    int GetMaxRound() const;
    vector<unique_ptr<Enemy>>& GetEnemies();
    void SetEnemies(unique_ptr<Enemy> enemyType); 
    void ClearEnemies();
    void Draw();
    int GetEnemyLen() const;
    void Update();
    void Reset();
    int GetCountdown() const;
    void DecrementCountdown();
    void HandleCoundown(bool paused = false);

private:
    Player &p;
    vector<unique_ptr<Enemy>> enemies;
    int round;
    int max_round;
    int countdown = 0;


};
