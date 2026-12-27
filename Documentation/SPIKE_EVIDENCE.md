# Spike evidence

Levels, weakest to strongest. A higher level is never implied by a lower one.

1. **Written** - source exists.
2. **Logic tested** - engine-independent tests run.
3. **Compiled** - built by the real toolchain for that target.
4. **Packaged** - installable build produced.
5. **Device tested** - run on a named physical device.

Emulators and editor previews are recorded as **simulated**, never as device tested.

## Test matrix

| Area | Windows | Android | iOS/iPadOS | macOS | Linux |
|---|---|---|---|---|---|
| Rules, layout, save format | Logic tested (CI) | Compiled only (CI, arm64) | Compiled only (CI, arm64) | Logic tested (CI) | Logic tested (CI) |
| Unreal project | Written | Written | Written, no packaging route | Not started | Not started |
| Movement: keyboard/mouse | Written | n/a | n/a | - | - |
| Movement: gamepad | Written | Written | Written | - | - |
| Movement: touch | - | Written | Written | - | - |
| Dual Reality in engine | Written | Written | Written | - | - |
| Save load across platforms | Written | Written | Written | - | - |
| 2 and 4 player session | Written (LAN only) | Written | Written | - | - |
| Performance and memory | Not measured | Not measured | Not measured | - | - |

Nothing in Unreal has been compiled. Devices available: one Windows PC (i5-1135G7, Iris Xe;
7.7 GB RAM, 158 GB free, Windows 11 Pro; no Visual Studio, Unreal or Android SDK on
27 December). No Mac, iPhone, iPad or Android device confirmed.

## Known gaps in the spike code
- Reality switch waits for the server (no client prediction); expect a delay when joined.
- No reconnect handling, host migration or dedicated server target yet.
- Join by IP from the console only; no invites or internet play.
- Touch controls, look direction and gamepad axes are unverified.

## What runs where
- **GitHub:** rule, layout and save tests on every pull request. "Unreal compile (Linux)"
  is started by hand (Actions tab) once the `GHCR_TOKEN` secret exists; whether the engine
  image fits on a hosted runner is untested.
- **Windows PC:** the Windows build, playing, controls, networking and performance.

## Steps on the Windows PC
1. `powershell -ExecutionPolicy Bypass -File tools/Check-DevPC.ps1` (done 27 December).
2. Install Visual Studio Community 2026 (Game development with C++) and Unreal 5.9
   without starter content, templates, debug symbols or other target platforms.
3. `powershell -ExecutionPolicy Bypass -File tools/Package.ps1` (uses 2 compile jobs on
   this PC and prints the first errors if it fails).
4. `powershell -ExecutionPolicy Bypass -File tools/Play.ps1`. Controls: WASD, mouse,
   Space, R (switch reality), E (use the wheel).
5. Two or more machines: `tools/Play.ps1 -HostGame`, others `-Join <host IP>`.
6. Android later: install Android Studio per Epic's guide, then `Package.ps1 -Platform Android`.
7. Save compatibility: copy `Saved/spike.sav` between devices; the log shows `SPIKE: save load ok`.

Attach for each result: log file, device model, OS, build configuration and a capture.
The log records `SPIKE: perf` lines every 30 seconds.

## Results
None yet.
