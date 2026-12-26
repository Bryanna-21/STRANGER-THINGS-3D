# Current-state audit

Baseline: `main` at `faaf93022fa1ea48b8f4bedbbb571bba9b6aee18` (3 commits, 1 branch,
no tags), inspected 26 December 2026. GitHub settings, pull requests, secrets and
branch protection were **not** inspected (no API access).

## Architecture at baseline
`App.tsx` hosts one React Three Fiber canvas. `gameStore.ts` (Zustand) holds campaign
state and saves to `localStorage`. `Combatants.tsx` runs movement, abilities, boss AI
and projectiles in one per-frame loop. `HawkinsWorld.tsx` builds the town. A DOM HUD
overlays the canvas.

## What works
Move, leap, bolt, pulse, ward, clue pickup, one boss fight per chapter, chapter
unlocks, two ability upgrades, local save, touch controls.

## What is shallower than it looks
- Seven "chapters" are one map and one boss rig with different numbers and text.
- The reality switch changes colours, vines, particles and boss aggression. It changes
  no route, object or puzzle, so it does **not** meet the Dual Reality test.
- Cars and pedestrians are decoration. Buildings have colliders that the player
  passes through (collision groups exclude the player).
- No multiplayer, no animation system, no navigation, no settings menu.

## Defects found and fixed on this branch
| Defect | Evidence before |
|---|---|
| Keyboard movement and audio dead under `npm run dev` | Headless Chrome: S key did nothing in dev, moved the player in the production build |
| Restarting the current chapter left collected clues gone, so it could not be finished | Headless Chrome: counter stayed 0/2 after walking back to the clue |
| Damage applied while paused, and to the boss after defeat | Store calls in the running dev build |
| Canvas shifted right and clipped on windows wider than 1126px | Screenshot at 1280px |
| 1 critical advisory (`cross-spawn`, transitive) | `npm audit`; lockfile patched to 7.1.2 |

## Known defects, not fixed
- Defeat then "Rematch" returns to chapter 1, not the failed chapter.
- Restarting a chapter awards clue XP again, so XP can be farmed.
- The cast/ward glow on characters does not update (ref read during render).
- 5 lint warnings (`ArenaLighting.tsx`, `CharacterMesh.tsx`).
- One JavaScript bundle of about 3.5 MB (about 1.2 MB gzipped).
- Buildings do not block the player.
- Frame rate on real hardware has not been measured (test machine used software GL).
- Audio output, touch controls, other browsers and a full 7-chapter playthrough
  were not tested.

## Intellectual property risk (not legal advice)
The baseline used franchise character names, place names, terminology and a story
framed as fan tribute. This branch removes the names from the current tree. It does
**not** remove:
- Derivative concepts: a telekinetic protagonist, a small town, a lab, a missing
  resident, a dark mirror dimension with spores and vines. These need redesign.
- The names in Git history and on `main` until merged.
- The repository name and its public visibility.

Treat the prototype as reference only, do not market or publish it, and get qualified
IP review before commercial release.

## Keep, rework, replace
| Item | Verdict |
|---|---|
| Combat tuning values, ward/pulse/bolt timings | Keep as design reference |
| Clue gate before the boss can be finished | Keep the idea |
| Save clamping and migration approach | Reimplement in Unreal `SaveGame` |
| Movement, camera, AI, projectiles, physics | Replace with Unreal systems; do not port line by line |
| World, characters, HUD, audio | Replace with original work |
| Story text, chapter list, boss list | Discard; write an original story bible |
