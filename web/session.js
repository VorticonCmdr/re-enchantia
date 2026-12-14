import { saveSlots } from './files.js'

class Sound {
  volume = 0.65
  next = 0
  start() {
    if (!this.context) {
      this.context = new AudioContext()
      this.gain = this.context.createGain()
      this.gain.connect(this.context.destination)
      this.setVolume(this.volume)
    }
    return this.context.resume()
  }
  setVolume(value) {
    this.volume = value
    if (this.gain) this.gain.gain.value = value
  }
  stop() {
    this.gain?.disconnect()
    if (this.context) {
      this.gain = this.context.createGain()
      this.gain.connect(this.context.destination)
      this.setVolume(this.volume)
    }
    this.next = 0
  }
  push(samples, speed) {
    const ctx = this.context
    if (!ctx || !this.volume || ctx.state !== 'running') return
    const buffer = ctx.createBuffer(1, samples.length, 44100)
    buffer.copyToChannel(samples, 0)
    const source = ctx.createBufferSource()
    source.buffer = buffer
    source.playbackRate.value = speed
    source.connect(this.gain)
    if (this.next < ctx.currentTime || this.next > ctx.currentTime + 0.2) this.next = ctx.currentTime + 0.055
    source.start(this.next)
    this.next += buffer.duration / speed
  }
}

// Fixed-step simulation. Input edges are retained for at least one game
// update, even if a tap begins and ends between browser animation frames.
export class Session {
  sound = new Sound()
  speed = 1
  running = false
  keys = new Map()
  ticks = 0
  mouse = { x: 160, y: 100, buttons: 0 }
  constructor(game, canvas, onChange, notify) {
    this.game = game
    this.ctx = canvas.getContext('2d', { alpha: false })
    this.image = this.ctx.createImageData(320, 200)
    this.onChange = onChange
    this.notify = notify
    this.title()
  }
  title() {
    // Let the game load its own palette, music and title graphics.
    let sent = false
    for (let i = 0; i < 250 && this.game.stage !== 'title'; i++) {
      this.game.tick()
      if (this.game.stage === 'logo' && !sent) {
        this.game.key(1, true)
        sent = true
      }
    }
    if (this.game.stage !== 'title') throw new Error('Could not load the title. Check the original files.')
    this.game.release()
    this.ready = true
    this.paint()
  }
  paint() {
    this.image.data.set(this.game.frame())
    this.ctx.putImageData(this.image, 0, 0)
    const { stage, mouse } = this.game
    const state = { stage, mouse, ready: this.ready, running: this.running }
    const id = JSON.stringify(state)
    if (this.lastState !== id) this.onChange(state)
    this.lastState = id
  }
  restart() {
    this.pause()
    this.game.boot()
    this.title()
  }
  start(loadSlots = false) {
    if (this.running) return
    if (this.game.stage === 'ended') this.restart()
    try {
      this.sound.start().catch(() => this.notify('Audio unavailable'))
    } catch {
      this.notify('Audio unavailable')
    }
    this.running = true
    if (this.ready) {
      this.ready = false
      this.tap(loadSlots ? 1 : 28)
    }
    this.last = performance.now()
    this.elapsed = 0
    this.paint()
    this.request = requestAnimationFrame(this.run)
  }
  pause() {
    cancelAnimationFrame(this.request)
    this.running = false
    this.game.release()
    this.keys.clear()
    this.mouse.buttons = 0
    this.skip = false
    this.sound.stop()
    this.paint()
  }
  restore(data) {
    this.pause()
    this.game.restore(data)
    this.ready = false
    this.paint()
  }
  down(scan) {
    if (!this.running) return
    this.keys.set(scan, { start: this.ticks })
    this.game.key(scan, true)
  }
  up(scan) {
    const key = this.keys.get(scan)
    if (key) key.released = true
  }
  tap(scan) {
    this.down(scan)
    this.up(scan)
  }
  pointer(x, y, buttons) {
    if (!this.running || this.game.stage !== 'room') return
    if (buttons && !this.game.mouse && !this.mouse.buttons) this.tap(50)
    if (buttons && !this.mouse.buttons) this.mouse.until = this.ticks + 8
    Object.assign(this.mouse, { x, y, buttons })
    if (buttons || !(this.mouse.until > this.ticks)) this.game.pointer(x, y, buttons)
  }
  step() {
    this.ticks++
    if (this.skip) {
      if (this.game.stage !== 'intro') this.skip = false
      else this.game.key(57, true)
    }
    this.game.tick()
    if (this.skip) this.game.key(57, false)
    for (const [scan, key] of this.keys) {
      if (key.released && this.ticks - key.start >= 7) {
        this.game.key(scan, false)
        this.keys.delete(scan)
      }
    }
    if (this.mouse.until === this.ticks) {
      const { x, y, buttons } = this.mouse
      this.game.pointer(x, y, buttons)
    }
    const save = this.game.takeSave()
    if (save) saveSlots(save).catch(() => this.notify('Slot saved for this session only'))
  }
  run = (now) => {
    try {
      this.elapsed += Math.min(Math.max(0, now - this.last), 120) * 0.07 * this.speed
      this.last = now
      const count = Math.floor(this.elapsed)
      this.elapsed -= count
      if (count) {
        const samples = new Float32Array(count * 630)
        for (let i = 0; i < count; i++) {
          this.step()
          samples.set(this.game.samples(), i * 630)
        }
        this.sound.push(samples, this.speed)
        if (this.game.stage === 'ended') return this.pause()
        this.paint()
      }
      this.request = requestAnimationFrame(this.run)
    } catch (error) {
      this.pause()
      this.notify(error.message + ' · Restart or load a checkpoint')
    }
  }
}
