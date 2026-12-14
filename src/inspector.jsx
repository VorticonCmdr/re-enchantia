import React, { useState, useRef, useEffect, useLayoutEffect, useMemo } from 'react'
import {
  ArrowLeft,
  ChevronLeft,
  ChevronRight,
  Download,
  Grid3X3,
  Maximize,
  Minus,
  Pause,
  Play,
  Plus,
  SquareDashed,
  X,
} from 'lucide-react'
import { Pixels } from './art'
import { paint, rgbHex, save, spriteSheet } from './media'
import { Player } from './player'
import { titleFor } from './library'
import './inspector.css'

function Icon({ label, children, ...rest }) {
  return (
    <button className="icon" title={label} aria-label={label} {...rest}>
      {children}
    </button>
  )
}

function Palette({ palette, color, setColor }) {
  const hex = rgbHex(palette, color)
  const [copied, setCopied] = useState('')
  async function copy() {
    try {
      if (navigator.clipboard) await navigator.clipboard.writeText(hex)
      else {
        const node = document.createElement('textarea')
        node.value = hex
        document.querySelector('dialog').append(node)
        node.select()
        const success = document.execCommand('copy')
        node.remove()
        if (!success) throw Error()
      }
      setCopied(hex)
      setTimeout(() => setCopied(''), 1200)
    } catch {
      setCopied('failed')
    }
  }
  return (
    <div className="swatches">
      <div className="colors">
        {Array.from({ length: 256 }, (_, i) => (
          <button
            key={i}
            aria-label={'Color ' + i}
            title={i + ' · ' + rgbHex(palette, i)}
            style={{ background: rgbHex(palette, i) }}
            tabIndex={color === i ? 0 : -1}
            onKeyDown={(e) => {
              const delta = { ArrowDown: 16, ArrowUp: -16, ArrowRight: 1, ArrowLeft: -1 }[e.key]
              if (!delta) return
              e.preventDefault()
              e.stopPropagation()
              const next = (i + delta + 256) % 256
              setColor(next)
              e.currentTarget.parentElement.children[next].focus()
            }}
            aria-pressed={color === i}
            onClick={() => setColor(i)}
          />
        ))}
      </div>
      <button className="color-info mono" onClick={copy} title="Copy hex color">
        <i style={{ background: hex }} />
        Index {color}
        <span>
          {copied === hex ? 'Copied' : copied === 'failed' ? 'Copy failed' : hex.toUpperCase()}
        </span>
      </button>
    </div>
  )
}

