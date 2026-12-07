#include "raylib.h"
#include "player.h"
#include "enemy.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

enum GameState{ 
    PLAYING, GAME_OVER 
};

int main(){
    GameState state = PLAYING;
    int window_l = 1280;
    int window_w = 720;

    InitWindow(window_l, window_w, "aura game");
    SetTargetFPS(60);

    Player player(float(window_l/2), float(window_w/2));
    //temporary
    vector<Enemy> enemies;
    Enemy _e(player);
    enemies.push_back(_e);
    vector<Bullet> bullets;
    
    //amount of frames passed since hit(gives the user iframes)
    int frame_count = 0; 
    while(!WindowShouldClose()){
        if (state == PLAYING){
            Vector2 mouse = GetMousePosition();

            player.Update(mouse, bullets);
            for (Bullet& b : bullets) 
                b.Update();
            for (Enemy& e: enemies)
                e.Update();
                
            //player enemy collision
            for (Enemy& e : enemies){
                if (CheckCollisionCircles(player.GetCenter(), player.GetSize(), e.GetCenter(), e.GetSize()) && player.GetFrameCount() >= 100){
                    player.SetHP(e.GetDamage());
                    player.SetFrameCount(0);
                }
            }

            //bullet enemy collision
            for (Bullet& b : bullets) {
                for (Enemy& e : enemies) {
                    if (CheckCollisionCircles(b.GetPos(), b.GetSize(), e.GetCenter(), e.GetSize())){
                        e.SetHP(b.GetDamage());
                        b.SetLife(0);
                        break;
                    }
                }
            }

            bullets.erase(remove_if(bullets.begin(), bullets.end(), [](const Bullet& b) { return !b.IsAlive(); }), bullets.end());
            enemies.erase(remove_if(enemies.begin(), enemies.end(),[](const Enemy& e) { return !e.IsAlive(); }), enemies.end());
            
            if(player.GetHP() <= 0)
            {
                state = GAME_OVER;
            }
            player.SetFrameCount(player.GetFrameCount() + 1);
        }
        else if (state == GAME_OVER){
            DrawText("GAME OVER", 430, 50, 70, BLACK);
            if (IsKeyPressed(KEY_R)){
                // reset the game
                player.Reset();
                for (Enemy& e : enemies)
                    e.Reset();
                frame_count = 0;
                state = PLAYING;
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);       
        player.Draw();
        for (const Enemy& e : enemies) e.Draw();
        for (const Bullet& b : bullets) b.Draw();       
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}