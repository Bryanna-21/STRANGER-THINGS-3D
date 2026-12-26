# Technical architecture (proposed, not implemented)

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
Listen server, server authoritative, no PvP. Clients send intent; the server decides
damage, interactions, puzzle state and mission progress. State lives in replicated
properties so that late joiners receive it. Decide before persistence work: shared or
per-player progression, and what happens when the host leaves.

## Input, UI, save
Enhanced Input (keyboard/mouse and gamepad), UMG, versioned `SaveGame` with migration.

## Testing
Unreal Automation tests for rules (reality state, damage, save migration); functional
test maps for interactions; manual and automated sessions with 1, 2 and 4 players.
GitHub's hosted runners have no Unreal install, so engine builds need a licensed
Windows machine (the owner's PC or a self-hosted runner). Until then CI covers the
web prototype and repository checks only.