function ImageView({
  sheet,
  showSheet,
  setShowSheet,
  asset: a,
  assets,
  frameIndex,
  setIndex,
  roomIndex,
  setRoom,
  setColor,
  override,
  setOverride,
  palette,
  layout,
  setLayout,
}) {
  const [zoom, setZoom] = useState(0)
  const [grid, setGrid] = useState(false)
  const [overlay, setOverlay] = useState(!a.frames)
  const [playing, setPlaying] = useState(false)
  const [fps, setFps] = useState(8)
  const [bounds, setBounds] = useState([640, 400])
  const [cursor, setCursor] = useState(null)
  const stage = useRef(),
    drag = useRef(),
    strip = useRef()
  const room = a.rooms?.[roomIndex]
  const map = room && assets.find((m) => m.name === room.scene + '.MAP')
  const composed = map?.layouts?.[room.i]
  const raw = a.frames?.[frameIndex] || map?.frames?.[0]
  const regionWidth = room && Math.max(320, ...room.boxes.map((b) => b.x2 + 1))
  const needsLayout = overlay && !composed && raw && regionWidth > raw.width
  const frame = showSheet ? sheet : needsLayout ? null : (layout && composed) || raw
  const { width, height } = frame || { width: regionWidth, height: 200 }
  const multiple = a.frames?.length > 1
  const fit = Math.min((bounds[0] - 32) / width, (bounds[1] - 32) / height)
  const scale = zoom || Math.max(0.1, Math.min(fit, multiple ? 8 : 4))
  const w = Math.round(width * scale),
    h = Math.round(height * scale)
  useLayoutEffect(() => {
    const observer = new ResizeObserver(([e]) => setBounds([e.contentRect.width, e.contentRect.height]))
    observer.observe(stage.current)
    return () => observer.disconnect()
  }, [])
  useEffect(() => {
    if (!playing) return
    const id = setInterval(() => setIndex((i) => (i + 1) % a.frames.length), 1000 / fps)
    return () => clearInterval(id)
  }, [playing, fps])
  useEffect(() => {
    strip.current?.children[frameIndex]?.scrollIntoView({ block: 'nearest', inline: 'nearest' })
  }, [frameIndex])
  function resize(next) {
    const { scrollLeft, scrollTop, clientWidth, clientHeight } = stage.current
    const cx = (scrollLeft + clientWidth / 2) / Math.max(w, clientWidth)
    const cy = (scrollTop + clientHeight / 2) / Math.max(h, clientHeight)
    setZoom(next)
    requestAnimationFrame(() => {
      if (!stage.current) return
      stage.current.scrollLeft = next * width * cx - clientWidth / 2
      stage.current.scrollTop = next * height * cy - clientHeight / 2
    })
  }
  function pointer(e) {
    const r = e.currentTarget.getBoundingClientRect()
    const x = Math.floor(((e.clientX - r.left) * width) / r.width),
      y = Math.floor(((e.clientY - r.top) * height) / r.height)
    if (x < 0 || y < 0 || x >= width || y >= height) return
    const index = frame?.pixels[y * width + x]
    const boxes = overlay
      ? room?.boxes.filter((b) => b.x <= x && x <= b.x2 && b.y <= y && y <= b.y2)
      : null
    setCursor({ x, y, index, boxes })
    if (e.type === 'pointerdown' && index != null) setColor(index)
  }
  return (
    <section className="visual">
      <div className="tools">
        <Icon
          label="Zoom out"
          disabled={scale <= 0.25}
          onClick={() => resize(Math.max(0.25, scale / 1.5))}
        >
          <Minus />
        </Icon>
        <button className="percent" title="Actual size" onClick={() => resize(1)}>
          {Math.round(scale * 100)}%
        </button>
        <Icon label="Zoom in" disabled={scale >= 32} onClick={() => resize(Math.min(32, scale * 1.5))}>
          <Plus />
        </Icon>
        <Icon label="Fit to window" onClick={() => resize(0)}>
          <Maximize />
        </Icon>
        <Icon
          label="Pixel grid"
          aria-pressed={grid}
          onClick={() => {
            if (!grid && scale < 5) resize(6)
            setGrid(!grid)
          }}
        >
          <Grid3X3 />
        </Icon>
        {a.layouts && (
          <button
            className="textbtn"
            aria-pressed={layout}
            onClick={() => {
              setLayout(!layout)
              setOverlay(false)
              resize(0)
            }}
          >
            Room layout
          </button>
        )}
        {room && a.frames && (
          <button
            className="textbtn"
            aria-pressed={overlay}
            onClick={() => {
              if (!overlay) setLayout(true)
              setOverlay(!overlay)
              resize(0)
            }}
          >
            <SquareDashed />
            Regions
          </button>
        )}
        {(overlay || (layout && a.layouts)) && (
          <select
            aria-label="Region set"
            value={roomIndex}
            onChange={(e) => {
              setRoom(+e.target.value)
              resize(0)
            }}
          >
            {a.rooms.map(({ i, boxes, scene }, j) => (
              <option key={i} value={j}>
                #{i} · {titleFor(scene)} ({boxes.length})
              </option>
            ))}
          </select>
        )}
        {sheet && (
          <button
            className="textbtn"
            aria-pressed={showSheet}
            onClick={() => {
              setPlaying(false)
              setShowSheet(!showSheet)
              resize(0)
            }}
          >
            Sheet
          </button>
        )}
        {multiple && (
          <select
            aria-label="Scene palette"
            value={override}
            onChange={(e) => setOverride(e.target.value)}
          >
            <option value="">Auto palette</option>
            {assets
              .filter((m) => m.type === 'Maps' && !m.error)
              .map((m) => (
                <option key={m.name}>{m.name}</option>
              ))}
          </select>
        )}
      </div>
      {needsLayout && (
        <p className="notice">
          Showing region coordinates only. Open the full game folder with CURSE.EXE to assemble the
          background.
        </p>
      )}
      <div
        ref={stage}
        className={'stage' + (multiple ? ' checker' : '')}
        onPointerDown={(e) => {
          if (e.pointerType === 'touch') return
          e.currentTarget.setPointerCapture(e.pointerId)
          drag.current = [e.clientX + stage.current.scrollLeft, e.clientY + stage.current.scrollTop]
        }}
        onPointerMove={(e) => {
          if (!drag.current) return
          stage.current.scrollLeft = drag.current[0] - e.clientX
          stage.current.scrollTop = drag.current[1] - e.clientY
        }}
        onLostPointerCapture={() => (drag.current = null)}
      >
        <div className="center">
          <div
            className="drawing"
            style={{
              width: w,
              height: h,
              cursor: w > bounds[0] || h > bounds[1] ? 'grab' : 'crosshair',
            }}
            onPointerMove={pointer}
            onPointerDown={pointer}
            onPointerLeave={() => setCursor(null)}
          >
            {frame && <Pixels frame={frame} palette={palette} />}
            {grid && scale >= 4 && (
              <div
                className="pixel-grid"
                style={{ backgroundSize: w / width + 'px ' + h / height + 'px' }}
              />
            )}
            {overlay && (
              <svg viewBox={`0 0 ${width} ${height}`} preserveAspectRatio="none">
                {room.boxes.map(({ code, x, y, x2, y2 }, i) => (
                  <rect
                    key={i}
                    x={x}
                    y={y}
                    width={Math.max(0, x2 - x + 1)}
                    height={Math.max(0, y2 - y + 1)}
                    vectorEffect="non-scaling-stroke"
                    stroke={code ? '#ffc654' : '#6ae7ee'}
                    fill={code ? '#ffcd5828' : '#4ecfea18'}
                  />
                ))}
              </svg>
            )}
          </div>
        </div>
      </div>
      <div className="readout mono">
        {width} × {height}
        {cursor && (
          <span>
            x {cursor.x} · y {cursor.y}{' '}
            {cursor.index !== undefined && palette && (
              <>
                {' '}
                · <i style={{ background: rgbHex(palette, cursor.index) }} /> {cursor.index}{' '}
                {rgbHex(palette, cursor.index)}
              </>
            )}
            {cursor.boxes?.map((b) => ' · 0x' + b.code.toString(16).padStart(4, '0'))}
          </span>
        )}
        {!cursor && frame && <span>Click a pixel to inspect its color</span>}
      </div>
      {multiple && !showSheet && (
        <>
          <div className="tools playback">
            <Icon label={playing ? 'Pause frames' : 'Play frames'} onClick={() => setPlaying(!playing)}>
              {playing ? <Pause /> : <Play />}
            </Icon>
            <Icon
              label="Previous frame"
              onClick={() => {
                setPlaying(false)
                setIndex((frameIndex + a.frames.length - 1) % a.frames.length)
              }}
            >
              <ChevronLeft />
            </Icon>
            Frame {frameIndex + 1} / {a.frames.length}
            <Icon
              label="Next frame"
              onClick={() => {
                setPlaying(false)
                setIndex((frameIndex + 1) % a.frames.length)
              }}
            >
              <ChevronRight />
            </Icon>
            <select aria-label="Frames per second" value={fps} onChange={(e) => setFps(+e.target.value)}>
              {[2, 4, 6, 8, 12, 16, 24].map((n) => (
                <option value={n} key={n}>
                  {n} fps
                </option>
              ))}
            </select>
          </div>
          <div className="frames" ref={strip}>
            {a.frames.map((f, i) => (
              <button
                key={i}
                aria-pressed={frameIndex === i}
                aria-label={'Frame ' + (i + 1)}
                onClick={() => {
                  setPlaying(false)
                  setIndex(i)
                }}
              >
                <Pixels frame={f} palette={palette} />
                <small>{i + 1}</small>
              </button>
            ))}
          </div>
        </>
      )}
    </section>
  )
}

