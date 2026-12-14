import React, { useEffect, useRef, useState } from 'react'
import { createRoot } from 'react-dom/client'
import {
  ArrowDown,
  ArrowLeft,
  ArrowRight,
  ArrowUp,
  ChevronRight,
  FastForward,
  FolderOpen,
  FolderClock,
  Grid2X2,
  Keyboard,
  Maximize,
  Minimize,
  Mouse,
  Pause,
  Play,
  RotateCcw,
  Save,
  SkipForward,
  Volume1,
  Volume2,
  VolumeX,
  X,
} from 'lucide-react'
import chest from '../chest.svg'
import { openGame, saveCheckpoint } from './files'
import { Session } from './session'
import './player.css'

const scans = {
  ArrowLeft: 75,
  ArrowUp: 72,
  ArrowRight: 77,
  ArrowDown: 80,
  Escape: 1,
  Enter: 28,
  NumpadEnter: 28,
  Backspace: 14,
  Insert: 82,
  Space: 57,
  Slash: 53,
}
for (const [letters, scan] of [
  ['1234567890', 2],
  ['QWERTYUIOP', 16],
  ['ASDFGHJKL', 30],
  ['ZXCVBNM', 44],
]) {
  for (const [i, key] of [...letters].entries()) scans[(scan === 2 ? 'Digit' : 'Key') + key] = i + scan
}

function IconButton({ icon: Icon, label, hint = label, children, ...props }) {
  return (
    <button aria-label={label} title={hint} {...props}>
      <Icon size={19} />
      {children}
    </button>
  )
}

function TouchPad({ session }) {
  const button = (code, label, content) => (
    <button
      aria-label={label}
      className={code}
      key={code}
      onPointerDown={(e) => {
        e.preventDefault()
        e.currentTarget.setPointerCapture(e.pointerId)
        if (session.game.mouse) session.tap(37)
        session.down(scans[code])
      }}
      onLostPointerCapture={() => session.up(scans[code])}
    >
      {content}
    </button>
  )
  return (
    <div className="touch">
      <div className="pad">
        {button('ArrowLeft', 'Move left', <ArrowLeft />)}
        {button('ArrowUp', 'Move up', <ArrowUp />)}
        {button('ArrowRight', 'Move right', <ArrowRight />)}
        {button('ArrowDown', 'Move down', <ArrowDown />)}
      </div>
      <div className="touch-actions">
        {button('Escape', 'Actions', 'Actions')}
        {button('Enter', 'Select', 'Select')}
      </div>
    </div>
  )
}

function Dialog({ type, close, confirm, saved }) {
  const ref = useRef()
  useEffect(() => {
    ref.current.showModal()
  }, [])
  const help = type === 'controls'
  const restart = type === 'restart'
  return (
    <dialog
      ref={ref}
      aria-labelledby="dialog-title"
      onCancel={(e) => {
        e.preventDefault()
        close()
      }}
      onClick={(e) => {
        if (e.target === ref.current) close()
      }}
    >
      <article>
        <div className="dialog-top">
          <h2 id="dialog-title">{help ? 'Game controls' : restart ? 'Restart game?' : 'Load checkpoint?'}</h2>
          <IconButton icon={X} label="Close" onClick={close} />
        </div>
        {help ? (
          <>
            <p>
              Use the arrows to walk or move between icons. Press Esc to open the action bar, then Enter to
              choose an action and its target.
            </p>
            <dl>
              {[
                ['Move or highlight', '← ↑ ↓ →'],
                ['Select', 'Enter'],
                ['Actions or back', 'Esc', 'X'],
                ['Mouse / keyboard mode', 'M', 'K'],
                ['Pause or resume', 'Space'],
                ['Fullscreen', 'F'],
                ['Save / load checkpoint', 'F5', 'F9'],
                ['Show controls', '?'],
              ].map(([label, ...keys]) => (
                <div key={label}>
                  <dt>{label}</dt>
                  <dd>
                    {keys.map((key) => (
                      <kbd key={key}>{key}</kbd>
                    ))}
                  </dd>
                </div>
              ))}
            </dl>
            <p>
              In mouse mode, left-click to walk or select and right-click for actions. Use X for actions when
              Esc exits fullscreen.
            </p>
            <p>
              Each quick save replaces your browser checkpoint. The floppy disk in the action bar has separate
              game slots.
            </p>
            <small>
              FM audio by Nuked-OPL3 ·{' '}
              <a href="./LGPL-2.1.txt" target="_blank" rel="noreferrer">
                LGPL 2.1+
              </a>
            </small>
          </>
        ) : (
          <>
            <p>
              {restart ? 'Return to the title screen?' : 'Restore the checkpoint saved ' + saved + '?'}{' '}
              Unsaved progress will be lost.
            </p>
            <div className="confirm">
              <button onClick={close}>Cancel</button>
              <button className="primary" onClick={confirm}>
                {restart ? 'Restart' : 'Load checkpoint'}
              </button>
            </div>
          </>
        )}
      </article>
    </dialog>
  )
}

