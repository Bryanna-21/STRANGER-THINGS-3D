# Roadmap

The full-game stages are in `PRODUCTION_ROADMAP.md`; the gaps are in `GAP_REPORT.md`.
This page covers the technical spike.

Ordered by dependency. No dates until hardware, time and funding are known.

## Done
- Repository cleanup and web CI (PR #1, merged).
- Art direction and tested puzzle rules (PR #2, merged).

## 1. Cross-platform foundation
Done: PR #3 merged. Spike source is in review; progress is in `SPIKE_EVIDENCE.md`.

## 2. Unblock (owner)
Development PC specs; Mac, iPhone/iPad and Android devices available; developer
accounts; asset budget; hosting preference; repository visibility.

## 3. Technical spike (`PLATFORMS.md`, S1 to S6)
One pull request per step:

| PR | Content | Done when |
|---|---|---|
| A | `Game/` Unreal project, pinned version, packaging notes | Windows and Android packages launch |
| B | iOS build | Launches on a real device |
| C | Three input methods | Criterion 2 movement part |
| D | Puzzle and reality switch | Criteria 2 and 3 |
| E | Save and load | Criterion 5 |
| F | Two, then four players | Criteria 6 and 7 |
| G | Lighting choice and measurements; budgets revised | Criteria 4, 8, 9 |

Android starts in the first PR, not after desktop. If there is no Mac or iPhone, B stays
open and iOS is reported as untested.

## 4. Original world and story foundation
Alongside step 3. Done when the owner approves a premise, leads and one mission outline.

## 5. Vertical slice
The same content on desktop and mobile.

| Gate | Evidence |
|---|---|
| Desktop baseline | Packaged Windows build, full slice, performance and memory on declared minimum and recommended PCs |
| Mobile baseline | Packaged Android and iOS builds, same content, touch and controller, performance, memory, thermals, battery |
| Gameplay parity | Same puzzle logic, mission state, save progression and outcomes |
| Co-op parity | Four-player plan and a successful mixed-platform session; limitations listed |
| Visual scalability | Captures from each tier |

## Later
Production, alpha, beta, release, then additional platforms as access and testing allow.
