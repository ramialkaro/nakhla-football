#include "sim.h"
#include <cstdio>
using namespace sim;

static int failures = 0;
static void check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) failures++;
}
static void run(World& w, Input in, float seconds) {
    for (int i = 0; i < int(seconds * 120); i++) step(w, in, 1 / 120.0f);
}

int main() {
    { World w; w.ball.pos = {20, 20}; run(w, {}, 1);
      check(length(w.player.vel) == 0, "no input: the player stands still"); }
    { World a, b; a.ball.pos = b.ball.pos = {-20, 20};
      run(a, {{1, 0}, false}, 1); run(b, {{1, 0}, true}, 1);
      check(b.player.pos.x > a.player.pos.x + 1, "sprint is faster than jogging"); }
    { World w; w.ball.pos = {-20, 20}; run(w, {{1, 1}, false}, 1);
      check(length(w.player.vel) <= kJogSpeed + 0.01f, "diagonal is not faster"); }
    { World w; run(w, {{1, 0}, true}, 3);
      check(w.hasBall && w.ball.pos.x > w.player.pos.x, "ball stays in front while sprinting"); }
    { World w; run(w, {{1, 0}, true}, 2); run(w, {{-1, 0}, true}, 1.5f);
      check(w.hasBall && w.ball.pos.x < w.player.pos.x, "ball survives a full turn"); }
    { World w; w.player.pos = {-30, 0}; w.ball.vel = {6, 0}; run(w, {}, 5);
      check(length(w.ball.vel) == 0, "a free ball slows down and stops"); }
    { World w; run(w, {{1, 0}, true}, 15);
      check(w.player.pos.x <= kHalfLength + kRunOff, "player cannot leave the stadium");
      check(std::fabs(w.ball.pos.x) <= kHalfLength + 0.3f, "ball over the line returns to the centre"); }
    return failures ? 1 : 0;
}
