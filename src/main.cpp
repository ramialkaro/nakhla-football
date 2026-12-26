// Nakhla Football, video 1: a pitch, a side-on camera, one player and a ball.
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include "sim.h"
#include <string>
#include <utility>

// The game is drawn small and then enlarged: that gives the chunky late-90s pixels.
static int kW = 480, kH = 270; // --tall swaps them for vertical video
constexpr float kPx = 16; // pitch texture pixels per metre
constexpr float kMargin = 8;

const Color kNight{24, 22, 58, 255}, kSand{240, 205, 140, 255}, kOrange{238, 112, 40, 255},
    kNavy{30, 38, 92, 255}, kSkin{176, 116, 78, 255}, kTeal{28, 150, 140, 255}, kCream{250, 240, 216, 255};

// The stadium is a stack of layers. Press L in the game to build it up one by one.
enum Layer { GRASS = 1, LINES, GOALS, STANDS, LIGHTS, PLAYER, BALL };
const char* kLayerNames[] = {"", "1 GRASS", "2 LINES", "3 GOALS AND FLAGS", "4 STANDS AND CROWD", "5 PALMS AND LIGHTS", "6 PLAYER", "7 BALL"};

constexpr float kLayerTime = 1.25f; // seconds per layer in the film

struct Art { RenderTexture2D grass, pitch, boards; Texture2D crowd; Model bare, ground; };

static Model texturedPlane(float w, float d, Texture2D t) {
    Model m = LoadModelFromMesh(GenMeshPlane(w, d, 1, 1));
    m.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = t;
    return m;
}

static Art makeArt() {
    Art a{};
    const float L = sim::kHalfLength, W = sim::kHalfWidth;
    const int tw = int((L + kMargin) * 2 * kPx), th = int((W + kMargin) * 2 * kPx);
    auto X = [&](float x) { return (x + L + kMargin) * kPx; };
    auto Z = [&](float z) { return (z + W + kMargin) * kPx; };
    auto paint = [&](bool lines) {
    RenderTexture2D tex = LoadRenderTexture(tw, th);
    BeginTextureMode(tex);
    ClearBackground({46, 104, 66, 255});
    // Diamond mowing pattern.
    for (int i = -20; i <= 20; i++)
        for (int j = -14; j <= 14; j++) {
            if ((i + j) % 2) continue;
            Vector2 c{X(i * 5.25f), Z(j * 5.25f)};
            if (std::fabs(i * 5.25f) < L + 3 && std::fabs(j * 5.25f) < W + 3)
                DrawPoly(c, 4, 5.25f * kPx, 0, i % 2 ? Color{58, 126, 76, 255} : Color{44, 104, 66, 255});
        }
    if (lines) {
    const float t = 0.2f * kPx;
    const Color line = kCream;
    auto box = [&](float x0, float z0, float x1, float z1) {
        DrawRectangleLinesEx({X(x0), Z(z0), (x1 - x0) * kPx, (z1 - z0) * kPx}, t, line);
    };
    box(-L, -W, L, W);
    DrawRectangleRec({X(0) - t / 2, Z(-W), t, 2 * W * kPx}, line);
    DrawRing({X(0), Z(0)}, 9.15f * kPx - t, 9.15f * kPx, 0, 360, 96, line);
    DrawCircleV({X(0), Z(0)}, 0.35f * kPx, line);
    for (float s : {-1.0f, 1.0f}) {
        float g = s * L;
        box(std::min(g, g - s * 16.5f), -20.16f, std::max(g, g - s * 16.5f), 20.16f);
        box(std::min(g, g - s * 5.5f), -9.16f, std::max(g, g - s * 5.5f), 9.16f);
        DrawCircleV({X(g - s * 11), Z(0)}, 0.3f * kPx, line);
        float mid = s > 0 ? 180.0f : 0.0f;
        DrawRing({X(g - s * 11), Z(0)}, 9.15f * kPx - t, 9.15f * kPx, mid - 53, mid + 53, 48, line);
    }
    }
    EndTextureMode();
    GenTextureMipmaps(&tex.texture);
    SetTextureFilter(tex.texture, TEXTURE_FILTER_TRILINEAR);
    return tex;
    };
    a.grass = paint(false);
    a.pitch = paint(true);
    a.bare = texturedPlane((L + kMargin) * 2, (W + kMargin) * 2, a.grass.texture);
    a.ground = texturedPlane((L + kMargin) * 2, (W + kMargin) * 2, a.pitch.texture);

    // Boards round the pitch: our own words, no real brands.
    a.boards = LoadRenderTexture(512, 32);
    BeginTextureMode(a.boards);
    const char* words[] = {"NAKHLA", "C++", "OPEN CODE", "TAMUR TEA"};
    const Color back[] = {kTeal, kOrange, kNavy, {150, 44, 70, 255}};
    for (int i = 0; i < 4; i++) {
        DrawRectangle(i * 128, 0, 128, 32, back[i]);
        DrawText(words[i], i * 128 + 64 - MeasureText(words[i], 20) / 2, 7, 20, kCream);
    }
    EndTextureMode();
    GenTextureMipmaps(&a.boards.texture); // keeps the words readable from far away
    SetTextureFilter(a.boards.texture, TEXTURE_FILTER_TRILINEAR);
    SetTextureWrap(a.boards.texture, TEXTURE_WRAP_REPEAT);

    // Crowd: one coloured dot pair (head and shirt) per seat.
    Image img = GenImageColor(256, 64, {38, 34, 70, 255});
    const Color shirts[] = {kOrange, kTeal, kCream, {196, 72, 84, 255}, {92, 96, 170, 255}, kSand};
    SetRandomSeed(7);
    for (int y = 0; y < 64; y += 4)
        for (int x = (y / 4) % 2; x < 256; x += 3) {
            if (GetRandomValue(0, 9) == 0) continue;
            ImageDrawPixel(&img, x, y, kSkin);
            ImageDrawRectangle(&img, x, y + 1, 2, 2, shirts[GetRandomValue(0, 5)]);
        }
    a.crowd = LoadTextureFromImage(img);
    SetTextureWrap(a.crowd, TEXTURE_WRAP_REPEAT);
    UnloadImage(img);
    return a;
}

