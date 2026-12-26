# First region (proposed)

Lakeshore outpost, forest trail and watchtower. It uses two of the references, needs no
vehicles or storefront interiors, and has a natural boundary. If the development PC
cannot hold a forest and water, the Underground corridor is the lighter fallback.

```
 Cabin / Shore ---- Lakebed ---- Sluice house
                       |
                   Tower base ---- Tower top (goal)
```

## Puzzle (rules implemented in `Game/Core/`, not yet in Unreal)
1. In Waking the lake blocks the way. Shift to the Echo Realm: the bed is dry.
2. Cross to the sluice house and cut the roots holding the wheel.
3. Shift to Waking and turn the wheel. The Waking lake drains; the Echo bed floods.
4. Cross the drained bed to the tower and climb. In Echo a root wall blocks this way,
   and the Echo tower has fallen.

Co-op: the flags are shared and each player has their own reality. The wheel refuses to
turn while anyone stands on the Echo lakebed. The tests search every reachable one- and
two-player state and find no soft-lock. Three and four players are not searched.

## Assets needed
Cabin, dock, sluice house and wheel, watchtower (intact and fallen), conifers,
undergrowth, roots, rocks, lake water, wet and dry ground materials, sky for each
reality, ambient audio. Each needs a source and licence before it enters the project;
purchases need owner approval.
