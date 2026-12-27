# Technical architecture (proposed, not implemented)

## Platforms
One codebase for desktop, mobile and later consoles. Platform differences live in device
profiles, input mappings and service interfaces, not in gameplay code. See
`PLATFORMS.md`, `NETWORKING.md` and `RISKS.md`.

## Project layout
The Unreal project goes in `Game/` beside `prototype-web/`, with one primary C++
module to start. Folders by feature: `Character/`, `Interaction/`, `Reality/`,
`Combat/`, `Save/`, `UI/`. Pin the UE5 version at kickoff and record it in
`DECISIONS.md`.

## Dual Reality
- One level, not two copies of the world. Actors that differ between realities carry
  a reality component: visible and collidable in A, B or both.
- Each linked object has a server-owned state. An action in one reality changes the
  state that the other reads (for example, a counterweight moved in B opens a gate
  in A).
- Which reality a player is in is replicated per player. Start per player so co-op
  partners can act on each other's side; validate this by playtest.

## Multiplayer
Server authoritative, cross-platform, no PvP. See `NETWORKING.md`.

## Input, UI, save
Enhanced Input (keyboard/mouse, gamepad and touch, remappable), UMG, versioned `SaveGame` with migration.

## Testing
Unreal Automation tests for rules (reality state, damage, save migration); functional
test maps for interactions; manual and automated sessions with 1, 2 and 4 players.
GitHub's hosted runners have no Unreal install, so engine builds need a licensed
machine (a Windows PC, and a Mac for Apple targets). Until then CI covers the web
prototype, repository checks and compiling the engine-independent rules.
