import { unpack } from './rnc.js'
import { mapImage, sprites, samples, regions, score, roomLayout } from './formats.js'

// Room references in CURSE.EXE, including alternate box sets for the same map.
const roomNames = `DUNGEON CORRIDOR DROP LAKEBED CAVECOR CAVECOR CAVECOR CAVECOR
POOL WELL CAVERBMI SEESAW SHAFT CAVE CAVE COUNTRY1 COUNTRY2 XROADS SORCERY ROGUE
GYPSY DRAGON MAGE DERELICT BENN CHANGE SALLY DERELICT INNSIDE FRANKS EDGE WISE
DINO CELESTE REMOTE POST HOLD GHETTO CLOUD ELECTRO SNOWAST1 SNOWAST2 SNOWAST3
SNOWAST4 ICELAKE ICEPAL ICEROOM ICECORR ICECORR ICECORR ICEROOM ICEROOM ICEROOM
ICEROOM ICEROOM ICEROOM ICEROOM ICEQUEEN ICEROOM ICEROOM ICEROOM ICEROOM ICEROOM
ICEGUARD GRAVE GRAVEYD1 COPSE GATE CASTLENT CASTHALL STUDY LIBRARY FINAL BASEBAT
DUNGEON DUNGEON DUNGEON GRAVEYD2 GRAVEYD`.split(/\s+/)
const soundBanks = `DUNGEON DUNGEON DUNGEON LAKEBED CAVES CAVES CAVES CAVES POOL
CAVES CAVES CAVES CAVES CAVES CAVES ${'TOWN '.repeat(15)}EDGE EDGE DINO CELESTE DINO
POST CELESTE DINO POST CELESTE SNOWAST1 SNOWAST2 SNOWAST3 SNOWAST4 ICELAKE ICELAKE
${'ICEPAL '.repeat(18)}- GRAVEYD FINAL FINAL FINAL FINAL FINAL FINAL FINAL ENDGAME
- - - GRAVEYD`.split(/\s+/)
const spriteNames = { SNOWAST1: 'SNOWAST3', GRAVEYD1: 'GRAVEYD', GRAVEYD2: 'GRAVEYD', BASEBAT: 'OUTRO' }

// Rates derived from the first Sound Blaster time constant for each sample.
// Additional cues can use the same sample with different pitches.
const rates = {
  POOL: [, 4000],
  CAVES: [, 6024, , , , 23256],
  TOWN: [, , , 4000, 6024, , 6024, 6024],
  EDGE: [, , 6024],
  POST: [, 4000, , 4000, 23256],
  CELESTE: [, 6024, 6024, , 4000],
  DINO: [, 4000],
  GRAVEYD: [, 4000, 4000, 6024, 4000],
  FINAL: [, 4000, , 4000, , 6024],
  SNOWAST4: [, , , 4000],
  ICELAKE: [, , 4000, , 7042],
  ICEPAL: [, 4000, 12048],
}

const titles = {
  CASTLENT: 'Castle Entrance',
  CASTHALL: 'Castle Hall',
  COPSE: 'Enchanted Forest',
  ICEPAL: 'Ice Palace',
  ICECORR: 'Ice Corridor',
  ICEGUARD: 'Ice Guard',
  ICELAKE: 'Ice Lake',
  ICEQUEEN: 'Ice Queen',
  ICEROOM: 'Ice Room',
  GRAVEYD: 'Graveyard',
  CAVECOR: 'Cave Corridor',
  CAVERBMI: 'Cavern',
  LAKEBED: 'Lake Bed',
  XROADS: 'Crossroads',
  SORCERY: 'School of Sorcery',
  INNSIDE: 'Inside the Inn',
  FRANKS: 'Frank’s',
  BASEBAT: 'Baseball Field',
  GATE: 'Castle Gate',
  DINO: 'Dinosaur',
  EDGE: 'The Edge',
  COUNTRY: 'Countryside',
  SNOWAST: 'Snowfield',
  BASEBAL: 'Baseball',
  CAULDRN: 'Cauldron',
  CORE: 'Core Design',
  STD: 'Standard',
  OPENCURT: 'Open Curtain',
  PUSHBUTN: 'Push Button',
  LOOKHOLE: 'Look Through Hole',
  HATHIT: 'Hat Hit',
  BOXDET: 'Room Regions',
  TITLE: 'Title Screen',
  SPRITES: 'Sprites',
}
export function titleFor(id) {
  const [, word, n] = id.match(/^([A-Z_]+)(\d*)$/) || [null, id, '']
  return (titles[word] || word[0] + word.slice(1).toLowerCase()) + (n ? ' ' + n : '')
}

const featured =
  'CASTLENT COUNTRY1 DUNGEON GRAVEYD1 SORCERY ICEPAL CELESTE COPSE CASTHALL GATE MAGE WELL'.split(' ')
