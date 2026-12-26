// Game rules only: no drawing, no keyboard. That is why it can be tested on its own.
// Units are metres and seconds. x runs along the pitch, z runs across it (+z is near the camera).
#pragma once
#include <algorithm>
#include <cmath>

namespace sim {

constexpr float kHalfLength = 52.5f;
constexpr float kHalfWidth = 34.0f;
constexpr float kRunOff = 3.0f;       // how far the player may leave the pitch
constexpr float kJogSpeed = 5.6f;
constexpr float kSprintSpeed = 8.4f;
constexpr float kAccel = 24.0f;
constexpr float kTurnRate = 11.0f;    // radians per second
constexpr float kControlRange = 1.5f; // the ball obeys the feet inside this distance
constexpr float kBallFriction = 3.2f;
constexpr float kPi = 3.14159265f;

struct Vec { float x = 0, z = 0; };
inline Vec operator+(Vec a, Vec b) { return {a.x + b.x, a.z + b.z}; }
inline Vec operator-(Vec a, Vec b) { return {a.x - b.x, a.z - b.z}; }
inline Vec operator*(Vec a, float s) { return {a.x * s, a.z * s}; }
inline float length(Vec a) { return std::sqrt(a.x * a.x + a.z * a.z); }

struct Input { Vec move; bool sprint = false; };

struct Player {
    Vec pos{-3.0f, 0}, vel;
    float angle = kPi / 2; // 0 looks at +z, pi/2 looks at +x
    float stride = 0;      // drives the leg animation
};
struct Ball { Vec pos{0, 0}, vel; float roll = 0; };

struct World {
    Player player;
    Ball ball;
    bool hasBall = false;
};

inline Vec facing(const Player& p) { return {std::sin(p.angle), std::cos(p.angle)}; }

inline Vec approach(Vec from, Vec to, float step) {
    Vec d = to - from;
    float l = length(d);
    return l <= step || l == 0 ? to : from + d * (step / l);
}

inline void step(World& w, Input in, float dt) {
    Player& p = w.player;
    Ball& b = w.ball;

    // 1. Player: a diagonal must not be faster than a straight line.
    float power = length(in.move);
    if (power > 1) { in.move = in.move * (1 / power); power = 1; }
    Vec want = in.move * (in.sprint ? kSprintSpeed : kJogSpeed);
    p.vel = approach(p.vel, want, kAccel * dt);
    p.pos = p.pos + p.vel * dt;
    p.pos.x = std::clamp(p.pos.x, -kHalfLength - kRunOff, kHalfLength + kRunOff);
    p.pos.z = std::clamp(p.pos.z, -kHalfWidth - kRunOff, kHalfWidth + kRunOff);

    if (power > 0.05f) {
        float diff = std::remainder(std::atan2(in.move.x, in.move.z) - p.angle, 2 * kPi);
        p.angle += std::clamp(diff, -kTurnRate * dt, kTurnRate * dt);
    }
    float speed = length(p.vel);
    p.stride += speed * dt * 2.1f;

    // 2. Ball: near the feet it is pulled to a spot in front of them, otherwise it just rolls.
    w.hasBall = length(b.pos - p.pos) < kControlRange;
    if (w.hasBall) {
        // Each stride pushes the ball a little further, so it looks kicked and not glued.
        float touch = 0.62f + speed * 0.045f + 0.16f * std::sin(p.stride) * std::min(1.0f, speed / 4);
        Vec spot = p.pos + facing(p) * touch;
        b.vel = p.vel + (spot - b.pos) * 10.0f;
    } else {
        b.vel = approach(b.vel, {}, kBallFriction * dt);
    }
    b.pos = b.pos + b.vel * dt;
    b.roll += length(b.vel) * dt / 0.16f;

    // 3. Over the line: back to the centre spot. Throw-ins and corners come in video 5.
    if (std::fabs(b.pos.x) > kHalfLength + 0.3f || std::fabs(b.pos.z) > kHalfWidth + 0.3f) {
        b = Ball{};
        w.hasBall = false;
    }
}

} // namespace sim
