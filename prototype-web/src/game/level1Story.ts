export type Level1BeatId =
  | 'strange_night'
  | 'disappearance'
  | 'something_in_woods'
  | 'first_encounter'
  | 'the_signal';

export interface Level1MissionBeat {
  id: Level1BeatId;
  stepNumber: number;
  title: string;
  zoneLabel: string;
  speaker: string;
  transmission: string;
  objectiveText: string;
}

export const LEVEL_1_BEATS: Level1MissionBeat[] = [
  {
    id: 'strange_night',
    stepNumber: 1,
    title: 'THE STRANGE NIGHT',
    zoneLabel: 'Residential Streets',
    speaker: 'RADIO RELAY',
    transmission: 'Static breaking over 1480 kHz... streetlamps flickered twice before the hum started.',
    objectiveText: 'Search the town for anomalous energy clues or engage the threat.',
  },
  {
    id: 'disappearance',
    stepNumber: 2,
    title: 'THE DISAPPEARANCE',
    zoneLabel: 'Streets & Outskirts',
    speaker: 'LOCAL INVESTIGATOR',
    transmission: 'A resident vanished near the tree line and power tripped. Watch your step out there.',
    objectiveText: 'Recover remaining signal clues to expose the creature’s weakness.',
  },
  {
    id: 'something_in_woods',
    stepNumber: 3,
    title: 'SOMETHING IN THE WOODS',
    zoneLabel: 'Forest Edge & Rift Line',
    speaker: 'UNKNOWN VOICE',
    transmission: 'Something crossed from the other side. It hears every pulse you throw.',
    objectiveText: 'Clues secured. Strike the threat to sever the signal.',
  },
  {
    id: 'first_encounter',
    stepNumber: 4,
    title: 'THE FIRST ENCOUNTER',
    zoneLabel: 'Rift Threshold',
    speaker: 'PLAYER',
    transmission: 'Hold the ward steady and push back—the barrier is thin here.',
    objectiveText: 'Defeat the threat to trace the source signal.',
  },
  {
    id: 'the_signal',
    stepNumber: 5,
    title: 'THE SIGNAL',
    zoneLabel: 'Other Side Echo',
    speaker: 'SYSTEM LOG',
    transmission: 'Signal locked beneath the town—the distortion is only beginning.',
    objectiveText: 'Advance to Chapter 2: The Forest.',
  },
];

export function resolveLevel1Beat(params: {
  level: number;
  cluesCollected: number;
  cluesRequired: number;
  bossHealth: number;
  phase: string;
}): Level1MissionBeat | null {
  if (params.level !== 1) return null;
  if (params.phase === 'victory' || params.bossHealth <= 0) {
    return LEVEL_1_BEATS[4];
  }
  if (params.cluesCollected >= params.cluesRequired) {
    return params.bossHealth < 75 ? LEVEL_1_BEATS[3] : LEVEL_1_BEATS[2];
  }
  if (params.cluesCollected > 0) {
    return LEVEL_1_BEATS[1];
  }
  return LEVEL_1_BEATS[0];
}
