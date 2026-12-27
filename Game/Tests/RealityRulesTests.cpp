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
        without.actions.clear();
        for (size_t j = 0; j < level.actions.size(); ++j)
            if (j != i) without.actions.push_back(level.actions[j]);
        CHECK(!solvable(without, solo));
    }

    // No soft-locks with 1 to 4 players: every reachable state can still reach the goal.
    for (int count = 1; count <= 4; ++count) {
        const State start{std::vector<Player>(count, {Shore, Waking}), 0};
        const std::vector<State> all = reachable(level, start);
        std::map<std::vector<int>, int> index;
        for (size_t i = 0; i < all.size(); ++i) index[key(all[i])] = int(i);

        // Walk the transitions backwards from every goal state.
        std::vector<std::vector<int>> parents(all.size());
        std::vector<int> queue;
        std::vector<bool> canFinish(all.size(), false);
        for (size_t i = 0; i < all.size(); ++i) {
            for (const State& n : successors(level, all[i], true)) parents[index.at(key(n))].push_back(int(i));
            if (allAtTop(all[i])) { canFinish[i] = true; queue.push_back(int(i)); }
        }
        CHECK(!queue.empty());
        for (size_t i = 0; i < queue.size(); ++i)
            for (int p : parents[queue[i]])
                if (!canFinish[p]) { canFinish[p] = true; queue.push_back(p); }
        CHECK(queue.size() == all.size());
        std::printf("%d player(s): %zu states, %zu can finish\n", count, all.size(), queue.size());
    }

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
    std::printf("reality rules: all checks passed\n");
    return 0;
}
