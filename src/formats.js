import { unpack } from './rnc.js'

function words(bytes) {
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.length)
  return (offset) => view.getUint16(offset, true)
}

export function mapImage(bytes) {
  const word = words(bytes)
  const base = 578 // 192 VGA entries followed by total paragraph count
  if (base + word(576) * 16 !== bytes.length) throw Error('Invalid map length')
  const strips = []
  for (let i = 0; i < word(base) * 8; i++) {
    const pos = base + word(base + i * 2) * 16
    if (bytes[pos] !== 82) break
    const strip = unpack(bytes.subarray(pos))
    if (strip.length !== 6400) throw Error('Unexpected map strip size')
    strips.push(strip)
  }
  if (!strips.length || strips.length > 128) throw Error('Invalid strip count')
  const width = strips.length * 32
  const pixels = new Uint8Array(width * 200)
  strips.forEach((strip, i) => {
    for (let row = 0; row < 200; row++)
      pixels.set(strip.subarray(row * 32, row * 32 + 32), row * width + i * 32)
  })
  return { width, height: 200, pixels }
}

export function sprites(bytes) {
  const frames = []
  const word = words(bytes)
  let total = 0
  for (let i = 0; i < word(0) * 8; i++) {
    const start = word(i * 2) * 16
    if (!start || start >= bytes.length) break
    const width = word(start),
      height = word(start + 2)
    total += width * height
    if (!width || !height || width > 1024 || height > 400 || total > 2e6)
      throw Error('Invalid sprite dimensions')
    const pixels = new Uint8Array(width * height)
    let pos = start + 10
    for (let plane = 0; plane < 4; plane++) {
      if (plane && pos !== start + 10 + word(start + 10 - plane * 2)) throw Error('Invalid plane')
      for (let y = 0; y < height; y++) {
        let x = plane
        while (bytes[pos]) {
          const run = bytes[pos++]
          if (run >= 128) x += (256 - run) * 4
          else
            for (let j = 0; j < run; j++, x += 4) {
              if (x >= width) throw Error('Sprite overrun')
              pixels[y * width + x] = bytes[pos++]
            }
        }
        pos++
      }
    }
    if (pos > bytes.length) throw Error('Truncated sprite')
    frames.push({ width, height, pixels, transparent: true })
  }
  if (!frames.length) throw Error('No sprite frames')
  return frames
}

export function samples(bytes) {
  const word = words(bytes)
  return Array.from({ length: word(0) / 2 }, (_, i) => {
    const pos = word(i * 2)
    const end = pos + 2 + word(pos)
    if (end > bytes.length) throw Error('Truncated audio')
    return bytes.subarray(pos + 2, end)
  })
}

export function regions(bytes) {
  const word = words(bytes)
  return Array.from({ length: word(0) / 2 }, (_, i) => {
    const start = word(i * 2)
    return Array.from({ length: word(start) }, (_, j) => {
      const o = start + 2 + j * 10
      return { code: word(o), x: word(o + 2), y: word(o + 4), x2: word(o + 6), y2: word(o + 8) }
    })
  })
}

// MPU-style timed messages with running status, bar markers and clock overflows.
export function score(bytes) {
  let i = 0,
    tick = 0,
    status = 0
  const notes = [],
    events = [],
    active = new Map()
  const voices = new Uint8Array(16)
  const levels = new Uint8Array(16).fill(100)
  while (i < bytes.length && bytes[i] !== 255) {
    const delay = bytes[i++]
    if (delay === 248) {
      tick += 240
      continue
    }
    tick += delay
    if (bytes[i] === 249) {
      i++
      continue
    }
    if (bytes[i] >= 128) status = bytes[i++]
    const kind = status >> 4,
      channel = status & 15
    if (![9, 11, 12].includes(kind)) throw Error('Unsupported music message')
    const data = Array.from(bytes.subarray(i, i + (kind === 12 ? 1 : 2)))
    i += data.length
    const [key, velocity] = data
    events.push({ tick, status, data })
    if (kind === 12) voices[channel] = key
    if (kind === 11 && key === 11) levels[channel] = velocity
    if (kind !== 9) continue
    const id = channel * 128 + key
    if (active.has(id)) active.get(id).end = tick
    active.delete(id)
    if (velocity) {
      const note = {
        tick,
        key,
        channel,
        voice: voices[channel],
        volume: (levels[channel] * velocity) / 16129,
      }
      active.set(id, note)
      notes.push(note)
    }
  }
  for (const note of active.values()) note.end = tick
  if (!notes.length || !tick || tick > 100000) throw Error('Invalid music data')
  return { notes, events, ticks: tick }
}

// Table of 79 near pointers in the supplied DOS release. Only read data.
// Each entry gives a strip count followed by indices. FF indicates a gap.
export function roomLayout(exe, room, frame) {
  if (!exe || exe.length !== 111606 || exe[0] !== 77 || exe[1] !== 90) return
  const offset = 0xf510 + words(exe)(0x16a8e + room * 2)
  if (offset < 0x16b2c || offset >= 0x16d5e) return
  const order = exe.subarray(offset + 1, offset + 1 + exe[offset])
  if (!order.length || order.length > 80 || order.some((n) => n !== 255 && n * 32 >= frame.width)) return
  if (order.length * 32 === frame.width && order.every((n, i) => n === i)) return
  const width = order.length * 32
  const pixels = new Uint8Array(width * 200)
  order.forEach((n, x) => {
    if (n === 255) return
    for (let y = 0; y < 200; y++) {
      const start = frame.width * y + n * 32
      pixels.set(frame.pixels.subarray(start, start + 32), width * y + x * 32)
    }
  })
  return { width, height: 200, pixels }
}
