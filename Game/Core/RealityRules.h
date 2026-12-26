// Engine-independent Dual Reality rules (C++17, no Unreal types).
// Intended to be owned by the server; an Unreal layer will replicate the results.
#pragma once
#include <cstdint>
#include <vector>

namespace reality {

enum Reality : uint8_t { Waking = 1, Echo = 2 };
constexpr uint8_t Both = Waking | Echo;

// A condition on the shared world flags, evaluated per reality.
struct Passage {
    uint8_t realities = 0;      // where it exists at all
    uint32_t wakingNeeds = 0;   // flags that must be set to use it in Waking
    uint32_t echoBlockedBy = 0; // flags that close it in Echo

    bool open(Reality r, uint32_t flags) const {
        if (!(realities & r)) return false;
        if (r == Waking) return (flags & wakingNeeds) == wakingNeeds;
        return (flags & echoBlockedBy) == 0;
    }
};

struct Link { int a, b; Passage passage; };
struct Action { int place; Reality reality; uint32_t needs; uint32_t sets; };
struct Level {
    std::vector<Passage> places;
    std::vector<Link> links;
    std::vector<Action> actions;
};

struct Player { int place; Reality reality; };
struct State { std::vector<Player> players; uint32_t flags = 0; };

// Each request returns false and leaves the state unchanged when refused.
inline bool move(const Level& level, State& s, int who, int to) {
    Player& p = s.players.at(who);
    if (!level.places.at(to).open(p.reality, s.flags)) return false;
    for (const Link& l : level.links) {
        const bool joins = (l.a == p.place && l.b == to) || (l.b == p.place && l.a == to);
        if (joins && l.passage.open(p.reality, s.flags)) { p.place = to; return true; }
    }
    return false;
}

// Refused where the other reality has no footing.
inline bool shift(const Level& level, State& s, int who) {
    Player& p = s.players.at(who);
    const Reality other = p.reality == Waking ? Echo : Waking;
    if (!level.places.at(p.place).open(other, s.flags)) return false;
    p.reality = other;
    return true;
}

// Refused if the change would remove the ground under any player.
inline bool act(const Level& level, State& s, int who, int index) {
    const Player& p = s.players.at(who);
    const Action& a = level.actions.at(index);
    if (p.place != a.place || p.reality != a.reality) return false;
    if ((s.flags & a.needs) != a.needs || (s.flags & a.sets) == a.sets) return false;
    const uint32_t next = s.flags | a.sets;
    for (const Player& other : s.players)
        if (!level.places.at(other.place).open(other.reality, next)) return false;
    s.flags = next;
    return true;
}

} // namespace reality