// A textured four-corner surface: top-left, bottom-left, bottom-right, top-right.
static void quad(Texture2D t, Vector3 a, Vector3 b, Vector3 c, Vector3 d, float u, float v0, float v1) {
    rlDisableBackfaceCulling();
    rlSetTexture(t.id);
    rlBegin(RL_QUADS);
    rlColor4ub(255, 255, 255, 255);
    rlTexCoord2f(0, v0); rlVertex3f(a.x, a.y, a.z);
    rlTexCoord2f(0, v1); rlVertex3f(b.x, b.y, b.z);
    rlTexCoord2f(u, v1); rlVertex3f(c.x, c.y, c.z);
    rlTexCoord2f(u, v0); rlVertex3f(d.x, d.y, d.z);
    rlEnd();
    rlSetTexture(0);
    rlDrawRenderBatchActive();
    rlEnableBackfaceCulling();
}

static void drawPalm(float x, float z, float h) {
    DrawCylinderEx({x, 0, z}, {x + 0.8f, h, z}, 0.6f, 0.35f, 6, {104, 74, 62, 255});
    for (int i = 0; i < 8; i++) {
        float a = i * PI / 4 + x;
        Vector3 top{x + 0.8f, h, z};
        Vector3 mid{top.x + std::cos(a) * 2.6f, h + 1.1f, z + std::sin(a) * 2.6f};
        Vector3 tip{top.x + std::cos(a) * 4.8f, h - 1.3f, z + std::sin(a) * 4.8f};
        DrawCylinderEx(top, mid, 0.25f, 0.45f, 4, {40, 112, 84, 255});
        DrawCylinderEx(mid, tip, 0.45f, 0.05f, 4, {30, 92, 76, 255});
    }
}

