import React, { useEffect, useRef, useState } from 'react'
import { Download, Pause, Play, Repeat } from 'lucide-react'
import { Timeline } from './art'
import { wav, midi, save, synth } from './media'

const seconds = (t) => Math.floor(t / 60) + ':' + (t % 60).toFixed(2).padStart(5, '0')

export function Player({ asset: a }) {
  const [clip, setClip] = useState(0)
  const [rate, setRate] = useState(a.music ? 120 : a.rates[0])
  const [playing, setPlaying] = useState(false)
  const [loop, setLoop] = useState(false)
  const [position, setPosition] = useState(0)
  const [error, setError] = useState('')
  const player = useRef(null)
  if (!player.current) player.current = new Audio()
  const cache = useRef()
  const duration = a.music ? a.music.ticks / (2 * rate) : a.clips[clip].length / rate
  const label = a.name + '-' + (clip + 1)
  function stop() {
    player.current.pause()
    setPlaying(false)
  }
  function reset() {
    stop()
    cache.current = null
    setPosition(0)
  }
  useEffect(() => {
    const audio = player.current
    let frame
    const update = () => {
      if (!audio.paused) setPosition(audio.currentTime)
      frame = requestAnimationFrame(update)
    }
    audio.onplay = () => {
      setPlaying(true)
      update()
    }
    audio.onpause = () => {
      cancelAnimationFrame(frame)
      setPlaying(false)
    }
    audio.onended = () => setPosition(0)
    return () => {
      cancelAnimationFrame(frame)
      audio.onplay = audio.onpause = audio.onended = null
      audio.pause()
      URL.revokeObjectURL(audio.src)
    }
  }, [])
  async function play() {
    if (playing) return stop()
    try {
      const audio = player.current
      if (!cache.current) {
        let blob
        if (a.music) {
          const track = synth(a.music, rate)
          const data = Uint8Array.from(track.pcm, (x) =>
            Math.max(0, Math.min(255, Math.round(128 + x * 127))),
          )
          blob = wav(data, track.rate)
        } else blob = wav(a.clips[clip], rate)
        URL.revokeObjectURL(audio.src)
        audio.src = URL.createObjectURL(blob)
        cache.current = blob
      }
      audio.loop = loop
      audio.currentTime = position >= duration ? 0 : position
      await audio.play()
    } catch (e) {
      if (e.name !== 'AbortError') setError(e.message)
    }
  }
  function seek(t) {
    setPosition(t)
    if (cache.current) player.current.currentTime = t
  }
  return (
    <section className="audio">
      <div className="sound-header">
        <h2>{a.music ? 'Sequence preview' : 'Sample ' + (clip + 1)}</h2>
        <select
          aria-label={a.music ? 'Tempo' : 'Sample rate'}
          value={rate}
          onChange={(e) => {
            reset()
            setRate(+e.target.value)
          }}
        >
          {(a.music
            ? [60, 80, 100, 120, 140, 160, 180]
            : [4000, 6024, 7042, 8000, 8547, 9009, 9524, 10000, 11025, 12048, 22050, 23256]
          ).map((n) => (
            <option key={n} value={n}>
              {n} {a.music ? 'BPM' : 'Hz'}
            </option>
          ))}
        </select>
      </div>
      <div className="timeline">
        <Timeline asset={a} clip={clip} />
        <div style={{ width: (position / duration) * 100 + '%' }} />
        <input
          type="range"
          min="0"
          max={duration}
          step="0.001"
          value={position}
          aria-label="Seek"
          onChange={(e) => seek(+e.target.value)}
        />
      </div>
      <div className="transport">
        <button className="button play" onClick={play}>
          {playing ? <Pause size={15} /> : <Play size={15} />}
          {playing ? 'Pause' : 'Play'}
        </button>
        <button
          className="icon"
          aria-label="Loop"
          aria-pressed={loop}
          onClick={() => {
            player.current.loop = !loop
            setLoop(!loop)
          }}
        >
          <Repeat size={16} />
        </button>
        <span className="mono">
          {seconds(position)} / {seconds(duration)}
        </span>
        <button
          className="button"
          onClick={() =>
            a.music
              ? save(midi(a.music, rate), a.name + '.mid')
              : save(wav(a.clips[clip], rate), label + '.wav')
          }
        >
          <Download size={15} />
          {a.music ? 'MIDI' : 'WAV'}
        </button>
      </div>
      {error && <p role="alert">{error}</p>}
      {a.music ? (
        <p>
          Approximate synthesized playback. Tempo is adjustable. The MIDI export preserves the original
          notes, channels and program numbers.
        </p>
      ) : (
        <div className="clips">
          {a.clips.map((sample, i) => (
            <button
              key={i}
              aria-pressed={clip === i}
              onClick={() => {
                reset()
                setClip(i)
                setRate(a.rates[i])
              }}
            >
              Sample {i + 1}
              <small>{(sample.length / a.rates[i]).toFixed(2)} s</small>
            </button>
          ))}
        </div>
      )}
    </section>
  )
}