function savePNG(frame, palette, name) {
  const canvas = document.createElement('canvas')
  paint(canvas, frame, palette)
  canvas.toBlob((blob) => save(blob, name + '.png'))
}

function Detail({ asset: a, assets, go }) {
  const [frameIndex, setIndex] = useState(0)
  const [roomIndex, setRoom] = useState(0)
  const [color, setColor] = useState(0)
  const [override, setOverride] = useState('')
  const [layout, setLayout] = useState(!a.frames)
  const room = a.rooms?.[roomIndex]
  const composed = layout && a.layouts?.[room?.i]
  const [showSheet, setShowSheet] = useState(false)
  const sheet = useMemo(() => (a.frames?.length > 1 ? spriteSheet(a.frames) : null), [a])
  const frame = showSheet ? sheet : composed || a.frames?.[frameIndex]
  const bank = assets.find(
    (b) => b.name === (override || (!a.frames && room ? room.scene + '.MAP' : '')),
  )
  const palette = bank?.palette || a.palette
  const related = assets.filter((b) => a.related.has(b.name))
  const isPalette = a.type === 'Palettes'
  return (
    <div className="inspector-body">
      {a.error ? (
        <div className="empty">{a.error}</div>
      ) : isPalette ? (
        <div className="palette-view">
          <Palette {...{ palette, color, setColor }} />
        </div>
      ) : a.music || a.clips ? (
        <Player asset={a} />
      ) : (
        <ImageView
          {...{
            sheet,
            showSheet,
            setShowSheet,
            asset: a,
            assets,
            frameIndex,
            setIndex,
            roomIndex,
            setRoom,
            setColor,
            override,
            setOverride,
            palette,
            layout,
            setLayout,
          }}
        />
      )}
      <section className="meta">
        <h3>File details</h3>
        <dl>
          <dt>Type</dt>
          <dd>{a.type}</dd>
          <dt>Size</dt>
          <dd>{a.bytes.length.toLocaleString('en-US')} bytes</dd>
          {frame && (
            <>
              <dt>Dimensions</dt>
              <dd>
                {frame.width} × {frame.height}
              </dd>
            </>
          )}
          {a.frames?.length > 1 && (
            <>
              <dt>Frames</dt>
              <dd>{a.frames.length}</dd>
            </>
          )}
          {a.type === 'Maps' && frame && (
            <>
              <dt>Strips</dt>
              <dd>{frame.width / 32} × 32 px</dd>
            </>
          )}
          {composed && (
            <>
              <dt>Layout</dt>
              <dd>CURSE.EXE · #{room.i}</dd>
            </>
          )}
          {a.music && (
            <>
              <dt>Sequence</dt>
              <dd>{a.info}</dd>
            </>
          )}
          {a.clips && (
            <>
              <dt>Encoding</dt>
              <dd>8-bit PCM · mono</dd>
            </>
          )}
        </dl>
        {frame && (
          <button
            className="button"
            onClick={() =>
              savePNG(
                frame,
                palette,
                a.name +
                  (showSheet
                    ? '-sheet'
                    : composed
                      ? '-room-' + room.i
                      : a.frames.length > 1
                        ? '-' + (frameIndex + 1)
                        : ''),
              )
            }
          >
            <Download size={15} />
            Export PNG
          </button>
        )}
        {a.rooms && !a.frames && (
          <button
            className="button"
            onClick={() => save(new Blob([JSON.stringify(a.rooms, null, 2)]), 'regions.json')}
          >
            <Download size={15} />
            Export JSON
          </button>
        )}
        {isPalette && a.palette && (
          <button
            className="button"
            onClick={() =>
              save(
                new Blob([JSON.stringify(Array.from({ length: 256 }, (_, i) => rgbHex(a.palette, i)))]),
                a.id + '.json',
              )
            }
          >
            <Download size={15} />
            Export JSON
          </button>
        )}
        <button className="button" onClick={() => save(new Blob([a.bytes]), a.name)}>
          <Download size={15} />
          Original file
        </button>
        {a.palette && !isPalette && (
          <>
            <h3>Palette</h3>
            <div className="mono palname">{bank?.paletteName || a.paletteName}</div>
            <Palette {...{ palette, color, setColor }} />
          </>
        )}
        {related.length > 0 && (
          <>
            <h3>Related files</h3>
            {related.map((b) => (
              <button className="related mono" key={b.name} onClick={() => go(b)}>
                {b.name}
                <ChevronRight size={14} />
              </button>
            ))}
          </>
        )}
      </section>
    </div>
  )
}