static void drawGoal(float s) {
    const float x = s * sim::kHalfLength, w = 3.66f, h = 2.44f, back = x + s * 2;
    for (float z : {-w, w}) DrawCylinderEx({x, 0, z}, {x, h, z}, 0.09f, 0.09f, 6, kCream);
    DrawCylinderEx({x, h, -w}, {x, h, w}, 0.09f, 0.09f, 6, kCream);
    const Color net{230, 230, 240, 130};
    for (int i = 0; i <= 12; i++) {
        float z = -w + i * (2 * w / 12);
        DrawLine3D({x, h, z}, {back, 0, z}, net);
    }
    for (int i = 0; i <= 5; i++) {
        float k = i / 5.0f;
        Vector3 p{x + s * 2 * k, h * (1 - k), 0};
        DrawLine3D({p.x, p.y, -w}, {p.x, p.y, w}, net);
        for (float z : {-w, w}) DrawLine3D({p.x, p.y, z}, {p.x, 0, z}, net);
    }
}

static void drawStadium(const Art& a, int layers) {
    const float L = sim::kHalfLength + kMargin, W = sim::kHalfWidth + kMargin;
    DrawModel(layers >= LINES ? a.ground : a.bare, {0, 0, 0}, 1, WHITE);
    if (layers >= STANDS) {
    const float bz = -W + 2, bx = L - 2;
    quad(a.boards.texture, {-bx, 1.8f, bz}, {-bx, 0, bz}, {bx, 0, bz}, {bx, 1.8f, bz}, 3, 1, 0);
    quad(a.boards.texture, {-bx, 1.8f, W}, {-bx, 0, W}, {-bx, 0, bz}, {-bx, 1.8f, bz}, 2, 1, 0);
    quad(a.boards.texture, {bx, 1.8f, bz}, {bx, 0, bz}, {bx, 0, W}, {bx, 1.8f, W}, 2, 1, 0);
    // Stands: far side in two tiers, and one tier behind each goal.
    quad(a.crowd, {-L, 9, -W - 13}, {-L, 1.5f, -W}, {L, 1.5f, -W}, {L, 9, -W - 13}, 5, 0, 1);
    DrawCube({0, 10, -W - 13.5f}, 2 * L, 2, 1, kTeal);
    quad(a.crowd, {-L, 19, -W - 25}, {-L, 11, -W - 14}, {L, 11, -W - 14}, {L, 19, -W - 25}, 5, 0, 1);
    for (float s : {-1.0f, 1.0f})
        quad(a.crowd, {s * (L + 13), 9, W}, {s * L, 1.5f, W}, {s * L, 1.5f, -W}, {s * (L + 13), 9, -W}, 3, 0, 1);
    }
    if (layers >= LIGHTS) for (int i = -4; i <= 4; i++) drawPalm(i * 15.0f, -W - 30, 24 + float((i * i) % 3) * 1.5f);
    for (float s : {-1.0f, 1.0f}) {
        if (layers >= LIGHTS) {
            DrawCylinderEx({s * (L + 4), 0, -W - 16}, {s * (L + 4), 32, -W - 16}, 0.7f, 0.5f, 6, {92, 92, 124, 255});
            DrawCube({s * (L + 4), 33, -W - 15.5f}, 8, 4, 1, {255, 246, 206, 255});
        }
        if (layers < GOALS) continue;
        drawGoal(s);
        for (float z : {-1.0f, 1.0f}) {
            Vector3 f{s * sim::kHalfLength, 0, z * sim::kHalfWidth};
            DrawCylinderEx(f, {f.x, 1.5f, f.z}, 0.05f, 0.05f, 5, kCream);
            DrawCube({f.x - s * 0.3f, 1.3f, f.z}, 0.6f, 0.4f, 0.05f, kOrange);
        }
    }
}

// One arm or leg: swings from its top joint, with a bend half way down.
static void drawLimb(Vector3 joint, float swing, float bend, float len, float thick, Color upper, Color lower, bool boot) {
    rlPushMatrix();
    rlTranslatef(joint.x, joint.y, joint.z);
    rlRotatef(swing, 1, 0, 0);
    DrawCube({0, -len / 4, 0}, thick, len / 2, thick, upper);
    rlTranslatef(0, -len / 2, 0);
    rlRotatef(bend, 1, 0, 0);
    DrawCube({0, -len / 4, 0}, thick * 0.85f, len / 2, thick * 0.85f, lower);
    if (boot) DrawCube({0, -len / 2, 0.08f}, thick, 0.12f, 0.34f, {28, 24, 32, 255});
    rlPopMatrix();
}

