import React, { useEffect, useRef } from 'react'
import { FileQuestion } from 'lucide-react'
import { paint, rgbHex } from './media'

export function Pixels({ frame, palette, ...props }) {
  const ref = useRef()
  useEffect(() => paint(ref.current, frame, palette), [frame, palette])
  return <canvas ref={ref} width={frame.width} height={frame.height} {...props} />
}

export function Timeline({ asset, clip, ...props }) {
  const ref = useRef()
  useEffect(() => {
    const canvas = ref.current,
      ctx = canvas.getContext('2d')
    const { width: w, height: h } = canvas
    ctx.clearRect(0, 0, w, h)
    if (asset.music) {
      const { notes, ticks } = asset.music
      for (const note of notes) {
        ctx.fillStyle = ['#a092e3', '#e6ac64', '#6ebbb7', '#86a8e8'][note.channel % 4]
        ctx.fillRect(
          (note.tick / ticks) * w,
          ((104 - note.key) * h) / 94,
          Math.max(2, ((note.end - note.tick) / ticks) * w),
          h / 88,
        )
      }
    } else {
      const samples = asset.clips[clip ?? 0]
      ctx.fillStyle = '#73cbbd'
      for (let x = 0; x < w; x += 5) {
        let peak = 0
        for (let i = Math.floor((x * samples.length) / w); i < ((x + 5) * samples.length) / w; i++)
          peak = Math.max(peak, Math.abs(samples[i] - 128))
        const size = Math.max(2, (peak * h) / 260)
        ctx.fillRect(x, h / 2 - size, 3, size * 2)
      }
    }
  }, [asset, clip])
  return <canvas width="900" height="360" ref={ref} {...props} />
}

export function Thumbnail({ asset: a }) {
  if (a.error) return <FileQuestion />
  if (a.music || a.clips) return <Timeline asset={a} />
  if (a.rooms && !a.frames)
    return (
      <svg viewBox="0 0 320 200">
        {a.rooms[0].boxes.map(({ x, y, x2, y2 }, i) => (
          <rect
            key={i}
            x={x}
            y={y}
            width={x2 - x + 1}
            height={y2 - y + 1}
            fill="#92d1f022"
            stroke="#92d1f0"
          />
        ))}
      </svg>
    )
  if (!a.frames)
    return (
      <div className="colors">
        {Array.from({ length: 256 }, (_, i) => (
          <span key={i} style={{ background: rgbHex(a.palette, i) }} />
        ))}
      </div>
    )
  if (a.frames.length === 1 && a.type !== 'Sprites')
    return <Pixels frame={a.frames[0]} palette={a.palette} />
  const frames = a.frames.slice(0, 3)
  const height = Math.max(...frames.map((f) => f.height))
  const width = frames.reduce((n, f) => n + f.width, 0)
  return (
    <div className="sprites">
      {frames.map((f, i) => (
        <Pixels
          key={i}
          frame={f}
          palette={a.palette}
          style={{ height: (Math.min(72, (132 * height) / width) * f.height) / height + '%' }}
        />
      ))}
    </div>
  )
}
