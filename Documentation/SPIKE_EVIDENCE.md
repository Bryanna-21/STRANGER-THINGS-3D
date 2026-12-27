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
RAM and disk unconfirmed). No Mac, iPhone, iPad or Android device confirmed.

## Known gaps in the spike code
- Reality switch waits for the server (no client prediction); expect a delay when joined.
- No reconnect handling, host migration or dedicated server target yet.
- Join by IP from the console only; no invites or internet play.
- Touch controls, look direction and gamepad axes are unverified.

## Steps on the Windows PC
1. `powershell -ExecutionPolicy Bypass -File tools\Check-DevPC.ps1` and keep the output.
2. Install Unreal 5.9 (Epic Games Launcher), Visual Studio Community 2026 with the C++
   game development tools, and, for Android, Android Studio per Epic's Android guide.
   All are free for this use; read their licence terms. Check free disk space first.
3. Right-click `Game/RealitySpike.uproject`, generate project files, open it and let it build.
4. Press Play. Controls: WASD, mouse, Space, R (switch reality), E (use the wheel).
5. `powershell -ExecutionPolicy Bypass -File tools\Package.ps1 -Platform Win64`, then `-Platform Android`.
6. Four players: host with console command `open /Engine/Maps/Entry?listen`, others
   `open <host IP>`. On a phone, the console opens with a four-finger tap in Development builds.
7. Save compatibility: copy `Saved/spike.sav` between devices and check the log line
   `SPIKE: save load ok`.

Attach for each result: log file, device model, OS, build configuration and a capture.
The log records `SPIKE: perf` lines every 30 seconds.

## Results
None yet.
