# Technical risk register

| ID | Risk | Likelihood | Impact | Response |
|---|---|---|---|---|
| R1 | Photoreal look cannot be held on the mobile renderer | High | High | Author for mobile first; spike S6; review tier screenshots |
| R2 | No art budget or artist; photoreal assets unavailable | High | High | Owner sets budget; licensed assets with mobile rights and LODs |
| R3 | Full campaign exceeds mobile size limits | High | High | Size budget from the slice; compression and packaging first, downloads if needed |
| R4 | No build machines or test devices (Mac, iPhone, Android, dev PC) | Unknown | Blocks spike | Owner reports hardware |
| R5 | Mobile host suspended ends co-op | High | High | Checkpoint and re-host; reconsider dedicated servers |
| R6 | Holding both realities costs too much memory on low phones | Medium | High | Measure in S3; share meshes; stream by area |
| R7 | Lighting approach fails with runtime reality switching | Medium | High | Compare in S6 before content production |
| R8 | Unreal 5.9 is weeks old | Medium | Medium | Pin a patch; 5.8 fallback; no mid-milestone upgrades |
| R9 | Store target-API rules move ahead of engine defaults (5.9 defaults to target SDK 34; Epic's Android page cites a Play requirement of 35) | High | Medium | Set and verify target SDK before any upload |
| R10 | Cross-play blocked by platform policy | Medium | High | Verify terms before promising |
| R11 | Touch controls make combat or puzzles harder | Medium | High | Same rules; adapt controls; playtest on phones |
| R12 | Console access not granted | Unknown | Medium | Keep services behind interfaces; apply later |
| R13 | Scope far exceeds a self-funded team | High | High | One small slice before any expansion |
| R14 | Setting still resembles an existing franchise | Medium | High | Original story work; IP review |
| R15 | Public repository exposes design and risk notes | Certain | Medium | Owner decides on visibility |
| R16 | Dev PC (integrated graphics; RAM, disk unknown) is below Epic's recommended 32 GB RAM and 8 GB graphics memory | High | High | Run the PC check; keep the spike minimal; low editor settings |
| R17 | Spike has compiled and run only on Linux, headless | Certain | Medium | Build and play on the dev PC; keep the CI network test passing |
