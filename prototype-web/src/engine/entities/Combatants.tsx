import { useCallback, useEffect, useRef, useState, type MutableRefObject } from 'react';
import { useFrame } from '@react-three/fiber';
import {
  CapsuleCollider,
  interactionGroups,
  RigidBody,
  useRapier,
  type RapierRigidBody,
} from '@react-three/rapier';
import type { Group, Mesh } from 'three';
import type { InputController } from '../systems/inputController';
import type { LiveVec3 } from '../systems/CombatCamera';
import type { CombatAudio } from '../systems/combatAudio';
import { useGameStore } from '../../store/gameStore';
import { getMissionConfig } from '../../game/missions';
import { TelekinesisBolt } from './TelekinesisBolt';
import { BossBolt } from './BossBolt';
import { CharacterMesh } from './CharacterMesh';

interface CombatantsProps {
  input: InputController;
  playerPosRef: MutableRefObject<LiveVec3>;
  bossPosRef: MutableRefObject<LiveVec3>;
  shakeRef: MutableRefObject<number>;
  audio: CombatAudio;
}

interface ActiveBolt {
  id: number;
  startPos: [number, number, number];
  velocity: [number, number, number];
}

const PLAYER_PHASE_GROUPS = interactionGroups(2, [0, 3]);
const COMBAT_GROUPS = interactionGroups(3, [0, 1, 2, 3]);

const RIFT_ZONES: { x: number; z: number; radius: number }[] = [
  { x: 0, z: -12, radius: 11 },
  { x: -14, z: 8, radius: 11 },
  { x: 16, z: -8, radius: 11 },
  { x: 0, z: 18, radius: 11 },
];

const MOVE_SPEED = 9.5;
const LEAP_UP_SPEED = 10.5;
const LEAP_SURGE_SPEED = 14.0;
const PLAYER_BOLT_SPEED = 22;
const BOSS_BOLT_SPEED = 15.5;
const WARD_ACTIVE_THRESHOLD = 1.5;

