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
| Unreal project | Written | Written | Written, no packaging route | Not started | Packaged (CI) |
| Movement: keyboard/mouse | Written | n/a | n/a | - | - |
| Movement: gamepad | Written | Written | Written | - | - |
| Movement: touch | - | Written | Written | - | - |
| Dual Reality in engine | Written | Written | Written | - | Run headless (CI) |
| Save load across platforms | Written | Written | Written | - | Reload on same machine (CI) |
| 2 and 4 player session | Written (LAN only) | Written | Written | - | Run headless, one machine (CI) |
| Performance and memory | Not measured | Not measured | Not measured | - | Not measured |

"Headless" means no rendering and no input devices: a test bot drives the characters.
Nothing has been built for Windows or Android, and nothing has run on a physical player
device. Devices available: one Windows PC (i5-1135G7, Iris Xe;
7.7 GB RAM, 158 GB free, Windows 11 Pro; no Visual Studio, Unreal or Android SDK on
27 December). No Mac, iPhone, iPad or Android device confirmed.

## Known gaps in the spike code
- Reality switch waits for the server (no client prediction); expect a delay when joined.
- Reconnect works only while the host keeps running; no host migration or dedicated server
  target yet. The reconnect key is not authentication.
- Join by IP from the console only; no invites or internet play.
- Touch controls, look direction and gamepad axes are unverified.

## What runs where
- **GitHub:** rule, layout and save tests on every pull request. "Unreal compile (Linux)"
  compiles, packages and runs the network test (`tools/net-test.sh`) on pull requests that
  touch `Game/`, or by hand from the Actions tab. It needs the `GHCR_TOKEN` secret.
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

### 27 December 2026: first compile
Unreal 5.9 Linux container, GitHub-hosted runner. Game target compiled and linked
(`Result: Succeeded`), Actions run 52080254192 on `main` at f1907df.

### 27 December 2026: packaged, 4-player network and save test
Actions run 52140546411, commit 412f6cd. Linux Development package, all processes on one
runner over loopback, no rendering. Passed:
- Host and three clients each saw four players.
- The server accepted the Echo-side and Waking-side actions from a client, and all four
  machines received the completion state.
- All followers walked the route to the tower top, including the Waking ramp.
- A fifth player was refused with "Session is full (4 players)." and never joined.
- A restarted host loaded the save, and a joining client received the saved progress.

Found: a refused player is dropped into a solo game with no on-screen message.

Not covered: Windows, Android, rendering, controls, separate machines, latency or packet
loss, reconnect, host leaving, performance.

### 27 December 2026: join messages, reconnect, host loss, lag
Pull request #7, commit f5424bf, same setup as above. All earlier checks passed again, plus:
- A refused player and a player whose host disappeared are given the reason (checked in the
  log; the on-screen text has not been seen, because nothing is rendered).
- With 100 ms added each way and 2% packet loss, four players finished the region. One run;
  the first reality switch took 267 ms from request to effect. (The second was recorded as
  934 ms; that figure was wrong, mostly the test bot's own one-second wait between requests.)
- A killed player rejoined a full session before timing out, replaced the dead connection
  and was restored to the same place in the Echo Realm.
- After the host was killed, the client timed out (20 s), recovered the session's progress
  into a local game, and its own save was not written.

Not covered: hosting again and others joining after host loss, a clean host exit, phones
being backgrounded, switching networks, separate machines.

### 28 December 2026: predicted reality switch
Pull request #8, commit ba1b7c9, same setup. All earlier checks passed again, plus:
- With 100 ms each way and 2% packet loss, both switches showed on the player's device in
  33 ms (the next frame at the test's 30 fps). Before: 267 ms for the first switch.
- The host applied both switches, and refused one that would have put a player in the lake;
  the player was switched back.
- Position corrections for the switching player: 4 in this run (while walking, not at a
  switch), 0 in the previous run. One run each.

Not covered: how the switch or a refusal looks and feels; how long other players take to see it.

### 29 December 2026: first rendered frames (software renderer)
Pull request #11, commit adb9953. The packed Linux download, unpacked and run on a GitHub
Ubuntu runner with Mesa 26.2.4 (llvmpipe, no graphics card). The four-player network and
save test passed from the same download.
- With `-sm5`, the game drew both the Waking view and the Echo Realm view: greybox level,
  placeholder player, status line. One screenshot of each was taken and looked at.
- Without it, the engine picked SM6 and crashed at start-up inside the software driver
  (read of address 0x60 in libvulkan_lvp.so). Not tested on a real graphics card.
- SM5 needs `r.Vulkan.AllowDynamicRendering=0` (Config/Linux): without it, an earlier run
  crashed at start-up.
- About 1.5 s per frame. This says nothing about performance on real hardware.

Not covered: a real graphics card, keyboard and mouse, a window a person is looking at,
Windows, Android, two separate machines. ES3.1 was not reached in this run.

### 30 December 2026: Android package attempt
Actions run 52725683635 (`android-apk.yml`, `dev-slim-5.9`). Failed before compiling:
"The Android platform is not supported from this engine distribution." No APK was made.