static void drawPlayer(const sim::Player& p) {
    const float speed = sim::length(p.vel), run = Clamp(speed / sim::kSprintSpeed, 0, 1);
    const float s = std::sin(p.stride), amp = 58 * run;
    DrawCylinder({p.pos.x, 0.03f, p.pos.z}, 0.55f, 0.55f, 0.01f, 14, {10, 20, 24, 120});
    DrawCircle3D({p.pos.x, 0.07f, p.pos.z}, 0.85f, {1, 0, 0}, 90, kSand);
    DrawCircle3D({p.pos.x, 0.07f, p.pos.z}, 0.78f, {1, 0, 0}, 90, kSand);

    rlPushMatrix();
    rlTranslatef(p.pos.x, std::fabs(std::cos(p.stride)) * 0.09f * run, p.pos.z);
    rlRotatef(p.angle * RAD2DEG, 0, 1, 0);
    rlScalef(1.18f, 1.18f, 1.18f); // slightly oversized so he reads at low resolution
    drawLimb({-0.15f, 0.92f, 0}, s * amp, 12 + 62 * run * std::max(0.0f, std::cos(p.stride)), 0.88f, 0.2f, kNavy, kCream, true);
    drawLimb({0.15f, 0.92f, 0}, -s * amp, 12 + 62 * run * std::max(0.0f, -std::cos(p.stride)), 0.88f, 0.2f, kNavy, kCream, true);
    rlTranslatef(0, 0.9f, 0);
    rlRotatef(14 * run, 1, 0, 0); // lean into the sprint
    DrawCube({0, 0.04f, 0}, 0.46f, 0.2f, 0.28f, kNavy);
    DrawCube({0, 0.38f, 0}, 0.52f, 0.52f, 0.28f, kOrange);
    DrawCube({0, 0.40f, 0}, 0.53f, 0.11f, 0.29f, kNavy);
    drawLimb({-0.33f, 0.6f, 0}, -s * amp * 0.9f, -20 - 60 * run, 0.62f, 0.14f, kOrange, kSkin, false);
    drawLimb({0.33f, 0.6f, 0}, s * amp * 0.9f, -20 - 60 * run, 0.62f, 0.14f, kOrange, kSkin, false);
    DrawCube({0, 0.84f, 0.02f}, 0.27f, 0.3f, 0.27f, kSkin);
    DrawCube({0, 0.99f, -0.02f}, 0.31f, 0.12f, 0.33f, {34, 24, 28, 255});
    DrawCube({0, 0.88f, -0.13f}, 0.3f, 0.2f, 0.08f, {34, 24, 28, 255});
    rlPopMatrix();
}

static void drawBall(const sim::Ball& b) {
    const float r = 0.2f;
    DrawCylinder({b.pos.x, 0.04f, b.pos.z}, 0.22f, 0.22f, 0.01f, 10, {10, 20, 24, 120});
    rlPushMatrix();
    rlTranslatef(b.pos.x, r + 0.02f, b.pos.z);
    if (sim::length(b.vel) > 0.01f) rlRotatef(b.roll * RAD2DEG, b.vel.z, 0, -b.vel.x);
    DrawSphereEx({0, 0, 0}, r, 7, 9, WHITE);
    for (float s : {-1.0f, 1.0f}) {
        DrawCube({s * r * 0.8f, 0, 0}, 0.1f, 0.13f, 0.13f, kNavy);
        DrawCube({0, s * r * 0.8f, 0}, 0.13f, 0.1f, 0.13f, kNavy);
        DrawCube({0, 0, s * r * 0.8f}, 0.13f, 0.13f, 0.1f, kNavy);
    }
    rlPopMatrix();
}

