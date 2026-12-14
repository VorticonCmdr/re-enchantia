import { test } from 'node:test'
import assert from 'node:assert/strict'
import { readFile, readdir } from 'node:fs/promises'
import { createRuntime } from '../../web/runtime.js'
import { checkpoints, matches, highlightedColumn, playRoute } from './route.mjs'

const files = new Map()
for (const name of await readdir('game/DATA')) {
  if (!name.startsWith('.')) files.set(name, await readFile('game/DATA/' + name))
}
files.set('CURSE.EXE', await readFile('game/CURSE.EXE'))
const wasm = await readFile('web/engine.wasm')

// Match the RGB565 precision and pixel doubling in the DOSBox capture.
function referenceFrame(game) {
  const source = game.frame()
  const pixels = Buffer.alloc(640 * 400 * 3)
  for (let y = 0, i = 0; y < 400; y++) {
    for (let x = 0; x < 640; x++) {
      const p = ((y >> 1) * 320 + (x >> 1)) * 4
      pixels[i++] = source[p] & 248
      pixels[i++] = source[p + 1] & 252
      pixels[i++] = source[p + 2] & 248
    }
  }
  return { pixels, width: 640, height: 400, channels: 3 }
}

test('original DOSBox puzzle route, audio and restore in WASM', async () => {
  const game = await createRuntime(wasm, files)
  const keys = { Back: 1, Select: 28, Keyboard: 37, Mouse: 50, A: 30, Right: 77, Left: 75, Up: 72 }
  let ticks = 0,
    signal = 0,
    checkpoint
  function advance(n) {
    for (let i = 0; i < n; i++) {
      game.tick()
      ticks++
      for (const sample of game.samples()) if (Math.abs(sample) > 0.0001) signal++
    }
  }
  function sleep(ms) {
    advance(Math.round(ms * 0.07))
  }
  function press(key, hold = 100, settle = 120) {
    game.key(keys[key], true)
    sleep(hold)
    game.key(keys[key], false)
    sleep(settle)
  }
  function see(label, timeout = 12000) {
    const limit = ticks + timeout * 0.07
    while (!matches(referenceFrame(game), checkpoints[label])) {
      assert(ticks < limit, 'Missing ' + label + ' at tick ' + ticks)
      advance(4)
    }
    if (label === 'cell') checkpoint = game.snapshot()
    console.log('PASS', label, ticks)
  }
  function choose(column) {
    for (let i = 0; i < 36; i++) {
      const active = highlightedColumn(referenceFrame(game))
      if (active === column) return press('Select', 100, 850)
      if (active == null) advance(4)
      else press(active < column ? 'Right' : 'Left')
    }
    assert.fail('Cannot select column ' + column + ' at ' + ticks)
  }
  function dungeon() {
    assert(signal >= 256, 'intro audio')
    signal = 0
  }
  await playRoute({ see, press, choose, sleep, dungeon })
  assert(signal >= 256, 'dungeon audio')
  assert.notEqual(game.room, 0)
  assert.throws(() => game.restore(new Uint8Array(2)), /damaged/)
  game.restore(checkpoint)
  assert.equal(game.room, 0)
  assert(matches(referenceFrame(game), checkpoints.cell))
  advance(35)
  press('Back')
  see('action-bar')
  choose(7) // Disk
  choose(1) // Save
  press('Select')
  assert(game.naming)
  press('A')
  press('Select')
  const slot = game.takeSave()
  assert.equal(slot[0], 1)
  assert.equal(slot[1], 65)
  assert(!game.naming)
  game.boot()
  see('core-logo')
  press('Back')
  see('title')
  press('Back')
  advance(40)
  press('Select')
  see('cell', 3000)
  advance(40)
  press('Mouse')
  assert(game.mouse)
  game.pointer(149, 48, 2)
  advance(12)
  game.pointer(149, 48, 0)
  see('action-bar')
})
