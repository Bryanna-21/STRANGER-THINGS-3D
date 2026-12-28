// Checks that the greybox geometry agrees with the puzzle rules, and the save format.
#include <cstdio>
#include <set>
#include <vector>
#include "../Core/OutpostLayout.h"
#include "../Core/SaveFormat.h"

using namespace reality;
using namespace outpost;

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failures; } } while (0)

static const float Seeds[PlaceCount][2] = {{0, 0}, {2000, 0}, {2000, 1000}, {3400, 0}, {4300, 0}};

// Places a player can walk to from a seed, using the physical boxes.
static std::set<int> walk(int from, Reality r, uint32_t flags) {
    constexpr int Step = 25, MinX = -1200, MinY = -700, W = 240, H = 100;
    std::set<int> found;
    std::vector<bool> seen(W * H);
    std::vector<int> queue;
    auto visit = [&](int cx, int cy) {
        if (cx < 0 || cy < 0 || cx >= W || cy >= H || seen[cy * W + cx]) return;
        const float x = float(MinX + cx * Step), y = float(MinY + cy * Step);
        if (blocked(x, y, r, flags)) return;
        seen[cy * W + cx] = true;
        queue.push_back(cy * W + cx);
        found.insert(placeAt(x, y));
    };
    visit((int(Seeds[from][0]) - MinX) / Step, (int(Seeds[from][1]) - MinY) / Step);
    for (size_t i = 0; i < queue.size(); ++i) {
        const int cx = queue[i] % W, cy = queue[i] / W;
        visit(cx + 1, cy); visit(cx - 1, cy); visit(cx, cy + 1); visit(cx, cy - 1);
    }
    return found;
}

// Places reachable according to the rules.
static std::set<int> byRules(const Level& level, int from, Reality r, uint32_t flags) {
    std::set<int> found;
    if (!level.places[from].open(r, flags)) return found;
    std::vector<int> queue{from};
    found.insert(from);
    for (size_t i = 0; i < queue.size(); ++i)
        for (int to = 0; to < PlaceCount; ++to) {
            State s{{{queue[i], r}}, flags};
            if (move(level, s, 0, to) && found.insert(to).second) queue.push_back(to);
        }
    return found;
}

int main() {
    const Level level = make();
    int compared = 0;
    for (uint32_t flags : {0u, 1u, 3u})
        for (Reality r : {Waking, Echo})
            for (int from = 0; from < PlaceCount; ++from) {
                const std::set<int> rules = byRules(level, from, r, flags);
                if (rules.empty()) continue;
                const std::set<int> walked = walk(from, r, flags);
                if (walked != rules) std::printf("mismatch: place %d reality %d flags %u\n", from, int(r), flags);
                CHECK(walked == rules);
                ++compared;
            }
    CHECK(level.places[placeAt(WheelX, WheelY - 100)].realities == Both);
    CHECK(placeAt(WheelX, WheelY) == SluiceHouse);

    CHECK(canShift(0.f, 0.f, reality::Waking, 0));              // shore
    CHECK(canShift(2000.f, 0.f, reality::Waking, 0));           // the Echo lakebed is still dry
    CHECK(canShift(2000.f, 0.f, reality::Echo, 0) == false);    // would be in the lake
    CHECK(canShift(2000.f, 0.f, reality::Echo, 3));             // drained
    CHECK(canShift(2000.f, 0.f, reality::Waking, 3) == false);  // would be in the flood
    CHECK(canShift(3000.f, 0.f, reality::Waking, 3) == false);  // inside the root wall
    CHECK(canShift(4400.f, 0.f, reality::Waking, 3) == false);  // the Echo tower has fallen

    // Golden save: every platform must produce and accept exactly these bytes.
    const std::string golden = "RSAVE 1\nflags=3\ncheck=" + std::to_string(checksum("RSAVE 1\nflags=3\n")) + "\n";
    CHECK(checksum("a") == 0xe40c292cu);
    CHECK(writeSave(3) == golden);
    uint32_t flags = 99;
    CHECK(readSave(golden, flags) && flags == 3);
    std::string damaged = golden;
    damaged[14] = '1';
    CHECK(!readSave(damaged, flags));
    CHECK(!readSave(writeSave(2), flags)); // wheel turned without cutting roots
    CHECK(!readSave("", flags));
    CHECK(flags == 3);

    if (failures) return 1;
    std::printf("spike core: layout matches rules in %d cases; save format ok\n", compared);
    return 0;
}
