import assert from 'node:assert/strict';
import { test } from 'node:test';
import { InputController } from '../src/engine/systems/inputController.ts';

const fakeWindow = new EventTarget();
Object.assign(globalThis, { window: fakeWindow });

const press = (code: string) =>
  fakeWindow.dispatchEvent(Object.assign(new Event('keydown'), { code }));

// React StrictMode runs effects as attach, dispose, attach on one instance.
test('keyboard input still works after dispose and re-attach', () => {
  const input = new InputController();
  input.attach();
  input.dispose();
  input.attach();
  press('KeyD');
  assert.equal(input.read().moveX, 1);
  input.dispose();
});