export function Inspector({ asset, assets, filtered, select, stars, toggle, Favorite }) {
  const dialog = useRef()
  const [trail, setTrail] = useState([])
  const items = filtered.includes(asset) ? filtered : assets.filter((a) => a.type === asset.type)
  const i = items.indexOf(asset)
  function step(n) {
    select(items[(i + n + items.length) % items.length])
  }
  function back() {
    select(trail.at(-1))
    setTrail(trail.slice(0, -1))
  }
  useEffect(() => {
    const node = dialog.current
    node.showModal()
    return () => node.close()
  }, [])
  function key(e) {
    if (e.target.matches('input,select') || e.metaKey || e.ctrlKey || e.altKey) return
    if (e.key === 'ArrowRight') step(1)
    if (e.key === 'ArrowLeft') step(-1)
    if (e.key.toLowerCase() === 'f') toggle(asset.name)
  }
  return (
    <dialog
      ref={dialog}
      onKeyDown={key}
      aria-label="Asset viewer"
      className="inspector"
      onClick={(e) => {
        if (e.target === dialog.current) select(null)
      }}
      onCancel={() => select(null)}
    >
      <div className="viewer-head">
        {!!trail.length && (
          <Icon label="Back to previous asset" onClick={back}>
            <ArrowLeft />
          </Icon>
        )}
        <div>
          <h2>{asset.title}</h2>
          <span className="mono">{asset.name}</span>
        </div>
        <Favorite {...{ asset, stars, toggle }} />
        <Icon label="Previous file" disabled={items.length < 2} onClick={() => step(-1)}>
          <ChevronLeft />
        </Icon>
        <span className="counter">
          {i + 1} / {items.length}
        </span>
        <Icon label="Next file" disabled={items.length < 2} onClick={() => step(1)}>
          <ChevronRight />
        </Icon>
        <Icon label="Close viewer" onClick={() => select(null)}>
          <X />
        </Icon>
      </div>
      <Detail
        key={asset.name}
        {...{
          asset,
          assets,
          go: (b) => {
            setTrail([...trail, asset])
            select(b)
          },
        }}
      />
    </dialog>
  )
}