static int findPad() {
    for (int i = 0; i < 4; i++) if (IsGamepadAvailable(i)) return i;
    return -1;
}

static sim::Input readInput(int pad) {
    sim::Input in;
    in.move.x = float(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) - float(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A));
    in.move.z = float(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) - float(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W));
    in.sprint = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_SPACE);
    if (pad >= 0) {
        sim::Vec stick{GetGamepadAxisMovement(pad, GAMEPAD_AXIS_LEFT_X), GetGamepadAxisMovement(pad, GAMEPAD_AXIS_LEFT_Y)};
        if (sim::length(stick) > 0.2f) in.move = stick;
        auto down = [&](int b) { return IsGamepadButtonDown(pad, b); };
        sim::Vec dpad{float(down(GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) - float(down(GAMEPAD_BUTTON_LEFT_FACE_LEFT)),
                      float(down(GAMEPAD_BUTTON_LEFT_FACE_DOWN)) - float(down(GAMEPAD_BUTTON_LEFT_FACE_UP))};
        if (sim::length(dpad) > 0) in.move = dpad;
        in.sprint |= down(GAMEPAD_BUTTON_RIGHT_TRIGGER_1) || down(GAMEPAD_BUTTON_RIGHT_TRIGGER_2);
    }
    return in;
}

// A fixed run used for screenshots, so every picture can be made again exactly.
static sim::Input demoInput(float t) {
    if (t < 0.6f) return {};
    if (t < 2.6f) return {{1, 0}, false};
    if (t < 4.2f) return {{0.7f, -0.7f}, true};
    if (t < 5.4f) return {{0.2f, 1}, true};
    if (t < 9.0f) return {{1, 0.15f}, true};
    return {};
}

