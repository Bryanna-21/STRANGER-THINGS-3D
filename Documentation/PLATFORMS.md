# Platforms, rendering, budgets and the technical spike

Owner decision (addendum v1.0, 26 December 2026, locked): desktop and mobile are equal
first-class targets; mobile gets the full campaign and four-player co-op; one codebase.

**No platform is supported today.** There is no Unreal project or packaged build.
Engine facts below were checked against Epic's documentation on 27 December 2026 for
Unreal 5.9 (released 10 December). Re-check them when the version is pinned.

Engine (approved): latest 5.9 patch; 5.8 only for a demonstrated compatibility blocker.

## Compatibility matrix

| Target | Toolchain (5.9) | Rendering | Needed from owner | Main constraint | Status |
|---|---|---|---|---|---|
| Windows | Visual Studio | Desktop renderer (SM6/SM5) | Dev PC | Performance spread | Not built |
| Linux | clang 20.1.8; Windows can cross-compile x86_64 | Vulkan; Nanite/Lumen need recent GPU and driver | Test PC | Plugin and driver coverage | Not built |
| macOS | Xcode 26.0 to 26.1.1 (26.4 incompatible) | Metal; Nanite/VSM beta on M2+ | Mac | Apple-silicon variation | Not built |
| Android | SDK 34+ compile, min install 26, NDK r27c, arm64 | Mobile renderer, Vulkan or GLES 3.2 | Phones, Play account | GPU/driver spread, thermals | Not built |
| iOS / iPadOS | Xcode 26.x, minimum iOS 17 | Mobile renderer, Metal | Mac, iPhone/iPad, Apple developer account | 4 GB uncompressed app limit | Not built |
| Handheld PC | Windows build; SteamOS via Proton or Linux | Desktop renderer, low preset | Device | Power and small screen | Not built |
| PlayStation | Platform-holder SDK | Desktop renderer | Developer approval, devkit | Certification; details under NDA | Not assessed |
| Xbox | Platform-holder SDK (GDK) | Desktop renderer | Developer approval, devkit | Certification; details under NDA | Not assessed |

## Rendering strategy

Epic's feature table lists **no Nanite, no Lumen and no virtual shadow maps** in the
mobile renderer. Running the desktop renderer on phones is beta on iOS and experimental
on Android, and Epic advises against shipping it. Mobile Lumen is experimental, Android
only. So:

1. **Author for mobile, enhance for desktop.** Every mesh has hand-checked LODs and works
   without Nanite. Every level reads correctly without Lumen. Nanite, Lumen and virtual
   shadow maps are desktop/console enhancements over the same assets and layout.
2. **Mobile path:** start with Mobile Forward (engine default); compare Mobile Deferred
   on the same devices before choosing.
3. **Lighting is unresolved and the spike must answer it.** Candidates: (a) few dynamic
   lights with cheap shadows everywhere; (b) precomputed lighting per reality on mobile.
   (b) looks better for the cost but must cope with switching reality at run time and
   with streaming.
4. **Identical in every tier:** layout, collision, landmarks, puzzle objects, hazards and
   the silhouettes that tell the realities apart. **May vary:** resolution, textures,
   shadow quality, foliage density, ambient effects, view distance. Never remove an
   object that blocks, hides or informs.
5. Device profiles pick a default tier; the player can override it.

## Budgets (proposed starting targets, not measurements or minimum specifications)

| Measure | Mobile low | Mobile high | Desktop minimum | Desktop recommended |
|---|---|---|---|---|
| Frame rate, sustained | 30 | 30 | 30 | 60 |
| Frame time p95 | 33.3 ms | 33.3 ms | 33.3 ms | 16.7 ms |
| Process memory peak | 1.8 GB | 2.5 GB | 6 GB | 10 GB |
| GPU memory | shared | shared | 4 GB | 8 GB |
| Level load, cold | 30 s | 20 s | 25 s | 15 s |

All tiers: network at most 100 kbit/s per client downstream with four players.
Mobile: 30-minute session with no sustained drop below target; record surface
temperature and throttling; battery drain under 25% per hour.

**Size:** Apple limits an iOS app to 4 GB uncompressed. Budget the slice at 1.5 GB or
less. Investigate texture and audio compression, packaging options and platform
downloadable-content mechanisms before deciding whether the full campaign needs downloads
after install.

Revise every number after the first device measurements.

## Test devices

To be chosen from hardware the owner can actually use: low, middle and high for Android;
two for iOS/iPadOS; minimum and recommended Windows. Record model, OS, engine version
and build configuration with every result.

## Technical spike

Smallest project that answers the open questions. Greybox plus one representative asset
set (a tree, rock, cabin wall, water patch). No story, combat or final art.

| Step | Content |
|---|---|
| S1 | Empty C++ project packaged and launched on Windows and Android, then iOS |
| S2 | Third-person movement with keyboard/mouse, gamepad and touch (Enhanced Input) |
| S3 | The first-region puzzle using `Game/Core/`, both realities, one streamed area |
| S4 | Versioned save and load; the same save file loaded on desktop and mobile |
| S5 | Two players, then four, mixed desktop and mobile |
| S6 | Lighting comparison and device measurements |

## Acceptance criteria for the spike

A row passes only on a packaged build on a real device, with logs or a capture attached.

| # | Criterion | Desktop | Mobile |
|---|---|---|---|
| 1 | Installs and reaches play from a clean install, 10 of 10 launches | Windows | Android and iOS |
| 2 | Puzzle completed with each input method | Keyboard/mouse, gamepad | Touch, gamepad |
| 3 | Reality switch: no hitch over 100 ms across 20 switches | yes | yes |
| 4 | Frame time p95 and memory peak within the budget table | yes | yes |
| 5 | Save made on one platform loads with identical state on the other | yes | yes |
| 6 | Four players, at least one each on Windows, Android and iOS, finish with identical puzzle state | yes | yes |
| 7 | Join late, disconnect, reconnect; phone backgrounded for 60 s | yes | yes |
| 8 | 30-minute run within budgets, no crash | yes | plus thermals and battery |
| 9 | Screenshots per tier: realities distinguishable in greyscale | yes | yes |

Linux and macOS: repeat 1 to 4 once the above passes. Consoles: not before platform
access exists.

## Sources
- https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-5-9-release-notes
- https://dev.epicgames.com/documentation/unreal-engine/rendering-features-reference
- https://dev.epicgames.com/documentation/en-us/unreal-engine/using-the-desktop-renderer-on-mobile-in-unreal-engine
- https://dev.epicgames.com/documentation/en-us/unreal-engine/using-lumen-global-illumination-on-mobile-in-unreal-engine
- https://dev.epicgames.com/documentation/unreal-engine/mobile-rendering-and-shading-modes-for-unreal-engine
- https://dev.epicgames.com/documentation/en-us/unreal-engine/android-development-requirements-for-unreal-engine
- https://dev.epicgames.com/documentation/unreal-engine/linux-development-requirements-for-unreal-engine
- https://dev.epicgames.com/documentation/unreal-engine/macos-development-requirements-for-unreal-engine
- https://developer.apple.com/help/app-store-connect/reference/maximum-build-file-sizes/
