export type MissionArchetype =
  | 'investigation'
  | 'tracking'
  | 'infiltration'
  | 'underground'
  | 'alternate_realm'
  | 'psychic_domain'
  | 'final_breach';

export interface MissionConfig {
  level: number;
  codeName: string;
  title: string;
  location: string;
  bossName: string;
  archetype: MissionArchetype;
  cluesRequired: number;
  unlockAbilityLabel: string;
  briefing: string;
  bossDamageScale: number;
  bossSpeedScale: number;
}

export const CAMPAIGN_MISSIONS: Record<number, MissionConfig> = {
  1: {
    level: 1,
    codeName: 'CH-01',
    title: 'THE DISAPPEARANCE',
    location: 'Residential District',
    bossName: 'THREAT 1',
    archetype: 'investigation',
    cluesRequired: 2,
    unlockAbilityLabel: 'Telekinetic Surge & Rift Sense',
    briefing: 'Investigate disturbances, trace energy anomalies, and confront the threat.',
    bossDamageScale: 0.85,
    bossSpeedScale: 0.95,
  },
  2: {
    level: 2,
    codeName: 'CH-02',
    title: 'THE FOREST',
    location: 'Woods & Outskirts',
    bossName: 'THREAT 2',
    archetype: 'tracking',
    cluesRequired: 2,
    unlockAbilityLabel: 'Ambush Ward & Pursuit Evasion',
    briefing: 'Track signal distortion through the tree line and hunt down The Forest Stalker.',
    bossDamageScale: 1.0,
    bossSpeedScale: 1.12,
  },
  3: {
    level: 3,
    codeName: 'CH-03',
    title: 'THE FACILITY',
    location: 'Research Sector',
    bossName: 'THREAT 3',
    archetype: 'infiltration',
    cluesRequired: 3,
    unlockAbilityLabel: 'Overcharged Pulse',
    briefing: 'Recover breach logs around the perimeter and subdue the threat.',
    bossDamageScale: 1.12,
    bossSpeedScale: 1.2,
  },
  4: {
    level: 4,
    codeName: 'CH-04',
    title: 'THE UNDERGROUND',
    location: 'Subterranean Root Network',
    bossName: 'THREAT 4',
    archetype: 'underground',
    cluesRequired: 3,
    unlockAbilityLabel: 'Root-Shock Resilience',
    briefing: 'Navigate the infected fissures and sever The Root Guardian.',
    bossDamageScale: 1.22,
    bossSpeedScale: 1.28,
  },
  5: {
    level: 5,
    codeName: 'CH-05',
    title: 'THE OTHER SIDE',
    location: 'The Other Side',
    bossName: 'THREAT 5',
    archetype: 'alternate_realm',
    cluesRequired: 3,
    unlockAbilityLabel: 'Void Rift Mastery',
    briefing: 'Survive the corrupted town on the Other Side and hunt the threat.',
    bossDamageScale: 1.32,
    bossSpeedScale: 1.36,
  },
  6: {
    level: 6,
    codeName: 'CH-06',
    title: 'THE MIND',
    location: 'Psychic Nexus',
    bossName: 'THREAT 6',
    archetype: 'psychic_domain',
    cluesRequired: 4,
    unlockAbilityLabel: 'Mind-Break Resonance',
    briefing: 'Shatter the control anchors and confront the threat.',
    bossDamageScale: 1.42,
    bossSpeedScale: 1.44,
  },
  7: {
    level: 7,
    codeName: 'CH-07',
    title: 'THE FINAL BREACH',
    location: 'Convergence',
    bossName: 'THREAT 7',
    archetype: 'final_breach',
    cluesRequired: 4,
    unlockAbilityLabel: 'Breach Seal',
    briefing: 'Close the breach and defeat the final threat.',
    bossDamageScale: 1.55,
    bossSpeedScale: 1.52,
  },
};

export function getMissionConfig(level: number): MissionConfig {
  return CAMPAIGN_MISSIONS[level] ?? CAMPAIGN_MISSIONS[1];
}