int main(int argc, char** argv) {
    // --demo <folder>    plays a fixed run, saves five pictures and quits
    // --record <folder>  the same run, but saves every frame for a video
    // --layers           with --record: films the stadium being built up instead of the run
    // --tall             vertical 9:16 picture for Shorts, TikTok and Reels
    bool record = false, demo = false, film = false, tall = false;
    const char* out = "";
    for (int i = 1; i < argc; i++) {
        const std::string a = argv[i];
        if ((a == "--demo" || a == "--record") && i + 1 < argc) { demo = true; record = a == "--record"; out = argv[++i]; }
        else if (a == "--layers") film = true;
        else if (a == "--tall") tall = true;
    }
    film = film && record;
    if (tall) std::swap(kW, kH);
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(demo ? FLAG_WINDOW_HIDDEN : (FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT));
    InitWindow(tall ? 450 : 1280, tall ? 800 : 720, "Nakhla Football");
    if (!IsWindowReady()) return 1;
    if (demo) MakeDirectory(out);
    else SetTargetFPS(60);

    Art art = makeArt();
    RenderTexture2D screen = LoadRenderTexture(kW, kH);
    sim::World world;
    if (film) { world.player.pos = {38, 3}; world.ball.pos = {38.7f, 3}; }
    float lag = 0, time = 0, camX = 0, camZ = 0;
    int frame = 0, layers = BALL;

    while (!WindowShouldClose()) {
        const float dt = demo ? 1 / 60.0f : std::min(GetFrameTime(), 0.1f);
        const int pad = findPad();
        if (IsKeyPressed(KEY_R)) world = {};
        if (IsKeyPressed(KEY_L)) layers = layers % BALL + 1;
        if (film) layers = std::min(int(BALL), 1 + int(time / kLayerTime));
        if (IsKeyPressed(KEY_F)) ToggleBorderlessWindowed();
        const sim::Input in = film ? sim::Input{} : demo ? demoInput(time) : readInput(pad);
        if (film && frame > 60 * 10) break;
        for (lag += dt; lag >= 1 / 120.0f; lag -= 1 / 120.0f) sim::step(world, in, 1 / 120.0f);
        time += dt;

        // The camera looks a little ahead of the run and stops before the stadium ends.
        const sim::Player& p = world.player;
        const float ease = 1 - std::exp(-3.5f * dt);
        camX += (Clamp(p.pos.x + p.vel.x * 0.45f, -40, 40) - camX) * ease;
        camZ += (Clamp(p.pos.z * 0.8f, -24, 24) - camZ) * ease;
        Camera3D cam{{camX, 11.5f, camZ + 21}, {camX, 0.5f, camZ - 4.5f}, {0, 1, 0}, 38, CAMERA_PERSPECTIVE};

        if (tall) cam.fovy = 38;
        // The stadium layers get a wide view, so the palms and lights are in the picture too.
        if (film || layers < PLAYER) {
            Camera3D wide = cam;
            if (tall) { wide.position = {38, 26, 48}; wide.target = {48, 7.5f, -8}; wide.fovy = 62; }
            else { wide.position = {20, 24, 40}; wide.target = {34, 13, -8}; wide.fovy = 48; }
            // The film then moves in on the player, or he and the ball would be a few pixels.
            float k = film ? Clamp((time - (PLAYER - 1) * kLayerTime) / 1.1f, 0, 1) : 0;
            k = k * k * (3 - 2 * k);
            cam.position = Vector3Lerp(wide.position, {p.pos.x - 3, 5, p.pos.z + 11}, k);
            cam.target = Vector3Lerp(wide.target, {p.pos.x + 1, 1.2f, p.pos.z}, k);
            cam.fovy = Lerp(wide.fovy, tall ? 40.0f : 32.0f, k);
        }

        BeginTextureMode(screen);
        ClearBackground(kNight);
        const Color dusk{150, 74, 96, 255};
        DrawRectangleGradientV(0, 0, kW, kH / 2, kNight, dusk);
        DrawRectangle(0, kH / 2, kW, kH - kH / 2, dusk);
        BeginMode3D(cam);
        drawStadium(art, layers);
        if (layers >= PLAYER) drawPlayer(world.player);
        if (layers >= BALL) drawBall(world.ball);
        EndMode3D();
        DrawRectangle(kW - MeasureText("NAKHLA FOOTBALL", 10) - 16, 6, MeasureText("NAKHLA FOOTBALL", 10) + 12, 18, kNavy);
        DrawText("NAKHLA FOOTBALL", kW - MeasureText("NAKHLA FOOTBALL", 10) - 10, 10, 10, kCream);
        if (film || layers < BALL) {
            const int w = MeasureText(kLayerNames[layers], 10);
            DrawRectangle(8, 6, w + 12, 18, kOrange);
            DrawRectangleLines(7, 5, w + 14, 20, kCream);
            DrawText(kLayerNames[layers], 14, 10, 10, kCream);
        }
        if (time < 7 && !record) {
            const char* help = pad >= 0 ? tall ? "Stick: run   R1 / R2: sprint" : "Stick: run    R1 / R2: sprint" : tall ? "Arrows: run   Shift: sprint" : "Arrows or WASD: run    Shift: sprint    L: layers";
            DrawRectangle(kW / 2 - MeasureText(help, 10) / 2 - 6, kH - 24, MeasureText(help, 10) + 12, 18, kNavy);
            DrawText(help, kW / 2 - MeasureText(help, 10) / 2, kH - 20, 10, kCream);
        }
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        const float k = std::min(GetScreenWidth() / float(kW), GetScreenHeight() / float(kH));
        DrawTexturePro(screen.texture, {0, 0, float(kW), -float(kH)},
                       {(GetScreenWidth() - kW * k) / 2, (GetScreenHeight() - kH * k) / 2, kW * k, kH * k}, {0, 0}, 0, WHITE);
        EndDrawing();

        frame++;
        if (demo && (record || frame == 20 || frame == 120 || frame == 240 || frame == 310 || frame == 530)) {
            Image shot = LoadImageFromTexture(screen.texture);
            ImageFlipVertical(&shot);
            if (!record) ImageResizeNN(&shot, kW * 4, kH * 4); // 1920x1080; record.sh enlarges the film frames itself
            ExportImage(shot, TextFormat("%s/shot-%04d.png", out, frame));
            UnloadImage(shot);
        }
        if (demo && !film && frame > 540) break;
    }
    CloseWindow();
    return 0;
}