export function Combatants({
  input,
  playerPosRef,
  bossPosRef,
  shakeRef,
  audio,
}: CombatantsProps) {
  const { world } = useRapier();

  const playerBodyRef = useRef<RapierRigidBody | null>(null);
  const bossBodyRef = useRef<RapierRigidBody | null>(null);
  const playerFacingRef = useRef<Group | null>(null);
  const bossFacingRef = useRef<Group | null>(null);
  const pulseMeshRef = useRef<Mesh | null>(null);
  const wardMeshRef = useRef<Mesh | null>(null);
  const riftRingRefs = useRef<(Mesh | null)[]>([]);
  const riftPulseTimersRef = useRef<number[]>(RIFT_ZONES.map(() => 0));

  const playerMovingRef = useRef(false);
  const playerCastingRef = useRef(false);
  const playerWardedRef = useRef(false);
  const bossMovingRef = useRef(true);
  const bossCastingRef = useRef(false);
  const bossWardedRef = useRef(false);

  const riftAlertedRef = useRef(false);
  const breachedRiftsRef = useRef<Set<number>>(new Set());
  const pulseTimerRef = useRef(0);
  const castAnimTimerRef = useRef(0);
  const leapCooldownRef = useRef(0);
  const bossFireTimerRef = useRef(1.4);
  const bossClockRef = useRef(0);
  const bossXRef = useRef(0);
  const bossZRef = useRef(-6);
  const nextBoltIdRef = useRef(1);

  const [playerBolts, setPlayerBolts] = useState<ActiveBolt[]>([]);
  const [bossBolts, setBossBolts] = useState<ActiveBolt[]>([]);

  const tickCooldowns = useGameStore((s) => s.tickCooldowns);
  const triggerCooldown = useGameStore((s) => s.triggerCooldown);
  const applyDamage = useGameStore((s) => s.applyDamage);
  const setPhase = useGameStore((s) => s.setPhase);

  // Each chapter start remounts this component (keyed by runId), so only the
  // position refs owned by the parent need resetting.
  useEffect(() => {
    Object.assign(playerPosRef.current, { x: 0, y: 1.2, z: 6 });
    Object.assign(bossPosRef.current, { x: 0, y: 1.2, z: -6 });
  }, [playerPosRef, bossPosRef]);

  const removePlayerBolt = useCallback((id: number) => {
    setPlayerBolts((prev) => prev.filter((b) => b.id !== id));
  }, []);

  const handlePlayerBoltHitBoss = useCallback(
    (id: number) => {
      const tkRank = useGameStore.getState().telekinesisRank;
      applyDamage('boss', 10 + (tkRank - 1) * 3);
      shakeRef.current = Math.max(shakeRef.current, 0.16);
      audio.play('hitEnemy');
      setPlayerBolts((prev) => prev.filter((b) => b.id !== id));
    },
    [applyDamage, shakeRef, audio]
  );

  const removeBossBolt = useCallback((id: number) => {
    setBossBolts((prev) => prev.filter((b) => b.id !== id));
  }, []);

  const handleBossBoltHitPlayer = useCallback(
    (id: number) => {
      const st = useGameStore.getState();
      const mission = getMissionConfig(st.level);
      const level1StalkerFactor = st.level === 1 && st.cluesCollected < st.cluesRequired ? 0.72 : 1.0;
      const wardActive = st.cooldowns.ward > WARD_ACTIVE_THRESHOLD;
      const wardMitigated = Math.max(1, 4 - st.wardRank);
      const rawDmg = (wardActive ? wardMitigated : 14) * mission.bossDamageScale * level1StalkerFactor;
      applyDamage('player', Math.max(1, Math.round(rawDmg)));
      shakeRef.current = Math.max(shakeRef.current, wardActive ? 0.08 : 0.32);
      audio.play('hitPlayer');
      setBossBolts((prev) => prev.filter((b) => b.id !== id));
    },
    [applyDamage, shakeRef, audio]
  );

  useFrame((_, delta) => {
    const dt = Math.min(delta, 0.05);
    const state = useGameStore.getState();

    if (state.isPaused || state.phase === 'victory' || state.phase === 'defeat') {
      playerMovingRef.current = false;
      playerCastingRef.current = false;
      return;
    }

    if (state.phase === 'engagement' && state.bossHealth <= 50) {
      setPhase('overdrive');
      audio.play('overdrive');
    }

    tickCooldowns(dt);
    if (leapCooldownRef.current > 0) {
      leapCooldownRef.current = Math.max(0, leapCooldownRef.current - dt);
    }

    const snap = input.read();
    const playerBody = playerBodyRef.current;
    const bossBody = bossBodyRef.current;

    const speedMag = Math.hypot(snap.moveX, snap.moveZ);
    playerMovingRef.current = speedMag > 0.08;

    if (playerBody) {
      const currentVel = playerBody.linvel();
      let vx = snap.moveX * MOVE_SPEED;
      let vz = snap.moveZ * MOVE_SPEED;
      let vy = currentVel.y;

      if (snap.leapPressed && leapCooldownRef.current <= 0) {
        leapCooldownRef.current = 0.85;
        castAnimTimerRef.current = 0.35;
        audio.play('telekinesis');
        vy = LEAP_UP_SPEED;

        const dirX =
          speedMag > 0.08 ? snap.moveX / speedMag : Math.sin(playerFacingRef.current?.rotation.y ?? 0);
        const dirZ =
          speedMag > 0.08 ? snap.moveZ / speedMag : Math.cos(playerFacingRef.current?.rotation.y ?? 0);
        vx = dirX * LEAP_SURGE_SPEED;
        vz = dirZ * LEAP_SURGE_SPEED;
      }

      const livePos = playerBody.translation();
      const clampedX = Math.max(-76, Math.min(76, livePos.x));
      const clampedZ = Math.max(-76, Math.min(76, livePos.z));
      let nextY = livePos.y;

      if (nextY < 1.15 && vy < 0) {
        nextY = 1.15;
        vy = 0;
        playerBody.setTranslation({ x: clampedX, y: nextY, z: clampedZ }, true);
      } else if (clampedX !== livePos.x || clampedZ !== livePos.z) {
        playerBody.setTranslation({ x: clampedX, y: nextY, z: clampedZ }, true);
      }

      playerBody.setLinvel({ x: vx, y: vy, z: vz }, true);
      playerPosRef.current.x = clampedX;
      playerPosRef.current.y = nextY;
      playerPosRef.current.z = clampedZ;

      for (let i = 0; i < RIFT_ZONES.length; i++) {
        if (breachedRiftsRef.current.has(i)) continue;
        const rz = RIFT_ZONES[i];
        const dRift = Math.hypot(clampedX - rz.x, clampedZ - rz.z);
        if (dRift <= rz.radius) {
          breachedRiftsRef.current.add(i);
          riftAlertedRef.current = true;
          riftPulseTimersRef.current[i] = 1.4;
          shakeRef.current = Math.max(shakeRef.current, 0.24);
          audio.play('pulse');
          bossFireTimerRef.current = Math.min(bossFireTimerRef.current, 0.35);
        }
      }
    }

    for (let i = 0; i < RIFT_ZONES.length; i++) {
      const ring = riftRingRefs.current[i];
      if (!ring) continue;
      const timer = riftPulseTimersRef.current[i];
      if (timer > 0) {
        const nextTimer = Math.max(0, timer - dt);
        riftPulseTimersRef.current[i] = nextTimer;
        const progress = 1 - nextTimer / 1.4;
        const ringScale = 1 + progress * 6.5;
        ring.visible = true;
        ring.scale.set(ringScale, ringScale, 1);
      } else if (breachedRiftsRef.current.has(i)) {
        const idlePulse = 1 + Math.sin(performance.now() * 0.005 + i) * 0.25;
        ring.visible = true;
        ring.scale.set(idlePulse, idlePulse, 1);
      } else {
        ring.visible = false;
      }
    }

    if (playerFacingRef.current && playerMovingRef.current) {
      playerFacingRef.current.rotation.y = Math.atan2(snap.moveX, snap.moveZ);
    }

    if (snap.telekinesisPressed && state.cooldowns.telekinesis <= 0 && playerBody && bossBody) {
      triggerCooldown('telekinesis', 0.95);
      castAnimTimerRef.current = 0.35;
      audio.play('telekinesis');
      const jPos = playerBody.translation();
      const hPos = bossBody.translation();
      const dx = hPos.x - jPos.x;
      const dy = hPos.y - jPos.y;
      const dz = hPos.z - jPos.z;
      const dist = Math.hypot(dx, dy, dz) || 1;

      if (playerFacingRef.current) {
        playerFacingRef.current.rotation.y = Math.atan2(dx, dz);
      }

      const boltId = nextBoltIdRef.current++;
      setPlayerBolts((prev) => [
        ...prev.slice(-7),
        {
          id: boltId,
          startPos: [jPos.x + (dx / dist) * 0.9, jPos.y + 0.2, jPos.z + (dz / dist) * 0.9],
          velocity: [
            (dx / dist) * PLAYER_BOLT_SPEED,
            (dy / dist) * PLAYER_BOLT_SPEED,
            (dz / dist) * PLAYER_BOLT_SPEED,
          ],
        },
      ]);
    }

    if (snap.pulsePressed && state.cooldowns.pulse <= 0 && playerBody) {
      triggerCooldown('pulse', 3.0);
      pulseTimerRef.current = 0.35;
      castAnimTimerRef.current = 0.35;
      audio.play('pulse');
      const jPos = playerBody.translation();

      if (bossBody) {
        const hPos = bossBody.translation();
        if (Math.hypot(hPos.x - jPos.x, hPos.z - jPos.z) <= 9.5) {
          applyDamage('boss', 14);
          shakeRef.current = Math.max(shakeRef.current, 0.22);
          audio.play('hitEnemy');
        }
      }

      world.forEachRigidBody((body) => {
        if (!body.isDynamic()) return;
        const bPos = body.translation();
        const dx = bPos.x - jPos.x;
        const dz = bPos.z - jPos.z;
        const dist = Math.hypot(dx, dz);
        if (dist > 0.2 && dist <= 9.5) {
          const force = ((9.5 - dist) / 9.5) * 20;
          body.applyImpulse({ x: (dx / dist) * force, y: 4.0, z: (dz / dist) * force }, true);
        }
      });
    }

    if (snap.wardPressed && state.cooldowns.ward <= 0) {
      triggerCooldown('ward', 4.0);
      audio.play('ward');
    }

    if (castAnimTimerRef.current > 0) {
      castAnimTimerRef.current = Math.max(0, castAnimTimerRef.current - dt);
    }
    playerCastingRef.current = castAnimTimerRef.current > 0;
    playerWardedRef.current = state.cooldowns.ward > WARD_ACTIVE_THRESHOLD;

    if (pulseMeshRef.current) {
      if (pulseTimerRef.current > 0) {
        pulseTimerRef.current = Math.max(0, pulseTimerRef.current - dt);
        const progress = 1 - pulseTimerRef.current / 0.35;
        const scale = 1 + progress * 6.5;
        pulseMeshRef.current.visible = true;
        pulseMeshRef.current.scale.set(scale, 1, scale);
      } else {
        pulseMeshRef.current.visible = false;
      }
    }

    if (wardMeshRef.current) {
      wardMeshRef.current.visible = playerWardedRef.current;
    }

    if (bossBody && playerBody) {
      const isOverdrive = state.phase === 'overdrive' || state.otherSide;
      const levelScale = 1 + (state.level - 1) * 0.16;
      const activePursuit = isOverdrive || riftAlertedRef.current;
      bossClockRef.current += dt * (activePursuit ? 2.4 : 1.1);
      bossMovingRef.current = true;

      const jPos = playerBody.translation();
      const hPos = bossBody.translation();
      const toPlayerX = jPos.x - bossXRef.current;
      const toPlayerZ = jPos.z - bossZRef.current;
      const distToPlayer = Math.hypot(toPlayerX, toPlayerZ) || 1;
      const dirX = toPlayerX / distToPlayer;
      const dirZ = toPlayerZ / distToPlayer;
      const strafeX = -dirZ;
      const strafeZ = dirX;

      let pursuitSpeed = 0;
      if (activePursuit) {
        if (distToPlayer > 12) {
          pursuitSpeed = (isOverdrive ? 7.8 : 6.0) * levelScale;
        } else if (distToPlayer < 5.5) {
          pursuitSpeed = -(isOverdrive ? 5.2 : 3.6);
        }
      }

      const strafeSpeed =
        Math.sin(bossClockRef.current * 1.4) * (activePursuit ? (isOverdrive ? 6.0 : 4.2) : 2.2);
      const nextX = Math.max(
        -72,
        Math.min(72, bossXRef.current + (dirX * pursuitSpeed + strafeX * strafeSpeed) * dt)
      );
      const nextZ = Math.max(
        -72,
        Math.min(72, bossZRef.current + (dirZ * pursuitSpeed + strafeZ * strafeSpeed) * dt)
      );

      bossXRef.current = nextX;
      bossZRef.current = nextZ;
      bossPosRef.current.x = nextX;
      bossPosRef.current.y = hPos.y;
      bossPosRef.current.z = nextZ;
      bossBody.setNextKinematicTranslation({ x: nextX, y: hPos.y, z: nextZ });

      if (bossFacingRef.current) {
        bossFacingRef.current.rotation.y = Math.atan2(jPos.x - nextX, jPos.z - nextZ);
      }

      bossFireTimerRef.current -= dt;
      bossCastingRef.current = bossFireTimerRef.current < 0.25;

      const fireRange = activePursuit ? 48 : 18;
      if (bossFireTimerRef.current <= 0 && distToPlayer < fireRange) {
        bossFireTimerRef.current = Math.max(0.55, (isOverdrive ? 0.9 : activePursuit ? 1.35 : 2.1) / levelScale);
        const dx = jPos.x - nextX;
        const dy = jPos.y - hPos.y;
        const dz = jPos.z - nextZ;
        const dist = Math.hypot(dx, dy, dz) || 1;
        const speed = isOverdrive ? BOSS_BOLT_SPEED * 1.25 : BOSS_BOLT_SPEED;

        const boltId = nextBoltIdRef.current++;
        setBossBolts((prev) => [
          ...prev.slice(-7),
          {
            id: boltId,
            startPos: [nextX + (dx / dist) * 1.0, hPos.y + 0.25, nextZ + (dz / dist) * 1.0],
            velocity: [(dx / dist) * speed, (dy / dist) * speed, (dz / dist) * speed],
          },
        ]);
      }
    }
  });

  return (
    <group name="combatants">
      {RIFT_ZONES.map((rz, idx) => (
        <mesh
          key={`rift-ring-${idx}`}
          ref={(el) => {
            riftRingRefs.current[idx] = el;
          }}
          position={[rz.x, 0.08, rz.z]}
          rotation={[-Math.PI / 2, 0, 0]}
          visible={false}
        >
          <ringGeometry args={[1.1, 1.45, 32]} />
          <meshBasicMaterial color="#ff2a55" transparent opacity={0.78} side={2} />
        </mesh>
      ))}

      <RigidBody
        ref={playerBodyRef}
        name="player"
        position={[0, 1.2, 6]}
        enabledRotations={[false, false, false]}
        linearDamping={2}
      >
        <CapsuleCollider args={[0.6, 0.4]} collisionGroups={PLAYER_PHASE_GROUPS} />
        <group ref={playerFacingRef}>
          <CharacterMesh
            variant="player"
            isMovingRef={playerMovingRef}
            isCastingRef={playerCastingRef}
            isWardedRef={playerWardedRef}
          />
        </group>

        <mesh ref={pulseMeshRef} position={[0, -0.7, 0]} visible={false}>
          <ringGeometry args={[0.8, 1.05, 32]} />
          <meshBasicMaterial color="#ff758f" transparent opacity={0.7} side={2} />
        </mesh>

        <mesh ref={wardMeshRef} visible={false}>
          <sphereGeometry args={[1.25, 24, 24]} />
          <meshBasicMaterial color="#4cc9f0" wireframe transparent opacity={0.35} />
        </mesh>
      </RigidBody>

      <RigidBody
        ref={bossBodyRef}
        name="boss"
        type="kinematicPosition"
        position={[0, 1.2, -6]}
        enabledRotations={[false, false, false]}
      >
        <CapsuleCollider args={[0.65, 0.45]} collisionGroups={COMBAT_GROUPS} />
        <group ref={bossFacingRef}>
          <CharacterMesh
            variant="boss"
            isMovingRef={bossMovingRef}
            isCastingRef={bossCastingRef}
            isWardedRef={bossWardedRef}
          />
        </group>
      </RigidBody>

      {playerBolts.map((bolt) => (
        <TelekinesisBolt
          key={bolt.id}
          id={bolt.id}
          startPos={bolt.startPos}
          velocity={bolt.velocity}
          onHitBoss={handlePlayerBoltHitBoss}
          onExpire={removePlayerBolt}
        />
      ))}

      {bossBolts.map((bolt) => (
        <BossBolt
          key={bolt.id}
          id={bolt.id}
          startPos={bolt.startPos}
          velocity={bolt.velocity}
          onHitPlayer={handleBossBoltHitPlayer}
          onExpire={removeBossBolt}
        />
      ))}
    </group>
  );
}
