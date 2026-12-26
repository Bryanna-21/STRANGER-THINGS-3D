// First-region puzzle. See Documentation/VERTICAL_SLICE.md.
#pragma once
#include "RealityRules.h"

namespace outpost {
using namespace reality;

enum Place { Shore, Lakebed, SluiceHouse, TowerBase, TowerTop, PlaceCount };
enum Flag : uint32_t { RootsCut = 1, SluiceOpen = 2 };
enum ActionId { CutRoots, TurnWheel };

inline Level make() {
    Level l;
    l.places = {
        {Both},                    // Shore
        {Both, SluiceOpen, SluiceOpen}, // Lakebed: drains in Waking, floods in Echo
        {Both},                    // SluiceHouse
        {Both},                    // TowerBase
        {Waking},                  // TowerTop: the Echo tower has fallen
    };
    l.links = {
        {Shore, Lakebed, {Both}},
        {Lakebed, SluiceHouse, {Both}},
        {Lakebed, TowerBase, {Waking}}, // root wall in Echo
        {TowerBase, TowerTop, {Waking}},
    };
    l.actions = {
        {SluiceHouse, Echo, 0, RootsCut},            // free the wheel from the Echo side
        {SluiceHouse, Waking, RootsCut, SluiceOpen}, // then it turns on the Waking side
    };
    return l;
}
} // namespace outpost
