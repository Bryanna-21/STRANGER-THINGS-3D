// Greybox geometry of the first region (centimetres), engine-independent so that
// tests can prove it matches the rules in OutpostPuzzle.h.
#pragma once
#include <vector>
#include "OutpostPuzzle.h"

namespace outpost {

struct Box {
    const char* name;
    float minX, minY, maxX, maxY, height;
    uint8_t realities;
    uint32_t hiddenBy; // absent once any of these flags is set
    uint32_t needs;    // present only once all of these flags are set

    bool present(Reality r, uint32_t flags) const {
        return (realities & r) && !(flags & hiddenBy) && (flags & needs) == needs;
    }
};

constexpr float PlayerRadius = 35.f;
constexpr float WheelX = 2000.f, WheelY = 1300.f, WheelReach = 250.f;

// Solid obstacles. Floors, the ramp and the tower platform are built by the engine layer.
inline const std::vector<Box>& boxes() {
    static const std::vector<Box> all = {
        // name          minX   minY  maxX  maxY  height realities hiddenBy needs
        {"WallWest",    -1100, -600, -1000,  600, 300, Both, 0, 0},
        {"WallEast",     4600, -600,  4700,  600, 500, Both, 0, 0},
        {"WallSouth",   -1100, -600,  4700, -500, 300, Both, 0, 0},
        {"WallNorthA",  -1100,  500,  1500,  600, 300, Both, 0, 0},
        {"WallNorthB",   2500,  500,  4700,  600, 300, Both, 0, 0},
        {"SluiceWest",   1400,  500,  1500, 1600, 300, Both, 0, 0},
        {"SluiceEast",   2500,  500,  2600, 1600, 300, Both, 0, 0},
        {"SluiceBack",   1400, 1500,  2600, 1600, 300, Both, 0, 0},
        {"LakeWater",    1000, -500,  3000,  500,  60, Waking, SluiceOpen, 0},
        {"EchoFlood",    1000, -500,  3000,  500,  60, Echo, 0, SluiceOpen},
        {"RootWall",     2980, -500,  3020,  500, 300, Echo, 0, 0},
        {"FallenTower",  3800, -500,  3900,  500, 300, Echo, 0, 0},
    };
    return all;
}

inline bool blocked(float x, float y, Reality r, uint32_t flags) {
    for (const Box& b : boxes())
        if (b.present(r, flags) && x > b.minX - PlayerRadius && x < b.maxX + PlayerRadius &&
            y > b.minY - PlayerRadius && y < b.maxY + PlayerRadius)
            return true;
    return false;
}

inline Place placeAt(float x, float y) {
    if (y >= 500.f) return SluiceHouse;
    if (x < 1000.f) return Shore;
    if (x < 3000.f) return Lakebed;
    if (x < 3800.f) return TowerBase;
    return TowerTop;
}

// Whether a player standing at (x, y) may switch to the other reality. The host
// decides with this; a client uses it to show the switch before the host answers.
inline bool canShift(float x, float y, Reality from, uint32_t flags) {
    State s;
    s.flags = flags;
    s.players = {{placeAt(x, y), from}};
    return reality::shift(make(), s, 0) && !blocked(x, y, s.players[0].reality, flags);
}

} // namespace outpost
