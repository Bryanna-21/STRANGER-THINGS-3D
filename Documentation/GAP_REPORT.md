# Gap report: the repository against the production bible

Audited 30 December 2026 at `main` c0a329b, by reading the source and the CI results.
The game in `Game/` is a greybox technical spike (about 1,000 lines of C++). None of the
campaign, world, characters or creatures exists.

## Exists (with its evidence; details in `SPIKE_EVIDENCE.md`)
| Item | Evidence | Limit |
|---|---|---|
| Unreal 5.9 C++ project, Linux package | CI compile, cook, package | Linux only |
| Server-authoritative co-op, 4-player cap | Headless CI test, one machine | Never on separate machines |
| Reality switch predicted on the player's device, with restrictions | 33 ms under simulated lag | Refusal never seen on screen |
| One shared puzzle where one reality changes the other | Rule tests and CI run | One region, two flags |
| Join/host-loss messages, reconnect, session recovery | CI test | Not host migration |
| Drawing on screen | Software renderer with `-sm5` | No real graphics card verified |

## Partial
| Bible item | What there is | What is missing |
|---|---|---|
| Third-person movement | Walk, jump, orbit camera | Sprint, crouch, climb, swim, dive, animation |
| Input | Keyboard, mouse, gamepad mappings, touch buttons | Gamepad and touch never tried; no rebinding |
| Interaction | One wheel | A general interaction system |
| Save | Three puzzle states with a checksum | Position, character, inventory, chapter, choices, migration |
| Echo Realm | Different collision, visibility and light colour | Its own structures, ecology, materials, sound, creatures. A light tint is what the bible says not to rely on |
| Co-op sessions | Direct LAN/IP host | Invites, menus, join over the internet, cross-platform, dedicated servers, host migration |
| Performance | Frame-time logging | Device baselines and budgets |

## Only documented
Story, characters, creatures, regions, chapters, endings, side missions, art and audio
direction, release checklist.

## Missing
Combat, stealth, creature AI, companion AI, character switching, inventory,
progression, dialogue, cinematics, missions, map, streaming, UI menus, settings,
accessibility, difficulty, audio, and all production art (there is no `Content/`).

## Replace
| Now | Why | With |
|---|---|---|
| Geometry and puzzle hard-coded in C++ (`SpikeWorld`, `OutpostLayout`, `OutpostPuzzle`) | Cannot scale to eight regions | Maps plus data assets, World Partition streaming |
| 32-bit flags in a fixed list of save strings | Cannot hold a campaign | Versioned, extensible save |
| Placeholder cylinder and engine cubes | Rule 11 | Original characters and environments |
| Single module with a test bot inside it | Testing code ships with the game | Separate game, systems and test modules |

## Reuse
- The server-authoritative pattern and predicted reality switch (`SpikeMovement`).
- Per-reality collision channels.
- Engine-independent rules and their tests, as the pattern for new systems.
- Session, reconnect and recovery handling; the CI network test; packaging.
- `prototype-web/`: reference for combat and investigation ideas only; no Unreal code.

## What blocks the next stage
Stage 1 ends with "a stable technical foundation and verified prototype builds".

1. **Windows and Android builds.** Neither has ever been built. GitHub's Unreal image
   builds Linux only. The Android workflow (PR #12) failed on 30 December with "The
   Android platform is not supported from this engine distribution." Options: build on
   the owner's PC (7.7 GB RAM, well below Epic's recommendation) or rent a machine (paid,
   needs approval).
2. **No real-hardware test.** The owner downloaded the Linux build and reports a problem
   playing it; not yet described.
3. **No art, animation, voice or music, and a budget of zero.** Stage 3 and the visual
   rule cannot be met with engine shapes. Free assets must be licensed for this use.
4. **Scope.** Eight regions, ten chapters, 40+ hours, four voiced characters and seven
   creatures is normally the work of a funded team over years. There is no team or date.

## Questions for the owner (the bible leaves these open or disagrees with itself)
1. The chapter estimates add to **33–39 hours**; the main campaign target is 28–35.
2. It is headed "proposed", Part I says "locked". Treated here as the adopted direction,
   with the title still provisional.
3. Brackenwood has hunting and resource collection, but no hunting or crafting system is
   listed.
4. The missing sister has no name and no resolved fate in any ending.
5. Which region is built to production quality first? Suggested: the Siltglass Shore
   outpost, because the spike already has its lake, sluice and tower. Water is costly on
   phones.

## Originality
A declining small town, a secretive institute, an experiment that opened a dark
counterpart world and a missing family member is still close to the premise of
*Stranger Things*, despite new names. The physical rules, the Resonant Network and the
reservoir setting help. Get a legal originality review before release. "The Hollow
Current" has had one quick web search, not a trademark search.

## Also found
- `android-apk.yml` puts "Stranger Things" in the workflow and release names, against the
  IP rule, and cannot succeed with the current image. If it did, it would publish a
  permanent public download. Recommended: remove it (owner's decision).
- The repository is public, so this story, including the endings, is readable by anyone.

## Suggested order of work
1. Get the spike running on the owner's PC or a phone.
2. Turn the spike's fixed code into reusable systems: data-driven realities and
   interactions, then an extensible save. Both can be built and tested in CI.
3. Movement set and animation pipeline.
4. First production region.
