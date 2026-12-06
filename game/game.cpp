#include "raylib.h"
#include "player.h"
#include "enemy.h"

enum GameState{ 
    PLAYING, GAME_OVER 
};

int main(){
    GameState state = PLAYING;

    InitWindow(1280, 720, "aura game");
    SetTargetFPS(60);

    Player player;
    
    //temporary
    Enemy enemy(player);

    while(!WindowShouldClose()){
        if (state == PLAYING){
            player.Update();
            enemy.Update();

            if (CheckCollisionCircles(player.GetCenter(), player.GetSize(), enemy.GetCenter(), enemy.GetSize())){
                state = GAME_OVER;
            }
        } 
        else if (state == GAME_OVER){
            if (IsKeyPressed(KEY_R)){
                // reset the game
                player.Reset();
                enemy.Reset();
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