#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <vector>

struct TrafficCar {
    float x;
    float z;
    float speed;
    Color color;
    bool nearMissed;
};

int main() {
    constexpr int SCREEN_W = 1280;
    constexpr int SCREEN_H = 720;
    InitWindow(SCREEN_W, SCREEN_H, "Sunset Road C++");
    SetTargetFPS(60);

    const float lanes[3] = {-4.0f, 0.0f, 4.0f};
    const Color palette[5] = {
        {47, 111, 219, 255}, {242, 194, 48, 255}, {232, 232, 238, 255},
        {45, 138, 78, 255},  {240, 122, 28, 255}
    };

    float playerX = 0.0f;
    float playerSpeed = 28.0f;
    float distance = 0.0f;
    int nearMissCombo = 0;
    float nearMissTimer = 0.0f;
    bool crashed = false;

    std::vector<TrafficCar> traffic;
    for (int i = 0; i < 12; ++i) {
        traffic.push_back({
            lanes[i % 3],
            -35.0f - static_cast<float>(i) * 24.0f,
            14.0f + static_cast<float>((i * 7) % 14),
            palette[i % 5],
            false
        });
    }

    Camera3D camera{};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float roadScroll = 0.0f;

    while (!WindowShouldClose()) {
        const float dt = std::min(GetFrameTime(), 0.05f);

        if (crashed) {
            if (IsKeyPressed(KEY_R)) {
                playerX = 0.0f;
                playerSpeed = 28.0f;
                distance = 0.0f;
                nearMissCombo = 0;
                nearMissTimer = 0.0f;
                crashed = false;
                for (size_t i = 0; i < traffic.size(); ++i) {
                    traffic[i].x = lanes[i % 3];
                    traffic[i].z = -35.0f - static_cast<float>(i) * 24.0f;
                    traffic[i].nearMissed = false;
                }
            }
        } else {
            const bool gas = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
            const bool brake = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
            const bool nitro = gas && IsKeyDown(KEY_SPACE);
            const float steer =
                ((IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) ? 1.0f : 0.0f) -
                ((IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) ? 1.0f : 0.0f);

            const float maxSpeed = nitro ? 92.0f : 72.0f;
            if (gas) playerSpeed += (nitro ? 34.0f : 20.0f) * dt;
            else if (brake) playerSpeed -= 38.0f * dt;
            else playerSpeed -= 8.0f * dt;
            playerSpeed = std::clamp(playerSpeed, 10.0f, maxSpeed);

            playerX = std::clamp(playerX + steer * 9.5f * dt, -4.6f, 4.6f);
            distance += playerSpeed * dt;
            roadScroll = std::fmod(roadScroll + playerSpeed * dt, 12.0f);

            if (nearMissTimer > 0.0f) {
                nearMissTimer -= dt;
                if (nearMissTimer <= 0.0f) nearMissCombo = 0;
            }

            for (auto& c : traffic) {
                c.z += (playerSpeed - c.speed) * dt;
                if (c.z > 25.0f) {
                    c.z = -240.0f - static_cast<float>(GetRandomValue(0, 60));
                    c.x = lanes[GetRandomValue(0, 2)];
                    c.speed = 14.0f + static_cast<float>(GetRandomValue(0, 14));
                    c.nearMissed = false;
                }
                const float dz = std::fabs(c.z);
                const float dx = std::fabs(c.x - playerX);
                if (dz < 3.8f && dx < 1.8f) {
                    crashed = true;
                } else if (!c.nearMissed && playerSpeed > 24.0f && dz < 4.2f && dx < 3.6f) {
                    c.nearMissed = true;
                    nearMissCombo++;
                    nearMissTimer = 3.0f;
                }
            }
        }

        camera.position = {playerX * 0.65f, 3.6f, 10.2f};
        camera.target = {playerX * 0.45f, 1.2f, -24.0f};
        camera.fovy = (IsKeyDown(KEY_SPACE) && !crashed) ? 72.0f : 60.0f;

        BeginDrawing();
        ClearBackground({24, 14, 48, 255});

        BeginMode3D(camera);
            // Ground & sunset road
            DrawPlane({0.0f, -0.05f, -150.0f}, {400.0f, 400.0f}, {42, 24, 56, 255});
            DrawPlane({0.0f, 0.0f, -150.0f}, {12.5f, 400.0f}, {32, 32, 38, 255});

            // Glowing sun on horizon
            DrawSphere({0.0f, 22.0f, -290.0f}, 26.0f, {255, 198, 110, 255});

            // Dashed lane markers
            for (int i = 0; i < 30; ++i) {
                const float z = roadScroll - static_cast<float>(i) * 12.0f;
                DrawCube({-2.0f, 0.02f, z}, 0.2f, 0.03f, 3.2f, {245, 238, 220, 255});
                DrawCube({2.0f, 0.02f, z}, 0.2f, 0.03f, 3.2f, {245, 238, 220, 255});
            }

            // Player car
            DrawCube({playerX, 0.65f, 0.0f}, 1.9f, 0.9f, 4.4f, {232, 69, 107, 255});
            DrawCube({playerX, 1.25f, 0.2f}, 1.55f, 0.6f, 2.1f, {24, 30, 46, 255});

            // Traffic cars
            for (const auto& c : traffic) {
                DrawCube({c.x, 0.65f, c.z}, 1.85f, 0.9f, 4.2f, c.color);
                DrawCube({c.x, 1.22f, c.z + 0.1f}, 1.5f, 0.55f, 2.0f, {20, 24, 36, 255});
            }
        EndMode3D();

        DrawText(TextFormat("%d km/h", static_cast<int>(playerSpeed * 3.2f)), 24, 24, 36, {255, 241, 222, 255});
        DrawText(TextFormat("%d m", static_cast<int>(distance * 0.2f)), 24, 68, 24, {255, 210, 122, 255});
        if (nearMissTimer > 0.0f && nearMissCombo > 0) {
            DrawText(TextFormat("NEAR MISS! x%d", nearMissCombo), SCREEN_W / 2 - 120, 80, 34, {255, 190, 90, 255});
        }
        if (crashed) {
            DrawText("CRASH! Press R to restart", SCREEN_W / 2 - 200, SCREEN_H / 2 - 20, 34, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