function Player() {
  const canvas = useRef(),
    wrapper = useRef(),
    picker = useRef(),
    timer = useRef()
  const [session, setSession] = useState()
  const [progress, setProgress] = useState(0)
  const [error, setError] = useState('')
  const [state, setState] = useState({})
  const [volume, setVolume] = useState(0.65)
  const lastVolume = useRef(0.65)
  const [speed, setSpeed] = useState(1)
  const [message, setMessage] = useState('')
  const [dialog, setDialog] = useState()
  const [checkpoint, setCheckpoint] = useState()
  const [fullscreen, setFullscreen] = useState(false)
  const [theater, setTheater] = useState(false)
  const { running, ready, stage, mouse } = state
  const ended = stage === 'ended'
  const expanded = fullscreen || theater
  const saved = checkpoint && new Date(checkpoint.time).toLocaleString()
  const playLabel = ready ? 'Play game' : ended ? 'Play again' : running ? 'Pause' : 'Resume'

  function notify(text) {
    setMessage(text)
    clearTimeout(timer.current)
    timer.current = setTimeout(() => setMessage(''), 3000)
  }
  async function load(files) {
    setProgress(0)
    setError('')
    try {
      const result = await openGame(files, setProgress)
      if (!result) return
      setCheckpoint(result.checkpoint)
      setSession(new Session(result.game, canvas.current, setState, notify))
    } catch (e) {
      setError(e.message)
    } finally {
      setProgress(null)
    }
  }
  useEffect(() => {
    load()
    const changed = () => setFullscreen(Boolean(document.fullscreenElement))
    document.addEventListener('fullscreenchange', changed)
    return () => document.removeEventListener('fullscreenchange', changed)
  }, [])
  async function expand() {
    try {
      if (document.fullscreenElement) await document.exitFullscreen()
      else if (theater) setTheater(false)
      else await wrapper.current.requestFullscreen()
    } catch {
      setTheater(true)
    }
  }
  function focus() {
    canvas.current.focus({ preventScroll: true })
  }
  function toggle() {
    if (session.running) session.pause()
    else session.start()
    focus()
  }
  function changeVolume(value) {
    if (value) lastVolume.current = value
    setVolume(value)
    session.sound.setVolume(value)
  }
  function changeSpeed() {
    session.speed = speed === 1 ? 2 : speed === 2 ? 0.5 : 1
    setSpeed(session.speed)
    focus()
  }
  async function save() {
    if (!session || ready || ended) return
    const data = { time: Date.now(), bytes: session.game.snapshot() }
    setCheckpoint(data)
    focus()
    try {
      await saveCheckpoint(data)
      notify('Checkpoint saved')
    } catch {
      notify('Checkpoint available for this session only')
    }
  }
  function ask(type) {
    const resume = session?.running
    if (resume) session.pause()
    setDialog({ type, resume })
  }
  function loadCheckpoint() {
    try {
      session.restore(checkpoint.bytes)
      session.start()
      focus()
      notify('Checkpoint loaded')
    } catch (error) {
      notify(error.message)
    }
  }
  function close(confirm = false) {
    setDialog(null)
    focus()
    if (confirm && dialog.type === 'restart') {
      session.restart()
    } else if (confirm && dialog.type === 'restore') {
      loadCheckpoint()
    } else if (dialog.resume) session.start()
  }
  function restore() {
    if (!checkpoint) return notify('No checkpoint yet')
    if (!ready && !ended) return ask('restore')
    loadCheckpoint()
  }
  useEffect(() => {
    if (!session) return
    const pause = () => {
      if (session.running) session.pause()
    }
    const hidden = () => {
      if (document.hidden) pause()
    }
    window.addEventListener('blur', pause)
    document.addEventListener('visibilitychange', hidden)
    return () => {
      window.removeEventListener('blur', pause)
      document.removeEventListener('visibilitychange', hidden)
    }
  }, [session])
  useEffect(() => {
    if (!session || dialog) return
    function keydown(event) {
      const code = event.code
      if (event.altKey || event.metaKey || event.ctrlKey || code === 'Tab') return
      if (event.target.matches('button, a') && ['Space', 'Enter'].includes(code)) return
      if (event.target.matches('input') && code.startsWith('Arrow')) return
      if (code === 'Escape' && theater) return setTheater(false)
      if (!scans[code] && !['F5', 'F9'].includes(code)) return
      event.preventDefault()
      if (event.repeat) return
      if (code === 'Slash' && !session.game.naming) return ask('controls')
      if (code === 'F5') return save()
      if (code === 'F9') return restore()
      if (code === 'KeyF' && !session.game.naming) return expand()
      if (code === 'Space' && !session.game.naming) return toggle()
      if (ready && code === 'Escape') {
        session.start(true)
        focus()
        return
      }
      if (!running) {
        if (code === 'Enter') toggle()
        return
      }
      if (stage === 'intro') {
        session.skip = true
        return
      }
      if (!session.game.naming && ['KeyS', 'KeyJ', 'KeyP'].includes(code)) return
      const scan = code === 'KeyX' && !session.game.naming ? 1 : scans[code]
      session.down(scan)
    }
    function keyup(e) {
      session.up(scans[e.code])
      if (e.code === 'KeyX') session.up(1)
    }
    window.addEventListener('keydown', keydown)
    window.addEventListener('keyup', keyup)
    return () => {
      window.removeEventListener('keydown', keydown)
      window.removeEventListener('keyup', keyup)
    }
  })
  function point(e) {
    const rect = canvas.current.getBoundingClientRect()
    const coord = (value, size) => Math.min(size - 1, Math.max(0, Math.floor(value * size)))
    session.pointer(
      coord((e.clientX - rect.x) / rect.width, 320),
      coord((e.clientY - rect.y) / rect.height, 200),
      e.buttons,
    )
  }
  function pressCanvas(e) {
    if (!session) return
    e.preventDefault()
    focus()
    if (!running) return toggle()
    if (stage === 'intro') {
      session.skip = true
      return
    }
    e.currentTarget.setPointerCapture(e.pointerId)
    point(e)
  }
  return (
    <>
      <header>
        <div className="brand">
          <img src={chest} alt="" />
          Enchantia
        </div>
        <span className="divider" />
        <span className="section">Game Player</span>
        <nav>
          <a className="explorer" href="./index.html" title="Asset Explorer" aria-label="Asset Explorer">
            <Grid2X2 size={17} />
            <span>Asset Explorer</span>
          </a>
          <IconButton
            icon={Keyboard}
            label="Controls"
            hint="Game controls (?)"
            onClick={() => ask('controls')}
          >
            <span>Controls</span>
          </IconButton>
        </nav>
      </header>
      <main>
        <div ref={wrapper} className={'player' + (expanded ? ' expanded' : '')}>
          <div className="console" hidden={!session}>
            <div className="screen">
              <canvas
                width="320"
                height="200"
                tabIndex={0}
                aria-label="Curse of Enchantia"
                ref={canvas}
                className={mouse && running ? 'mouse' : !running ? 'playable' : ''}
                onPointerDown={pressCanvas}
                onPointerMove={session && point}
                onPointerUp={session && point}
                onPointerCancel={() => session?.pointer(160, 100, 0)}
                onContextMenu={(e) => e.preventDefault()}
              />
              {session && !ready && !running && !dialog && (
                <div className="overlay">
                  <button onClick={toggle}>
                    <Play fill="currentColor" />
                    {ended ? 'Play again' : 'Resume'}
                  </button>
                </div>
              )}
              {running && stage === 'intro' && (
                <button
                  className="skip"
                  onClick={() => {
                    session.skip = true
                    focus()
                  }}
                >
                  Skip intro <SkipForward size={15} />
                </button>
              )}
              <output className={message ? 'visible' : ''}>{message}</output>
            </div>
            {session && (
              <div className="toolbar">
                <IconButton
                  icon={running ? Pause : Play}
                  label={playLabel}
                  hint={playLabel + ' (Space)'}
                  onClick={toggle}
                  className="primary"
                >
                  <span>{playLabel}</span>
                </IconButton>
                <div className="volume">
                  <IconButton
                    icon={!volume ? VolumeX : volume < 0.5 ? Volume1 : Volume2}
                    label={volume ? 'Mute' : 'Unmute'}
                    onClick={() => {
                      changeVolume(volume ? 0 : lastVolume.current)
                      focus()
                    }}
                  />
                  <input
                    aria-label="Volume"
                    type="range"
                    min="0"
                    max="1"
                    step="0.01"
                    value={volume}
                    style={{ '--value': volume * 100 + '%' }}
                    onChange={(e) => changeVolume(+e.target.value)}
                  />
                </div>
                <div className="tools">
                  <IconButton
                    icon={Save}
                    label="Save checkpoint"
                    hint="Save checkpoint (F5)"
                    disabled={ready || ended}
                    onClick={save}
                  >
                    <span>Save</span>
                  </IconButton>
                  <IconButton
                    icon={FolderClock}
                    label="Load checkpoint"
                    hint={saved ? 'Load checkpoint (F9) · ' + saved : 'No checkpoint saved'}
                    disabled={!checkpoint}
                    onClick={restore}
                  >
                    <span>Load</span>
                  </IconButton>
                  <i />
                  <IconButton
                    icon={FastForward}
                    label="Change speed"
                    hint="Change playback speed"
                    onClick={changeSpeed}
                    className="speed"
                  >
                    {speed}×
                  </IconButton>
                  <IconButton
                    icon={RotateCcw}
                    label="Restart"
                    disabled={ready}
                    onClick={() => ask('restart')}
                  />
                  <IconButton
                    icon={expanded ? Minimize : Maximize}
                    label={expanded ? 'Exit fullscreen' : 'Fullscreen'}
                    hint="Toggle fullscreen (F)"
                    onClick={() => {
                      expand()
                      focus()
                    }}
                  />
                </div>
              </div>
            )}
          </div>
          {!session && (
            <section className="install">
              <img src={chest} alt="" />
              <h1>Curse of Enchantia</h1>
              {progress !== null ? (
                <>
                  <p>Loading original files…</p>
                  <progress value={progress} />
                </>
              ) : (
                <>
                  <p>
                    Choose your DOS game folder containing <b>CURSE.EXE</b> and <b>DATA</b>. Files stay on
                    this device.
                  </p>
                  {error && <p role="alert">{error}</p>}
                  <input
                    ref={picker}
                    type="file"
                    hidden
                    webkitdirectory=""
                    multiple
                    onChange={(e) => {
                      if (e.target.files.length) load([...e.target.files])
                      e.target.value = ''
                    }}
                  />
                  <IconButton
                    className="primary"
                    icon={FolderOpen}
                    label="Open game folder"
                    onClick={() => picker.current.click()}
                  >
                    Open game folder
                  </IconButton>
                </>
              )}
            </section>
          )}
          {session && running && <TouchPad session={session} />}
          {session && !expanded && (
            <div className="hints">
              {mouse ? (
                <>
                  <span>
                    <Mouse size={16} /> Left click to select
                  </span>
                  <span>Right click for actions</span>
                  <span>
                    <kbd>K</kbd> Keyboard
                  </span>
                </>
              ) : (
                <>
                  <span className="arrows">
                    <kbd>←</kbd>
                    <kbd>↑</kbd>
                    <kbd>↓</kbd>
                    <kbd>→</kbd> Move
                  </span>
                  <span>
                    <kbd>Enter</kbd> Select
                  </span>
                  <span>
                    <kbd>Esc</kbd> Actions
                  </span>
                  <span>
                    <kbd>Space</kbd> Pause
                  </span>
                </>
              )}
              <button onClick={() => ask('controls')}>
                All controls <ChevronRight size={14} />
              </button>
            </div>
          )}
          {dialog && (
            <Dialog type={dialog.type} close={() => close()} confirm={() => close(true)} saved={saved} />
          )}
        </div>
      </main>
    </>
  )
}
createRoot(document.getElementById('root')).render(<Player />)
