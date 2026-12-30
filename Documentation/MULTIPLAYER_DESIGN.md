# Multiplayer design

> From the owner's "Story & Production Bible" for *The Hollow Current* (working title), received 30 December 2026. Describes intent, not what is built: see `GAP_REPORT.md`.

What the spike implements today is in `NETWORKING.md`.

## 16. Cooperative design

The game supports three experiences:

**Solo campaign**

One player controls a character with AI companions.

**Integrated campaign co-op**

Up to four players complete the main story together.

**Dedicated co-op operations**

Separate missions built around cooperative objectives, specialized encounters and replayability.

### Multiplayer requirements

- Cross-platform sessions.
- Invitations and joining.
- Character selection.
- Session recovery.
- Reconnection.
- Player synchronization.
- Shared mission progression.
- Individual player settings.
- Host migration or recovery.
- Server-authoritative gameplay architecture.

The initial player-hosted prototype is not the final networking architecture.

The system must be designed so future dedicated servers can be introduced without rebuilding the entire game.

Solo players must never be blocked from completing essential campaign content.
