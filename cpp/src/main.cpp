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

static void DrawDetailedCar(float x, float z, Color body, bool isPlayer, bool nitroOn = false, float wheelRot = 0.0f) {
    // Ground contact shadow
    DrawCube({x, 0.015f, z}, 2.25f, 0.02f, 4.75f, {0, 0, 0, 145});

    // Lower chassis, side skirts & aero splitter
    DrawCube({x, 0.56f, z}, 1.92f, 0.54f, 4.42f, body);
    DrawCube({x, 0.28f, z}, 2.02f, 0.14f, 4.54f, {22, 22, 28, 255});
    DrawCube({x, 0.22f, z - 2.28f}, 2.04f, 0.06f, 0.28f, {16, 16, 20, 255}); // front splitter
    DrawCube({x, 0.26f, z + 2.24f}, 1.88f, 0.16f, 0.18f, {16, 16, 20, 255}); // rear diffuser

    // Sculpted hood + vent (player)
    DrawCube({x, 0.84f, z - 1.32f}, 1.72f, 0.08f, 1.55f, body);
    if (isPlayer) {
        DrawCube({x, 0.89f, z - 1.15f}, 0.62f, 0.06f, 0.72f, {22, 24, 30, 255});
    }

    // Cabin / tinted windshield & roof
    DrawCube({x, 1.07f, z + 0.16f}, 1.56f, 0.48f, 2.22f, {14, 20, 34, 255});
    DrawCube({x, 1.33f, z + 0.18f}, 1.44f, 0.08f, 1.76f, body);

    // Side mirrors
    DrawCube({x - 0.98f, 0.92f, z - 0.48f}, 0.22f, 0.1f, 0.14f, body);
    DrawCube({x + 0.98f, 0.92f, z - 0.48f}, 0.22f, 0.1f, 0.14f, body);

    // Front grille & chrome slats
    DrawCube({x, 0.48f, z - 2.22f}, 1.08f, 0.24f, 0.06f, {14, 14, 18, 255});
    for (int i = 0; i < 3; ++i) {
        DrawCube({x, 0.41f + static_cast<float>(i) * 0.07f, z - 2.24f}, 1.02f, 0.018f, 0.04f, {205, 212, 224, 255});
    }

    // GT Rear Wing (player)
    if (isPlayer) {
        DrawCube({x - 0.62f, 1.04f, z + 1.98f}, 0.06f, 0.34f, 0.14f, {20, 22, 28, 255});
        DrawCube({x + 0.62f, 1.04f, z + 1.98f}, 0.06f, 0.34f, 0.14f, {20, 22, 28, 255});
        DrawCube({x, 1.22f, z + 2.02f}, 1.98f, 0.06f, 0.34f, {20, 22, 28, 255});
    }

    // Dual exhaust pipes + Nitro flames
    const float ex[2] = {-0.52f, 0.52f};
    for (float sx : ex) {
        DrawCylinderEx({x + sx, 0.27f, z + 2.18f}, {x + sx, 0.27f, z + 2.38f}, 0.075f, 0.075f, 10, {180, 186, 198, 255});
        if (nitroOn) {
            DrawSphere({x + sx, 0.27f, z + 2.52f}, 0.11f, {255, 145, 45, 230});
            DrawSphere({x + sx, 0.27f, z + 2.74f}, 0.07f, {110, 200, 255, 210});
        }
    }

    // 4 detailed wheels (wide rubber tire, brake disc, caliper, 5-spoke metallic rim)
    const float wx[2] = {-0.96f, 0.96f};
    const float wz[2] = {-1.34f, 1.34f};
    for (float sx : wx) {
        for (float sz : wz) {
            const float wxp = x + sx;
            const float wzp = z + sz;
            const float sideSign = (sx < 0.0f) ? -1.0f : 1.0f;
            DrawCylinderEx({wxp - 0.14f, 0.34f, wzp}, {wxp + 0.14f, 0.34f, wzp}, 0.35f, 0.35f, 20, {18, 18, 22, 255});
            DrawCylinderEx({wxp - 0.15f, 0.34f, wzp}, {wxp + 0.15f, 0.34f, wzp}, 0.23f, 0.23f, 16, {195, 202, 216, 255});
            DrawCylinderEx({wxp - 0.156f, 0.34f, wzp}, {wxp + 0.156f, 0.34f, wzp}, 0.17f, 0.17f, 14, {38, 40, 48, 255});
            // Red brake caliper
            DrawCube({wxp + sideSign * 0.08f, 0.43f, wzp + 0.08f}, 0.06f, 0.13f, 0.11f, {220, 32, 42, 255});
            // Center lug nut cap
            DrawCylinderEx({wxp + sideSign * 0.15f, 0.34f, wzp}, {wxp + sideSign * 0.175f, 0.34f, wzp}, 0.055f, 0.055f, 10, {230, 234, 240, 255});
            (void)wheelRot;
        }
    }

    // Dual headlights + LED strip (front = -z)
    DrawCube({x - 0.62f, 0.60f, z - 2.22f}, 0.46f, 0.14f, 0.05f, {255, 248, 210, 255});
    DrawCube({x + 0.62f, 0.60f, z - 2.22f}, 0.46f, 0.14f, 0.05f, {255, 248, 210, 255});
    DrawCube({x - 0.62f, 0.68f, z - 2.22f}, 0.46f, 0.03f, 0.05f, {210, 235, 255, 255});
    DrawCube({x + 0.62f, 0.68f, z - 2.22f}, 0.46f, 0.03f, 0.05f, {210, 235, 255, 255});

    // Taillights + center light bar + license plate (rear = +z)
    const Color tail = isPlayer ? Color{255, 42, 52, 255} : Color{220, 34, 44, 255};
    DrawCube({x - 0.62f, 0.62f, z + 2.22f}, 0.50f, 0.14f, 0.06f, tail);
    DrawCube({x + 0.62f, 0.62f, z + 2.22f}, 0.50f, 0.14f, 0.06f, tail);
    DrawCube({x, 0.62f, z + 2.22f}, 0.72f, 0.05f, 0.05f, tail);
    DrawCube({x, 0.44f, z + 2.22f}, 0.52f, 0.14f, 0.04f, {236, 236, 240, 255});
}

