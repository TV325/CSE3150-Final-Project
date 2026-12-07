#include "raylib.h"
#include "player.h"
#include "enemy.h"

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
    Enemy enemy(player);
    
    //amount of frames passed since hit(gives the user iframes)
    int frame_count = 0; 
    while(!WindowShouldClose()){
        if (state == PLAYING){
            player.Update();
            enemy.Update();

            if (CheckCollisionCircles(player.GetCenter(), player.GetSize(), enemy.GetCenter(), enemy.GetSize()) && player.GetFrameCount() >= 100){
                player.SetHP(enemy.GetDamage());
                player.SetFrameCount(0);
            }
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
                enemy.Reset();
                frame_count = 0;
                state = PLAYING;
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        player.Draw();
        enemy.Draw();
        
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}