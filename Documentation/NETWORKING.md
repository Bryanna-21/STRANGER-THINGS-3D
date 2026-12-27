# Cross-platform multiplayer (design)

The spike implements a small part of this over a local network. See `SPIKE_EVIDENCE.md`
for what has been run.

One to four players, co-op only. The same build protocol on every platform; clients
with different protocol versions are refused with a clear message.

## Authority
| State | Owner | Sent to clients |
|---|---|---|
| Movement | Client predicts, server corrects (Character Movement) | Engine movement replication |
| Player reality | Server | On change; part of predicted movement so a switch does not cause corrections |
| World flags, puzzle, mission | Server (`Game/Core/` rules) | Replicated state, not one-off events, so late joiners get it |
| Damage, health, enemies | Server | Replicated state; hit effects predicted locally |
| Look, sound, particles | Each client | Not sent |

Because each player has their own reality, **the server simulates both at once**:
per-reality collision channels, not level loading and unloading. Each client shows only
its own reality. Memory and CPU cost of holding both is a spike measurement, above all
for a phone that is hosting.

## Sessions and identity
- Game code talks to a small project interface for identity, lobby, invite and transport;
  platform services sit behind it.
- Candidate service: Epic Online Services (cross-platform lobbies and peer-to-peer
  relay). **Unverified:** its platform, account and console terms must be read before it
  is chosen. Epic labels the newer Online Services plugins Beta, so evaluate the older
  Online Subsystem too.
- Player identity is a project ID linked to platform sign-ins, so progression can follow
  the player. If accounts are created in the app, Apple requires in-app deletion.

## Hosting (owner decision needed)
Phones suspend backgrounded apps, which ends a session hosted on that phone, and Unreal
has no built-in host migration.

| Option | For | Against |
|---|---|---|
| Player-hosted, resume from checkpoint | No running cost | Host loss interrupts everyone |
| Dedicated servers | Stable on any device | Ongoing cost against a one-time price |

Approved for the spike only: player-hosted. The permanent choice is open; keep server code
free of player-host assumptions. For the spike: prefer a desktop or plugged-in host; save world
state at every change so any player can re-host. Revisit after test data.

## Progression
Proposed: campaign world state belongs to the host's save; character progress belongs to
each player. Saves are versioned and platform-neutral. Cross-progression is a goal;
whether one purchase covers several stores is a business decision and is not assumed.

## Testing
Every network milestone runs with added latency (100 to 200 ms), 2% packet loss, a
switch from Wi-Fi to mobile data, and backgrounding.
