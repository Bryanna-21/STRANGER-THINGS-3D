# Roadmap

Ordered by priority. No dates: they depend on time, funding and hardware not yet known.

## 0. Cleanup (this pull request)
Done when: CI is green on the pull request and the owner approves the merge.

## 1. Unblock (owner)
- Link GitHub so the branch can be pushed; decide repository visibility.
- Report the development PC (CPU, GPU, RAM, free disk), and whether Unreal Engine 5
  and Visual Studio are installed.

Done when: the answers are recorded in `DECISIONS.md`.

## 2. Unreal foundation (first implementation milestone)
- `Game/` C++ project on a pinned UE5 version.
- Third-person character and camera with Enhanced Input, keyboard/mouse and gamepad.

Done when: a clean clone compiles; a packaged Windows Development build launches; the
character moves with both input types; build log and a capture are attached.

## 3. Dual Reality proof, networked from the start
Greybox room, one puzzle that cannot be solved by changing colours: an action in one
reality changes a route in the other.

Done when: solvable alone; solvable by 2 players on a listen server with identical
state on both; a late joiner sees the current state; 3 people who have not seen it
can solve it, and their confusion points are recorded.

## 4. Original world and story foundation
Story, world and art bibles; name checks. Runs alongside 2 and 3.

Done when: the owner approves a premise, lead characters and one mission outline.

## 5. Vertical slice
One mission with original character, enemy, environment, audio and the Dual Reality
mechanic.

Done when: playable start to finish; tested with 1, 2 and 4 players including
disconnects; frame time measured on a named target PC; every asset in the provenance
register.

## Later
Core production, content, alpha, beta and release follow the handoff milestones and
are scoped only after the slice.

## Main risks
Scope against self-funding; residual franchise similarity; no Unreal build machine in
CI; multiplayer retrofits if authority is deferred; large-asset storage cost.
