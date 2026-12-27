# Untitled supernatural adventure (working repository)

The repository name is a legacy working identifier. The game is intended to be an
original IP and has no title yet. It is not affiliated with or licensed by any franchise.

## What is here today

| Path | What it is |
|---|---|
| `prototype-web/` | A browser prototype (React, Three.js, Rapier). A design reference, not the production game. |
| `Game/` | Unreal 5.9 spike project (never compiled) and engine-independent C++ rules with tests. |
| `Documentation/` | Audit, roadmap, technical architecture, asset provenance, decisions. |
| `tools/` | Repository checks used by CI. |

Targets: desktop and mobile as equals (`Documentation/PLATFORMS.md`). None is supported
yet. The Unreal spike has **not been compiled or packaged**; see
`Documentation/SPIKE_EVIDENCE.md`. Unreal Engine 5 is the intended production
engine. Multiplayer is not implemented.

## Test the Dual Reality rules

```sh
g++ -std=c++17 -Wall -Wextra -Werror -O2 Game/Tests/RealityRulesTests.cpp -o reality_tests && ./reality_tests
```

## Run the prototype

Requires Node.js 22.18 or newer.

```sh
cd prototype-web
npm ci
npm run dev      # development server
npm test         # logic tests
npm run lint
npm run build    # production build in prototype-web/dist
```

Controls: WASD/arrows move, Space leap, Q bolt, E pulse, Shift ward, R switch reality,
Esc menu.

No project licence has been granted. All rights reserved by the owner pending IP review.