int main() {
    constexpr int SCREEN_W = 1280;
    constexpr int SCREEN_H = 720;
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "Sunset Road C++");
    SetTargetFPS(60);

    const float lanes[3] = {-4.0f, 0.0f, 4.0f};
    const Color palette[5] = {
        {47, 111, 219, 255}, {242, 194, 48, 255}, {226, 230, 238, 255},
        {45, 138, 78, 255},  {240, 122, 28, 255}
    };

    float playerX = 0.0f;
    float playerSpeed = 28.0f;
    float distance = 0.0f;
    float steerSmooth = 0.0f;
    int nearMissCombo = 0;
    float nearMissTimer = 0.0f;
    bool crashed = false;

    std::vector<TrafficCar> traffic;
    for (int i = 0; i < 14; ++i) {
        traffic.push_back({
            lanes[i % 3],
            -28.0f - static_cast<float>(i) * 20.0f,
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
        const bool gas = !crashed && (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP));
        const bool nitro = gas && IsKeyDown(KEY_SPACE);

        if (crashed) {
            if (IsKeyPressed(KEY_R)) {
                playerX = 0.0f;
                playerSpeed = 28.0f;
                distance = 0.0f;
                steerSmooth = 0.0f;
                nearMissCombo = 0;
                nearMissTimer = 0.0f;
                crashed = false;
                for (size_t i = 0; i < traffic.size(); ++i) {
                    traffic[i].x = lanes[i % 3];
                    traffic[i].z = -28.0f - static_cast<float>(i) * 20.0f;
                    traffic[i].nearMissed = false;
                }
            }
        } else {
            const bool brake = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
            const float steer =
                ((IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) ? 1.0f : 0.0f) -
                ((IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) ? 1.0f : 0.0f);
            steerSmooth += (steer - steerSmooth) * std::min(1.0f, 8.0f * dt);

            const float maxSpeed = nitro ? 94.0f : 72.0f;
            if (gas) playerSpeed += (nitro ? 36.0f : 20.0f) * dt;
            else if (brake) playerSpeed -= 38.0f * dt;
            else playerSpeed -= 8.0f * dt;
            playerSpeed = std::clamp(playerSpeed, 10.0f, maxSpeed);

            playerX = std::clamp(playerX + steerSmooth * 10.0f * dt, -4.6f, 4.6f);
            distance += playerSpeed * dt;
            roadScroll = std::fmod(roadScroll + playerSpeed * dt, 12.0f);

            if (nearMissTimer > 0.0f) {
                nearMissTimer -= dt;
                if (nearMissTimer <= 0.0f) nearMissCombo = 0;
            }

            for (auto& c : traffic) {
                c.z += (playerSpeed - c.speed) * dt;
                if (c.z > 28.0f) {
                    c.z = -230.0f - static_cast<float>(GetRandomValue(0, 60));
                    c.x = lanes[GetRandomValue(0, 2)];
                    c.speed = 14.0f + static_cast<float>(GetRandomValue(0, 14));
                    c.nearMissed = false;
                }
                const float dz = std::fabs(c.z);
                const float dx = std::fabs(c.x - playerX);
                if (dz < 4.1f && dx < 1.85f) {
                    crashed = true;
                } else if (!c.nearMissed && playerSpeed > 24.0f && dz < 4.4f && dx < 3.7f) {
                    c.nearMissed = true;
                    nearMissCombo++;
                    nearMissTimer = 3.0f;
                }
            }
        }

        const float shake = nitro ? static_cast<float>(GetRandomValue(-10, 10)) * 0.004f : 0.0f;
        camera.position = {playerX * 0.65f + shake, 3.45f + shake * 0.5f, 9.8f};
        camera.target = {playerX * 0.45f, 1.15f, -26.0f};
        camera.up = {-steerSmooth * 0.045f, 1.0f, 0.0f};
        const float targetFov = nitro ? 74.0f : (60.0f + (playerSpeed - 28.0f) * 0.14f);
        camera.fovy += (targetFov - camera.fovy) * std::min(1.0f, 6.0f * dt);

        BeginDrawing();
        // Rich sunset gradient backdrop
        DrawRectangleGradientV(0, 0, SCREEN_W, SCREEN_H * 6 / 10, {14, 16, 56, 255}, {255, 130, 68, 255});
        DrawRectangleGradientV(0, SCREEN_H * 6 / 10, SCREEN_W, SCREEN_H * 4 / 10, {48, 24, 58, 255}, {18, 12, 32, 255});

        BeginMode3D(camera);
            // Ground, shoulders, and textured-feel dark asphalt road
            DrawPlane({0.0f, -0.05f, -150.0f}, {420.0f, 420.0f}, {36, 22, 48, 255});
            DrawPlane({-7.4f, -0.01f, -150.0f}, {3.2f, 420.0f}, {56, 52, 54, 255});
            DrawPlane({7.4f, -0.01f, -150.0f}, {3.2f, 420.0f}, {56, 52, 54, 255});
            DrawPlane({0.0f, 0.0f, -150.0f}, {12.0f, 420.0f}, {28, 29, 36, 255});

            // Glowing horizon sun + soft halo
            DrawSphere({0.0f, 18.0f, -295.0f}, 34.0f, {255, 145, 72, 95});
            DrawSphere({0.0f, 18.0f, -290.0f}, 24.0f, {255, 212, 122, 255});

            // Solid outer lane lines
            DrawCube({-5.7f, 0.015f, -150.0f}, 0.2f, 0.02f, 420.0f, {235, 228, 212, 255});
            DrawCube({5.7f, 0.015f, -150.0f}, 0.2f, 0.02f, 420.0f, {235, 228, 212, 255});

            // Guardrails
            DrawCube({-6.5f, 0.65f, -150.0f}, 0.14f, 0.28f, 420.0f, {170, 176, 190, 255});
            DrawCube({6.5f, 0.65f, -150.0f}, 0.14f, 0.28f, 420.0f, {170, 176, 190, 255});

            // Scrolling lane dashes & glowing streetlamps
            for (int i = 0; i < 30; ++i) {
                const float z = roadScroll - static_cast<float>(i) * 12.0f;
                DrawCube({-2.0f, 0.02f, z}, 0.2f, 0.025f, 3.2f, {245, 238, 220, 255});
                DrawCube({2.0f, 0.02f, z}, 0.2f, 0.025f, 3.2f, {245, 238, 220, 255});
                if (i % 2 == 0) {
                    const float lx = (i % 4 == 0) ? -7.2f : 7.2f;
                    DrawCylinderEx({lx, 0.0f, z}, {lx, 5.2f, z}, 0.09f, 0.07f, 8, {70, 74, 86, 255});
                    DrawSphere({lx * 0.9f, 5.2f, z}, 0.22f, {255, 218, 150, 255});
                }
            }

            // Player car (detailed)
            DrawDetailedCar(playerX, 0.0f, {232, 69, 107, 255}, true, nitro, roadScroll);

            // Traffic cars (detailed)
            for (const auto& c : traffic) {
                DrawDetailedCar(c.x, c.z, c.color, false);
            }
        EndMode3D();

        DrawText(TextFormat("%d km/h", static_cast<int>(playerSpeed * 3.2f)), 24, 24, 38, {255, 241, 222, 255});
        DrawText(TextFormat("%d m", static_cast<int>(distance * 0.2f)), 24, 70, 24, {255, 210, 122, 255});
        if (nitro) {
            DrawText("NITRO", SCREEN_W - 140, 28, 30, {255, 160, 70, 255});
        }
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
