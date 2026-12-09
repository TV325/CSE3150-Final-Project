#include "raylib.h"
#include <algorithm>
#include "game_state.h"
#include <cmath>
#include <vector>

using namespace std;

enum GameState{ 
    PLAYING, GAME_OVER, PAUSE, WON, START 
};

int main(){
    GameState state = PLAYING;
    int window_l = 1280;
    int window_w = 720;

    InitWindow(window_l, window_w, "Geometry Bash");
    SetTargetFPS(60);
    Player player(float(window_l/2), float(window_w/2));
    Game _g(player);
    //temporary
    
    vector<Bullet> bullets;
    
    //amount of frames passed since hit(gives the user iframes)
    while(!WindowShouldClose()){
        if (state == PLAYING){
            Vector2 mouse = GetMousePosition();

            player.Update(mouse, bullets);
            for (Bullet& b : bullets) 
                b.Update();
            _g.Update();
                
            //player enemy collision
            for (auto& e : _g.GetEnemies()){
                if (CheckCollisionCircles(player.GetCenter(), player.GetSize(), e->GetCenter(), e->GetSize()) && player.GetFrameCount() >= 100){
                    player.SetHP(e->GetDamage());
                    player.SetFrameCount(0);
                }
            }

            //bullet enemy collision
            for (Bullet& b : bullets) {
                for (auto& e : _g.GetEnemies()) {
                    if (CheckCollisionCircles(b.GetPos(), b.GetSize(), e->GetCenter(), e->GetSize())){
                        e->SetHP(b.GetDamage());
                        b.SetLife(0);
                        break;
                    }
                }
            }

            bullets.erase(remove_if(bullets.begin(), bullets.end(), [](const Bullet& b) { return !b.IsAlive(); }), bullets.end());
            
            if(player.GetHP() <= 0)
            {
                state = GAME_OVER;
            }
            player.SetFrameCount(player.GetFrameCount() + 1);
        }

            if(_g.GetRound() == _g.GetMaxRound())
            {
                state = WON;
            }


        else if (state == GAME_OVER){
            DrawText("GAME OVER", 430, 50, 70, BLACK);
            if (IsKeyPressed(KEY_R)){
                // reset the game
                player.Reset();
                _g.Reset();
                state = PLAYING;
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);   
        _g.Draw();    
        player.Draw();
        DrawText(TextFormat("Round: %i", _g.GetRound()), 15, 65, 30, BLACK);
        
        if(_g.GetEnemyLen() == 0 && _g.GetRound() > 0)
        {
            DrawText(TextFormat("New Round In: %i", _g.GetCountdown()), 500, 70, 30, BLACK);
            _g.DecrementCountdown();
        }
        for (const Bullet& b : bullets) b.Draw();       
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}