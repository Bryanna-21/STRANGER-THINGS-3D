// Exhaustively searches every reachable state of the first puzzle.
#include <cstdio>
#include <functional>
#include <map>
#include <set>
#include "../Core/OutpostPuzzle.h"

using namespace reality;
using namespace outpost;

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failures; } } while (0)

static std::vector<int> key(const State& s) {
    std::vector<int> k{int(s.flags)};
    for (const Player& p : s.players) { k.push_back(p.place); k.push_back(p.reality); }
    return k;
}

static std::vector<State> successors(const Level& l, const State& s, bool canShift) {
    std::vector<State> out;
    for (int who = 0; who < int(s.players.size()); ++who) {
        for (int to = 0; to < PlaceCount; ++to) { State n = s; if (move(l, n, who, to)) out.push_back(n); }
        if (canShift) { State n = s; if (shift(l, n, who)) out.push_back(n); }
        for (int a = 0; a < int(l.actions.size()); ++a) { State n = s; if (act(l, n, who, a)) out.push_back(n); }
    }
    return out;
}

static std::vector<State> reachable(const Level& l, const State& start, bool canShift = true) {
    std::vector<State> all{start};
    std::set<std::vector<int>> seen{key(start)};
    for (size_t i = 0; i < all.size(); ++i)
        for (const State& n : successors(l, State(all[i]), canShift))
            if (seen.insert(key(n)).second) all.push_back(n);
    return all;
}

static bool allAtTop(const State& s) {
    for (const Player& p : s.players) if (p.place != TowerTop) return false;
    return true;
}

static bool solvable(const Level& l, const State& start, bool canShift = true) {
    for (const State& s : reachable(l, start, canShift)) if (allAtTop(s)) return true;
    return false;
}

int main() {
    const Level level = make();
    const State solo{{{Shore, Waking}}, 0};
    const State duo{{{Shore, Waking}, {Shore, Waking}}, 0};

    CHECK(solvable(level, solo));
    CHECK(solvable(level, duo));
    CHECK(!solvable(level, solo, false)); // needs the reality switch

    // Handoff test: if Echo were only a tint, the world would be the same in both,
    // so switching could not help. Model that as one world with every action in it.
    Level tint = level;
    for (Action& a : tint.actions) a.reality = Waking;
    CHECK(!solvable(tint, solo, false));

    // Every action is required.
    for (size_t i = 0; i < level.actions.size(); ++i) {
        Level without = level;
        without.actions.erase(without.actions.begin() + i);
        CHECK(!solvable(without, solo));
    }

    // No soft-locks: the goal stays reachable from every reachable state.
    for (const State& start : {solo, duo})
        for (const State& s : reachable(level, start))
            CHECK(solvable(level, s));

    // The flood is refused while a partner stands on the Echo lakebed.
    State s{{{SluiceHouse, Waking}, {Lakebed, Echo}}, RootsCut};
    CHECK(!act(level, s, 0, TurnWheel));
    CHECK(s.flags == RootsCut);
    CHECK(move(level, s, 1, Shore));
    CHECK(act(level, s, 0, TurnWheel));

    // No footing, no shift.
    State top{{{TowerTop, Waking}}, SluiceOpen | RootsCut};
    CHECK(!shift(level, top, 0));

    if (failures) return 1;
    std::printf("reality rules: all checks passed (%zu two-player states searched)\n", reachable(level, duo).size());
    return 0;
}
