import { createRuntime } from './runtime.js'

const dataFile = /^[a-z0-9_]+\.(map|spr|brd|dat|sfx|rs[1-5]|pal)$/i

async function fetchBytes(path) {
  const response = await fetch(path)
  if (!response.ok) throw new Error('Could not read ' + path)
  return new Uint8Array(await response.arrayBuffer())
}

async function originals(selection, progress) {
  const sources = new Map()
  if (selection) {
    for (const file of selection) {
      // Only read the installation root and DATA. Some installations also
      // contain a large disc image or another copy in a nested directory.
      const parts = file.webkitRelativePath.toUpperCase().split('/').slice(1)
      const name = parts.at(-1)
      if (
        (parts.length === 1 && ['CURSE.EXE', 'CURSE.SAV'].includes(name)) ||
        (parts.length === 2 && parts[0] === 'DATA' && dataFile.test(name))
      ) {
        if (file.size > 1048576) throw new Error('Unexpected size for ' + name)
        sources.set(name, async () => new Uint8Array(await file.arrayBuffer()))
      }
    }
  } else {
    if (!import.meta.env.DEV) return
    const names = await fetch('./originals/').then((r) => r.json())
    if (!names.includes('CURSE.EXE')) return
    for (const name of names) {
      sources.set(name.toUpperCase(), () => fetchBytes('./originals/' + name))
    }
  }
  if (!sources.has('CURSE.EXE')) throw new Error('Choose the parent folder containing CURSE.EXE and DATA.')
  const files = new Map()
  const queue = [...sources]
  async function load() {
    while (queue.length) {
      const [name, read] = queue.shift()
      files.set(name, await read())
      progress(files.size / sources.size)
    }
  }
  await Promise.all(Array.from({ length: 8 }, load))
  return files
}

// A transaction is successful only once the write is committed.
function store(key, value) {
  return new Promise((resolve, reject) => {
    const request = indexedDB.open('enchantia-player', 1)
    request.onupgradeneeded = () => request.result.createObjectStore('saves')
    request.onerror = () => reject(request.error)
    request.onsuccess = () => {
      const db = request.result
      const tx = db.transaction('saves', value ? 'readwrite' : 'readonly')
      const table = tx.objectStore('saves')
      const op = value ? table.put(value, key) : table.get(key)
      tx.oncomplete = () => resolve(op.result)
      tx.onabort = () => reject(tx.error)
      db.close()
    }
  })
}
export const saveCheckpoint = (data) => store('checkpoint', data)
export const saveSlots = (bytes) => store('CURSE.SAV', bytes)

export async function openGame(selection, progress) {
  const files = await originals(selection, progress)
  if (!files) return
  const [checkpoint, slots] = await Promise.all([store('checkpoint'), store('CURSE.SAV')]).catch(() => [])
  if (slots) files.set('CURSE.SAV', slots)
  const bytes = await fetchBytes(new URL('./engine.wasm', import.meta.url))
  const game = await createRuntime(bytes, files)
  return { game, checkpoint }
}
