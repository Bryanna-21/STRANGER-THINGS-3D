import assert from 'node:assert/strict';
import { beforeEach, test } from 'node:test';
import { useGameStore, UPGRADE_COST_XP } from '../src/store/gameStore.ts';

const state = () => useGameStore.getState();
const fresh = useGameStore.getState();

beforeEach(() => useGameStore.setState(fresh, true));

const collectAllClues = () => {
  while (state().cluesCollected < state().cluesRequired) state().collectClue();
};

test('boss cannot be finished until every clue is collected', () => {
  state().applyDamage('boss', 999);
  assert.equal(state().bossHealth, 15);
  assert.equal(state().level, 1);
});

test('finishing the boss with all clues advances the chapter and starts a new run', () => {
  const before = state().runId;
  collectAllClues();
  state().applyDamage('boss', 999);
  assert.equal(state().level, 2);
  assert.equal(state().cluesCollected, 0);
  assert.equal(state().runId, before + 1);
});

test('restarting a chapter starts a new run so clues respawn', () => {
  const before = state().runId;
  state().collectClue();
  state().selectChapter(1);
  assert.equal(state().runId, before + 1);
  assert.equal(state().cluesCollected, 0);
  state().resetMatch();
  assert.equal(state().runId, before + 2);
});

test('no damage is applied while paused', () => {
  state().setPaused(true);
  state().applyDamage('player', 40);
  state().applyDamage('boss', 40);
  assert.equal(state().playerHealth, 100);
  assert.equal(state().bossHealth, 100);
});

test('no damage is applied after the fight has ended', () => {
  state().applyDamage('player', 999);
  assert.equal(state().phase, 'defeat');
  collectAllClues();
  state().applyDamage('boss', 999);
  assert.equal(state().phase, 'defeat');
  assert.equal(state().level, 1);
});

test('upgrades cost XP and are refused without enough', () => {
  state().upgradeAbility('ward');
  assert.equal(state().wardRank, 1);
  useGameStore.setState({ xp: UPGRADE_COST_XP });
  state().upgradeAbility('ward');
  assert.equal(state().wardRank, 2);
  assert.equal(state().xp, 0);
});

test('progress saved under the old key is migrated to the versioned save', () => {
  const data = new Map([['stranger_things_3d_save_v1', JSON.stringify({ highestUnlockedLevel: 4, xp: 220 })]]);
  const localStorage = {
    getItem: (k: string) => data.get(k) ?? null,
    setItem: (k: string, v: string) => void data.set(k, v),
  };
  Object.assign(globalThis, { window: { localStorage } });
  try {
    state().resetMatch();
    assert.equal(state().highestUnlockedLevel, 4);
    assert.equal(state().xp, 220);
    state().collectClue();
    const saved = JSON.parse(data.get('prototype_campaign_save_v2')!);
    assert.equal(saved.version, 2);
    assert.equal(saved.xp, 270);
  } finally {
    delete (globalThis as { window?: unknown }).window;
  }
});
