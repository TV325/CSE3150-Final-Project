#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include "game_state.h"
#include "background.h"
#include "combat_effects.h"
#include "shop.h"
#include "start_screen.h"
#include <cmath>
#include <vector>

using namespace std;

enum GameState{
    PLAYING, GAME_OVER, PAUSE, WON, START, SHOP
};

int main(){
    GameState state = START;
    int window_l = 1280;
    int window_w = 720;

    InitWindow(window_l, window_w, "Geometry Bash");
    SetTargetFPS(60);
    Player player(float(window_l/2), float(window_w/2));
    Game _g(player);
    Shop shop(player);
    ArenaBackground background;
    CombatEffects effects;
    StartScreen startScreen;
    //temporary
    
    vector<Bullet> bullets;
    int lastShopRound = 0;
    
    //amount of frames passed since hit(gives the user iframes)
    while(!WindowShouldClose()){
        if (state == PLAYING && IsKeyPressed(KEY_P))
            state = PAUSE;
        else if (state == PAUSE && IsKeyPressed(KEY_P))
            state = PLAYING;

        if (state == START && startScreen.Update(GetMousePosition()))
            state = PLAYING;


        if (state == PLAYING){
            Vector2 mouse = GetMousePosition();

            const auto bulletsBeforeShot = bullets.size();
            player.Update(mouse, bullets);
            if (bullets.size() > bulletsBeforeShot) {
                const Vector2 muzzle = bullets.back().GetPos();
                effects.OnShot(muzzle, Vector2Subtract(mouse, player.GetCenter()));
            }
            effects.Update(GetFrameTime());
            for (Bullet& b : bullets) 
                b.Update();
            _g.Update();
                
            //player enemy collision
            for (auto& e : _g.GetEnemies()){
                if (CheckCollisionCircles(player.GetCenter(), player.GetSize(), e->GetCenter(), e->GetSize()) && player.GetFrameCount() >= 100){
                    player.SetHP(e->GetDamage());
                    player.SetFrameCount(0);
                    effects.OnPlayerAttacked(player.GetCenter());
                }
            }

            //bullet enemy collision
            for (Bullet& b : bullets) {
                for (auto& e : _g.GetEnemies()) {
                    if (CheckCollisionCircles(b.GetPos(), b.GetSize(), e->GetCenter(), e->GetSize())){
                        effects.OnBulletHit(b.GetPos());
                        const bool wasAlive = e->IsAlive();
                        e->SetHP(b.GetDamage());
                        if (wasAlive && !e->IsAlive())
                            player.SetScore(player.GetScore() + e->GetScore());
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

            if (_g.GetEnemyLen() == 0 && _g.GetRound() > 0 && _g.GetRound() % 5 == 0 && lastShopRound != _g.GetRound()) {
                lastShopRound = _g.GetRound();
                bullets.clear();
                effects.Clear();
                state = SHOP;
            }
        }

        else if (state == SHOP) {
            if (shop.Update(GetMousePosition(), bullets))
                state = (_g.GetRound() == _g.GetMaxRound()) ? WON : PLAYING;
        }
        else if (state == GAME_OVER){
            if (IsKeyPressed(KEY_R)){
                // reset the game
                player.Reset();
                _g.Reset();
                lastShopRound = 0;
                state = PLAYING;
            }
        }
        if (state == PLAYING && _g.GetRound() == _g.GetMaxRound() + 1)
            state = WON;
            if(IsKeyPressed(KEY_M) && (state == WON || state == PAUSE))
            {
                state = START;
                player.Reset();
                _g.Reset();
                bullets.clear();
                effects.Clear();
                lastShopRound = 0;
            }

        if (state == WON || state == GAME_OVER) {
            _g.ClearEnemies();
            bullets.clear();
            effects.Clear();
        }

        BeginDrawing();
        background.Draw(GetTime());
        if (state == START) {
            startScreen.Draw(GetTime());
        } else {
            _g.Draw();
            if (state == SHOP) shop.Draw();
            player.Draw();
            if(_g.GetRound() <= _g.GetMaxRound()) {
                DrawText(TextFormat("Round: %i", _g.GetRound()), 15, 65, 30, RAYWHITE);
            }
            for (const Bullet& b : bullets) b.Draw();
            effects.Draw();
            if (state == WON)
            {
                DrawText("YOU WIN!", 475, 300, 70, GOLD);
                DrawText("PRESS M TO GO BACK TO START", 460, 380, 20, RAYWHITE);
            }
                
        _g.HandleCoundown(state == SHOP || state == PAUSE || state == GAME_OVER);

        if (state == PAUSE) {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{3, 8, 20, 165});
            int pausedFontSize = 52;
            DrawText("PAUSED", (GetScreenWidth() - MeasureText("PAUSED", pausedFontSize)) / 2, 28, pausedFontSize, RAYWHITE);
            DrawText("PRESS M TO GO BACK TO START", 460, 380, 20, RAYWHITE);
            }
            
        }

        if (state == GAME_OVER){
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{3, 8, 20, 165});
            int gameOverFontSize = 70;
            DrawText("GAME OVER", (GetScreenWidth() - MeasureText("GAME OVER", gameOverFontSize)) / 2, 28, gameOverFontSize, RAYWHITE);
            DrawText("PRESS R TO RESTART", (GetScreenWidth() - MeasureText("PRESS R TO RESTART", gameOverFontSize)) / 2, 90, gameOverFontSize, RAYWHITE);
        }
        EndDrawing();
    }
    startScreen.Unload();
    CloseWindow();
    return 0;
}
