export const stages = ['boot', 'logo', 'title', 'intro', 'room', 'ended']

export async function createRuntime(bytes, files) {
  const { instance } = await WebAssembly.instantiate(bytes)
  const api = instance.exports
  function buffer(size) {
    const ptr = api.staging(size)
    return new Uint8Array(api.memory.buffer, ptr, size)
  }
  function check(length) {
    if (length) throw new Error(new TextDecoder().decode(buffer(length)))
  }
  function boot() {
    for (const [name, data] of files) {
      const label = new TextEncoder().encode(name)
      const input = buffer(label.length + data.length)
      input.set(label)
      input.set(data, label.length)
      check(api.add_file(label.length))
    }
    check(api.boot())
  }

  boot()
  return {
    boot,
    get stage() {
      return stages[api.stage()]
    },
    get room() {
      return api.room()
    },
    get mouse() {
      return Boolean(api.using_mouse())
    },
    get naming() {
      return Boolean(api.naming())
    },
    key: api.key,
    release: api.release,
    pointer: api.pointer,
    tick() {
      check(api.tick())
    },
    // Borrowed views are valid until the next call into wasm.
    frame() {
      const ptr = api.frame()
      return new Uint8ClampedArray(api.memory.buffer, ptr, 320 * 200 * 4)
    },
    samples() {
      const ptr = api.samples()
      return new Float32Array(api.memory.buffer, ptr, 630)
    },
    snapshot() {
      return buffer(api.snapshot()).slice()
    },
    restore(bytes) {
      buffer(bytes.length).set(bytes)
      check(api.restore())
    },
    takeSave() {
      const size = api.take_save()
      if (!size) return
      const data = buffer(size).slice()
      files.set('CURSE.SAV', data)
      return data
    },
  }
}
