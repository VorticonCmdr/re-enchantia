import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { library, types } from '../src/library.js'
import { unpack } from '../src/rnc.js'
import { midi, wav, spriteSheet, synth } from '../src/media.js'
import { samples, score, sprites } from '../src/formats.js'

test('PCM extraction and WAV headers account for odd padding', async () => {
  const [clip] = samples(Uint8Array.of(2, 0, 3, 0, 128, 255, 1))
  assert.deepEqual([...clip], [128, 255, 1])
  const data = new DataView(await wav(clip, 8000).arrayBuffer())
  assert.equal(data.getUint32(24, true), 8000)
  assert.equal(data.getUint32(40, true), 3)
  assert.equal(data.byteLength, 48)
  assert.equal(data.getUint8(46), 1)
})

test('running status and overflow clocks survive MIDI conversion', async () => {
  const track = score(Uint8Array.of(0, 0x91, 60, 90, 248, 20, 60, 0, 0, 249, 255, 0, 0))
  assert.equal(track.notes[0].end, 260)
  const data = Buffer.from(await midi(track, 120).arrayBuffer())
  assert.equal(data.toString('ascii', 0, 4), 'MThd')
  assert.equal(data.readUInt32BE(18), data.length - 22)
  assert.ok(data.includes(Buffer.from([0x82, 4, 0x91, 60, 0])))
  assert.ok(synth(track, 120).pcm.some((n) => n > 0))
})

test('sprite planes decode in screen order and preserve transparency', () => {
  const data = new Uint8Array(48)
  data[0] = 1
  data.set([4, 0, 1, 0, 9, 0, 6, 0, 3, 0, 1, 23, 0, 1, 24, 0, 1, 25, 0, 0], 16)
  const [frame] = sprites(data)
  assert.deepEqual([...frame.pixels], [23, 24, 25, 0])
  assert.equal(spriteSheet([frame, frame]).pixels.filter(Boolean).length, 6)
})

const dir = 'game/DATA'
test('original Enchantia DOS corpus', { skip: !existsSync(dir) }, async (t) => {
  const raw = new Map(
    readdirSync(dir)
      .filter((n) => !n.startsWith('.'))
      .map((n) => [n, new Uint8Array(readFileSync(dir + '/' + n))]),
  )
  if (existsSync('game/CURSE.EXE')) raw.set('CURSE.EXE', new Uint8Array(readFileSync('game/CURSE.EXE')))
  const assets = library(raw)
  const byType = (type) => assets.filter((a) => a.type === type)
  const get = (name) => assets.find((a) => a.name === name)
  assert.deepEqual(
    assets.filter((a) => a.error).map((a) => [a.name, a.error]),
    [],
  )
  assert.deepEqual(
    types.map((type) => byType(type).length),
    [56, 57, 29, 19, 6, 19, 5, 1],
  )
  await t.test('all graphics decode to native sizes', () => {
    assert.equal(
      byType('Maps').reduce((n, a) => n + a.frames[0].width / 32, 0),
      737,
    )
    const banks = byType('Sprites').concat(byType('Characters'))
    assert.equal(banks.flatMap((a) => a.frames).length, 2695)
    for (const a of assets.filter((a) => a.frames)) {
      assert.equal(a.palette.length, 768)
      for (const f of a.frames) assert.equal(f.pixels.length, f.width * f.height)
    }
    const damaged = raw.get('TITLE.DAT').slice()
    damaged[50] ^= 1
    assert.throws(() => unpack(damaged), /RNC/)
  })
  await t.test('room relationships, records and repeated columns', () => {
    const rooms = get('BOXDET.DAT').rooms
    assert.equal(rooms.length, 79)
    assert.equal(rooms.flatMap((r) => r.boxes).length, 2411)
    assert.equal(rooms[68].scene, 'CASTLENT')
    assert.ok(get('CASTLENT.MAP').related.has('FINAL.SFX'))
    const corridor = get('CORRIDOR.MAP')
    assert.equal(corridor.frames[0].width, 672)
    if (raw.has('CURSE.EXE')) {
      assert.equal(corridor.layouts[1].width, 1216)
      assert.equal(get('EDGE.MAP').layouts[30].width, 2144)
      assert.equal(get('SHAFT.MAP').layouts[12].width, 320)
    }
  })
  await t.test('all samples and timed sequences', () => {
    assert.equal(byType('Sound effects').flatMap((a) => a.clips).length, 109)
    assert.equal(byType('Music').flatMap((a) => a.music.notes).length, 6304)
    for (const a of byType('Music')) {
      assert.equal(a.music.ticks % 480, 0)
      assert.ok(a.music.notes.every((n) => n.end >= n.tick && n.end <= a.music.ticks))
    }
  })
})
