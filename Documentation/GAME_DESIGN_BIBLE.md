# Game design

> From the owner's "Story & Production Bible" for *The Hollow Current* (working title), received 30 December 2026. Describes intent, not what is built: see `GAP_REPORT.md`.

## 1. The game we are building

The Hollow Current is a cinematic, open-world supernatural adventure combining:

- Exploration and environmental storytelling.
- Psychological horror and survival.
- Third-person combat.
- Stealth and creature encounters.
- Investigation and mystery solving.
- Environmental puzzles.
- Character relationships and meaningful choices.
- A dual-reality gameplay system.
- Solo and four-player cooperative play.

The player explores a seemingly ordinary settlement surrounding a vast artificial lake. Beneath it lies a phenomenon that has gradually begun altering the physical structure of the world.

There is another version of the same geography.

It is not simply a dark copy of the normal world. Its structures, ecology, physical hazards and inhabitants operate under different rules.

The player must understand both worlds to survive either one.

## 2. Experience targets

| Category | Target |
|---|---|
| Total playtime | 40–50+ hours |
| Main campaign | 28–35 hours |
| Optional missions and exploration | 10–15+ hours |
| Main world regions | 8 interconnected regions |
| Major story chapters | 10 |
| Multiplayer | Up to four players |
| PvP | Not included initially |
| Endings | 3 major outcomes |
| Difficulty | Multiple difficulty settings |
| Perspective | Third-person |
| Replayability | Choices, collectibles, optional encounters and alternate outcomes |

These are design targets, not guaranteed production estimates. The actual content count must be validated against development capacity.

## 11. Systems required for the complete game

### Player systems
- Third-person movement.
- Sprinting and crouching.
- Climbing and traversal.
- Swimming and diving.
- Interaction.
- Equipment.
- Health and recovery.
- Combat and stealth.
- Character progression.

### Combat
- Melee.
- Ranged combat.
- Environmental weapons.
- Defensive actions.
- Creature-specific weaknesses.
- Cooperative combat interactions.

Combat should be deliberate and tense rather than turning the game into a conventional shooter.

### Exploration
- World map.
- Local navigation.
- Discoverable locations.
- Hidden passages.
- Environmental clues.
- Optional investigations.
- Collectible research records.

### Progression
- Character abilities.
- Equipment improvements.
- Tools.
- Research upgrades.
- World access.
- Story progression.

### Inventory
- Equipment.
- Consumables.
- Research materials.
- Quest items.
- Character-specific tools.

### Difficulty
- Story.
- Normal.
- Hard.
- Survival.

Difficulty should affect enemy behavior, resource availability and environmental threats without removing essential story content.

## 18. Non-negotiable requirements

1. One shared game codebase.
2. Desktop and mobile remain first-class design targets.
3. No separate mobile campaign.
4. No missing essential story content on mobile.
5. No multiplayer-only mandatory campaign puzzles.
6. No franchise-owned content without appropriate rights.
7. No unlicensed assets.
8. No fake implementation or placeholder systems represented as finished.
9. No platform support claims without actual device validation.
10. No purchases or paid services without explicit approval.
11. No production asset replacement with permanent greybox geometry.
12. No public release with incomplete campaign content.

### Visual quality rule

The target is photorealistic cinematic presentation, but performance must be measured on actual devices.

The game should use scalable assets, LODs, texture budgets, lighting strategies and effects quality tiers.

High-end desktop rendering should improve fidelity without changing the game's identity or gameplay.

### Build rule

Every meaningful production milestone must have:
- Source changes.
- Build evidence.
- Test evidence.
- Screenshots or video where appropriate.
- Documented remaining defects.

A successful C++ compilation is not proof of a finished game.

## 20. What happens next

Do not immediately attempt to build all eight regions.

First, translate this document into an actionable production structure in GitHub.

Create:

1. `Documentation/GAME_DESIGN_BIBLE.md`
2. `Documentation/STORY_BIBLE.md`
3. `Documentation/WORLD_DESIGN.md`
4. `Documentation/CAMPAIGN_MISSIONS.md`
5. `Documentation/CHARACTERS.md`
6. `Documentation/CREATURES_AND_AI.md`
7. `Documentation/VISUAL_DIRECTION.md`
8. `Documentation/AUDIO_DIRECTION.md`
9. `Documentation/MULTIPLAYER_DESIGN.md`
10. `Documentation/PRODUCTION_ROADMAP.md`
11. `Documentation/RELEASE_ACCEPTANCE.md`

Then audit the existing Unreal project against these documents.

Produce a gap report that identifies:
- What already exists.
- What is partially implemented.
- What is only documented.
- What is missing.
- What must be replaced.
- What can be reused.
- What blocks the next production stage.

Do not create fake levels, fake assets, simulated gameplay or placeholder screenshots to make the repository appear more complete.

Start implementation with the highest-risk reusable foundations, then build the first production-quality region and establish the visual standard that every other region must meet.

**The objective is a complete, original, premium-quality game. The vertical slice is an internal quality gate. It is not the final destination.**