const order = [...new Set([...featured, ...roomNames])]
export const types = [
  'Maps',
  'Sprites',
  'Characters',
  'Screens',
  'Palettes',
  'Sound effects',
  'Music',
  'Regions',
]
const extensions = {
  MAP: 'Maps',
  SPR: 'Sprites',
  BRD: 'Characters',
  DAT: 'Screens',
  PAL: 'Palettes',
  SFX: 'Sound effects',
}
export function typeOf(name) {
  if (name === 'BOXDET.DAT') return 'Regions'
  const ext = name.split('.').pop()
  return /^RS[1-5]$/.test(ext) ? 'Music' : extensions[ext]
}
export function paletteRGB(data) {
  if (data?.length !== 768) throw Error('Missing VGA palette')
  return Uint8Array.from(data, (c) => Math.round((c * 255) / 63))
}

function decode(asset, raw) {
  const { name, type, id, bytes } = asset
  const shared = raw.get('SPRITES.PAL')
  let paletteName
  if (type === 'Maps' || type === 'Sprites' || type === 'Characters') {
    const scene =
      { GRAVEYD: 'GRAVEYD1', OUTRO: 'BASEBAT', CASTLE: 'CASTLENT', EMERGE: 'WELL', PLUNGE: 'DROP' }[
        id
      ] || id
    const pal = shared?.slice() || new Uint8Array(768)
    if (raw.has(scene + '.MAP')) {
      pal.set(raw.get(scene + '.MAP').subarray(0, 576))
      paletteName = scene + '.MAP'
    }
    asset.palette = paletteRGB(pal)
    asset.paletteName = [paletteName, shared && 'SPRITES.PAL'].filter(Boolean).join(' + ')
    asset.frames = type === 'Maps' ? [mapImage(bytes)] : sprites(bytes)
  } else if (type === 'Screens') {
    const prefix = id.replace(/\d+$/, '')
    paletteName =
      ({ BASEBAT: 'BASEBALL', BASEBAL: 'BASEBALL', MENU: 'SPRITES' }[prefix] || prefix) + '.PAL'
    asset.paletteName = paletteName
    asset.palette = paletteRGB(raw.get(paletteName))
    const pixels = unpack(bytes)
    if (pixels.length !== 64000 && pixels.length !== 10240) throw Error('Unknown screen size')
    asset.frames = [{ width: 320, height: pixels.length / 320, pixels }]
  } else if (type === 'Palettes') {
    asset.palette = paletteRGB(bytes)
    asset.info = '256 colors'
  } else if (type === 'Sound effects') {
    asset.clips = samples(bytes)
    asset.rates = asset.clips.map((_, i) => rates[id]?.[i] || 8000)
    asset.info = asset.clips.length + (asset.clips.length === 1 ? ' sample' : ' samples')
  } else if (type === 'Music') {
    asset.music = score(bytes)
    asset.info = asset.music.notes.length.toLocaleString('en-US') + ' notes'
    asset.title = 'Track 0' + name.at(-1)
  } else if (type === 'Regions') {
    asset.rooms = regions(bytes).map((boxes, i) => ({ boxes, i, scene: roomNames[i] }))
    asset.info = asset.rooms.length + ' sets'
  }
  if (asset.frames) {
    const { width, height } = asset.frames[0]
    asset.info = asset.frames.length > 1 ? asset.frames.length + ' frames' : width + ' × ' + height
  }
}

export function library(raw) {
  const assets = []
  for (const [name, bytes] of raw) {
    const id = name.split('.')[0],
      type = typeOf(name)
    if (!type) continue
    const asset = { name, id, type, bytes, title: titleFor(id), related: new Set() }
    try {
      decode(asset, raw)
    } catch (error) {
      asset.error = error.message
    }
    assets.push(asset)
  }
  const lookup = new Map(assets.map((a) => [a.name, a]))
  function link(a, b) {
    if (!lookup.has(a) || !lookup.has(b)) return
    lookup.get(a).related.add(b)
    lookup.get(b).related.add(a)
  }
  roomNames.forEach((id, i) => {
    const map = id + '.MAP'
    link(map, (spriteNames[id] || id) + '.SPR')
    link(map, soundBanks[i] + '.SFX')
    const room = lookup.get('BOXDET.DAT')?.rooms?.[i]
    const a = lookup.get(map)
    if (a?.frames && room) {
      const layout = roomLayout(raw.get('CURSE.EXE'), i, a.frames[0])
      if (layout) {
        a.layouts ||= {}
        a.layouts[i] = layout
      }
      if (room.boxes.length || layout) {
        a.rooms ||= []
        a.rooms.push(room)
      }
    }
  })
  for (const a of assets) if (a.type === 'Screens') link(a.name, a.paletteName)
  function rank(a) {
    const idx = order.indexOf(a.id)
    return types.indexOf(a.type) * 1000 + (a.id === 'STD' || a.id === 'TITLE' ? -1 : idx < 0 ? 500 : idx)
  }
  return assets.sort((a, b) => rank(a) - rank(b) || a.name.localeCompare(b.name))
}
