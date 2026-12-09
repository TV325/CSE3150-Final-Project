#include "combat_effects.h"

#include "raymath.h"
#include <algorithm>
#include <cmath>

void CombatEffects::Burst(Vector2 point, int count, Color color, float speed, float life){
    for (int i = 0; i < count; ++i){
        const float angle = (2.0f * PI * i / count) + GetRandomValue(-20, 20) * DEG2RAD;
        const float velocity = speed * (0.65f + GetRandomValue(0, 70) / 100.0f);
        particles.push_back({point,{std::cos(angle) * velocity, std::sin(angle) * velocity}, life, life, static_cast<float>(GetRandomValue(2, 4)), color});
    }
}

void CombatEffects::OnShot(Vector2 muzzle, Vector2 direction){
    const Vector2 forward = Vector2Normalize(direction);
    const Vector2 tip = Vector2Add(muzzle, Vector2Scale(forward, 9.0f));
    Burst(tip, 5, Color{255, 191, 82, 255}, 100.0f, 0.10f);
    particles.push_back({tip, Vector2Scale(forward, 30.0f), 0.07f, 0.07f, 7.0f, Color{255, 244, 194, 255}});
}

void CombatEffects::OnBulletHit(Vector2 point){
    Burst(point, 9, Color{100, 221, 255, 255}, 145.0f, 0.18f);
    Burst(point, 5, Color{255, 177, 77, 255}, 95.0f, 0.14f);
}

void CombatEffects::OnPlayerAttacked(Vector2 point){
    Burst(point, 13, Color{255, 79, 105, 255}, 185.0f, 0.26f);
    particles.push_back({point,{0.0f, 0.0f}, 0.22f, 0.22f, 22.0f, Color{255, 91, 114, 210}});
}

void CombatEffects::Update(float deltaTime){
    for (Particle& particle : particles){
        particle.position = Vector2Add(particle.position, Vector2Scale(particle.velocity, deltaTime));
        particle.velocity = Vector2Scale(particle.velocity, std::max(0.0f, 1.0f - 3.5f * deltaTime));
        particle.life -= deltaTime;
        // The zero-velocity ring expands as it fades.
        if (particle.velocity.x == 0.0f && particle.velocity.y == 0.0f && particle.radius < 38.0f)
            particle.radius += 95.0f * deltaTime;
    }
    particles.erase(std::remove_if(particles.begin(), particles.end(), [](const Particle& p){ return p.life <= 0.0f; }), particles.end());
}

void CombatEffects::Draw() const{
    for (const Particle& particle : particles){
        const float fade = std::clamp(particle.life / particle.maxLife, 0.0f, 1.0f);
        Color tint = particle.color;
        tint.a = static_cast<unsigned char>(tint.a * fade);
        if (particle.velocity.x == 0.0f && particle.velocity.y == 0.0f){
            DrawCircleLines(static_cast<int>(particle.position.x), static_cast<int>(particle.position.y), particle.radius, tint);
        } else{
            DrawCircleV(particle.position, particle.radius * fade, tint);
        }
    }
}

void CombatEffects::Clear(){
    particles.clear();
}
