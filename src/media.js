export const rgbHex = (palette, n) =>
  '#' + Array.from(palette.subarray(n * 3, n * 3 + 3), (v) => v.toString(16).padStart(2, '0')).join('')

export function paint(canvas, frame, palette) {
  const { width, height, pixels, transparent } = frame
  canvas.width = width
  canvas.height = height
  const ctx = canvas.getContext('2d')
  const raster = ctx.createImageData(width, height)
  for (let i = 0; i < pixels.length; i++) {
    const n = pixels[i]
    if (transparent && !n) continue
    for (let c = 0; c < 3; c++) raster.data[i * 4 + c] = palette[3 * n + c]
    raster.data[i * 4 + 3] = 255
  }
  ctx.putImageData(raster, 0, 0)
}

export function save(blob, name) {
  const url = URL.createObjectURL(blob)
  const a = document.createElement('a')
  a.href = url
  a.download = name
  a.click()
  setTimeout(() => URL.revokeObjectURL(url), 5000)
}

export function wav(clip, rate) {
  const bytes = new Uint8Array(44 + clip.length + (clip.length % 2))
  const view = new DataView(bytes.buffer)
  const label = (i, s) => bytes.set(new TextEncoder().encode(s), i)
  const long = (i, n) => view.setUint32(i, n, true)
  label(0, 'RIFF')
  long(4, bytes.length - 8)
  label(8, 'WAVEfmt ')
  long(16, 16)
  long(20, 65537)
  long(24, rate)
  long(28, rate)
  long(32, 1 + (8 << 16))
  label(36, 'data')
  long(40, clip.length)
  bytes.set(clip, 44)
  return new Blob([bytes], { type: 'audio/wav' })
}

export function midi(music, bpm) {
  const tempo = Math.round(60000000 / bpm)
  const track = [0, 255, 81, 3, tempo >> 16, tempo >> 8, tempo]
  let previous = 0
  function delta(tick) {
    let n = tick - previous
    const groups = [n & 127]
    while ((n >>= 7)) groups.unshift(128 | (n & 127))
    track.push(...groups)
    previous = tick
  }
  for (const { tick, status, data } of music.events) {
    delta(tick)
    track.push(status, ...data)
  }
  delta(music.ticks)
  track.push(255, 47, 0)
  const n = track.length
  return new Blob(
    [
      'MThd',
      new Uint8Array([0, 0, 0, 6, 0, 0, 0, 1, 0, 120]),
      'MTrk',
      new Uint8Array([n >>> 24, n >>> 16, n >>> 8, n, ...track]),
    ],
    { type: 'audio/midi' },
  )
}

// A lightweight, deterministic listening aid. Programs select timbres, channel
// ten uses synthesized drum hits. No soundfont or external audio service.
export function synth(music, bpm) {
  const rate = 22050
  const step = (rate * 60) / (120 * bpm)
  const pcm = new Float32Array(Math.ceil(music.ticks * step))
  let seed = 42
  for (const { tick, end, key, channel, voice, volume } of music.notes) {
    const start = Math.round(tick * step)
    const drum = channel === 9
    const kick = drum && key <= 36
    const duration = drum ? (key === 42 ? 0.065 : 0.21) : Math.max(0.035, ((end - tick) * step) / rate)
    const count = Math.min(pcm.length - start, (duration + 0.07) * rate)
    const frequency = 440 * 2 ** ((key - 69) / 12)
    const harmonic = 2 + (voice % 4)
    for (let i = 0; i < count; i++) {
      const t = i / rate
      const phase = t * frequency * 2 * Math.PI
      let wave
      if (drum) {
        seed = (1664525 * seed + 1013904223) >>> 0
        wave =
          (kick ? 2 * Math.sin(310 * t + 8 * (1 - Math.exp(-45 * t))) : seed / 2147483648 - 1) *
          Math.exp((-5 * t) / duration)
      } else {
        wave = Math.sin(phase) + 0.23 * Math.sin(phase * harmonic) + 0.14 * Math.sin(phase * 2)
        wave *=
          Math.min(1, t * 150) *
          (0.5 + 0.5 * Math.exp(-t * 7)) *
          Math.exp(-Math.max(0, t - duration) * 65)
      }
      pcm[start + i] += 0.24 * volume * wave
    }
  }
  return { pcm, rate }
}

// Preserve a common baseline and native pixel size across the sheet.
export function spriteSheet(frames) {
  const cellW = Math.max(...frames.map((f) => f.width)) + 2
  const cellH = Math.max(...frames.map((f) => f.height)) + 2
  const columns = Math.min(frames.length, Math.ceil(Math.sqrt((frames.length * cellH) / cellW)))
  const width = columns * cellW,
    height = Math.ceil(frames.length / columns) * cellH
  if (width * height > 16000000) return
  const pixels = new Uint8Array(width * height)
  frames.forEach((f, i) => {
    const x = (i % columns) * cellW + Math.floor((cellW - f.width) / 2)
    const y = (Math.floor(i / columns) + 1) * cellH - 1 - f.height
    for (let j = 0; j < f.height; j++) {
      pixels.set(f.pixels.subarray(j * f.width, (j + 1) * f.width), (y + j) * width + x)
    }
  })
  return { width, height, pixels, transparent: true }
}
