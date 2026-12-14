import React, { useEffect, useRef, useState } from 'react'
import { createRoot } from 'react-dom/client'
import {
  Archive,
  ArrowDownWideNarrow,
  AudioLines,
  ChevronDown,
  ChevronRight,
  CircleHelp,
  FolderOpen,
  Gamepad2,
  Grid2X2,
  Image,
  Keyboard,
  List,
  Map as MapIcon,
  Menu,
  Music2,
  Palette,
  PersonStanding,
  Search,
  Shapes,
  SquareDashed,
  Star,
  X,
} from 'lucide-react'
import { library, types, typeOf } from './library'
import { Pixels, Thumbnail } from './art'
import { Inspector } from './inspector'
import chest from '../chest.svg'
import './style.css'

const icons = [MapIcon, Shapes, PersonStanding, Image, Palette, AudioLines, Music2, SquareDashed]
const all = 'All assets',
  favorites = 'Favorites'
const sections = [[all, Archive], [favorites, Star], ...types.map((type, i) => [type, icons[i]])]
const orders = ['Default order', 'Name A–Z', 'Name Z–A', 'Largest first', 'Smallest first']
const sorters = [
  null,
  (a, b) => a.name.localeCompare(b.name),
  (a, b) => b.name.localeCompare(a.name),
  (a, b) => b.bytes.length - a.bytes.length,
  (a, b) => a.bytes.length - b.bytes.length,
]
const size = (n) => (n / 1048576).toFixed(1) + ' MB'

function remembered(key, initial) {
  try {
    return JSON.parse(localStorage.getItem('enchantia:' + key)) ?? initial
  } catch {
    return initial
  }
}
function useSetting(key, initial) {
  const [value, set] = useState(() => remembered(key, initial))
  useEffect(() => {
    try {
      localStorage.setItem('enchantia:' + key, JSON.stringify(value))
    } catch {}
  }, [value, key])
  return [value, set]
}

async function fromDisk() {
  if (!import.meta.env.DEV) return []
  const names = await (await fetch('./originals/')).json()
  const raw = new Map()
  await Promise.all(
    names.map(async (name) => {
      const response = await fetch('./originals/' + encodeURIComponent(name))
      if (response.ok) raw.set(name.toUpperCase(), new Uint8Array(await response.arrayBuffer()))
    }),
  )
  return library(raw)
}

async function fromFolder(files) {
  const raw = new Map()
  for (const f of files) {
    const name = f.name.toUpperCase()
    if (
      !/^[A-Z0-9_]{1,8}\.[A-Z0-9]{3}$/.test(name) ||
      (!typeOf(name) && name !== 'CURSE.EXE') ||
      f.size > 1024 * 1024
    )
      continue
    raw.set(name, new Uint8Array(await f.arrayBuffer()))
  }
  if (![...raw.keys()].some(typeOf))
    throw Error('No supported game assets found. Select the DATA folder from Curse of Enchantia.')
  return library(raw)
}

function Favorite({ asset, stars, toggle }) {
  const isOn = stars.includes(asset.name)
  const label = isOn ? 'Remove from favorites' : 'Add to favorites'
  return (
    <button
      className={'icon star' + (isOn ? ' saved' : '')}
      aria-pressed={isOn}
      aria-label={label + ' · ' + asset.name}
      title={label}
      onClick={() => toggle(asset.name)}
    >
      <Star size={18} fill={isOn ? 'currentColor' : 'none'} />
    </button>
  )
}

function Help({ close }) {
  const dialog = useRef()
  useEffect(() => {
    dialog.current.showModal()
  }, [])
  return (
    <dialog
      className="help"
      ref={dialog}
      onCancel={close}
      onClick={(e) => {
        if (e.target === dialog.current) close()
      }}
    >
      <div>
        <button className="icon close" onClick={close} aria-label="Close help">
          <X />
        </button>
        <h2>Exploring Enchantia</h2>
        <p>
          Browse the original DOS files from Curse of Enchantia. Open a file to zoom in, step through
          frames, play audio or download a copy.
        </p>
        <p>
          Use <b>Open folder</b> with a DATA directory or the game folder containing CURSE.EXE for room
          layouts. Files are decoded in your browser. Only favorites and display settings are saved on
          this device.
        </p>
        <h3>
          <Keyboard size={18} /> Keyboard shortcuts
        </h3>
        {Object.entries({
          'Search all files': '⌘ / Ctrl + K',
          'Open selected file': 'Enter',
          'Previous or next file': '←   →',
          'Toggle favorite in viewer': 'F',
          'Close viewer or clear search': 'Esc',
        }).map(([label, key]) => (
          <div className="shortcut" key={label}>
            {label}
            <kbd>{key}</kbd>
          </div>
        ))}
      </div>
    </dialog>
  )
}

function App() {
  const [assets, setAssets] = useState([])
  const [loading, setLoading] = useState(true)
  const [error, setError] = useState('')
  const [section, setSection] = useState('Maps')
  const [query, setQuery] = useState('')
  const [stars, setStars] = useSetting('favorites', [])
  const [list, setList] = useSetting('list', false)
  const [scale, setScale] = useSetting('size', 1)
  const [sort, setSort] = useState(0)
  const [selected, select] = useState(null)
  const [help, setHelp] = useState(false)
  const [drawer, setDrawer] = useState(false)
  const initialHash = useRef(location.hash),
    folder = useRef(),
    search = useRef(),
    main = useRef()
  const activeSection = query.trim() ? all : section
  const saved = assets.filter((a) => stars.includes(a.name))
  const filtered = assets.filter((a) => {
    if (activeSection === favorites) return stars.includes(a.name)
    if (activeSection !== all) return a.type === activeSection
    return query
      .toLowerCase()
      .trim()
      .split(/\s+/)
      .every((t) => (a.name + ' ' + a.title + ' ' + a.type).toLowerCase().includes(t))
  })
  if (sort) filtered.sort(sorters[sort])
  const brad = assets.find((a) => a.name === 'STD.BRD')
  function toggle(name) {
    setStars((s) => (s.includes(name) ? s.filter((n) => n !== name) : [...s, name]))
  }
  function changeSection(next) {
    setQuery('')
    setDrawer(false)
    setSection(next)
    select(null)
  }
  async function load(data) {
    setLoading(true)
    setError('')
    try {
      const next = await data
      setAssets(next)
      changeSection(next.some((a) => a.type === 'Maps') ? 'Maps' : all)
      const linked = next.find((a) => a.name === initialHash.current.slice(1))
      initialHash.current = ''
      if (linked) {
        setSection(linked.type)
        select(linked)
      }
    } catch (e) {
      setError(e.message)
    } finally {
      setLoading(false)
    }
  }
  useEffect(() => {
    load(fromDisk())
  }, [])
  useEffect(() => {
    const url = location.pathname + location.search + (selected ? '#' + selected.name : '')
    history.replaceState(null, '', url)
  }, [selected])
  useEffect(() => {
    main.current.scrollTop = 0
  }, [section, query, sort, assets])
  useEffect(() => {
    function key(e) {
      if (selected || help) return
      if (
        (e.key === 'k' && (e.metaKey || e.ctrlKey)) ||
        (e.key === '/' && e.target !== search.current)
      ) {
        e.preventDefault()
        search.current.focus()
        search.current.select()
      }
      if (e.key === 'Escape') {
        setDrawer(false)
        setQuery('')
        search.current.blur()
      }
    }
    window.addEventListener('keydown', key)
    return () => window.removeEventListener('keydown', key)
  }, [selected, help])
  const choose = () => folder.current.click()
  return (
    <>
      <header>
        <button className="icon hamburger" aria-label="Show library" onClick={() => setDrawer(!drawer)}>
          <Menu />
        </button>
        <button className="brand" onClick={() => changeSection('Maps')}>
          <img src={chest} alt="" />
          Enchantia
        </button>
        <span className="subtitle">Asset Explorer</span>
        <div className="search">
          <Search size={18} />
          <input
            ref={search}
            placeholder="Search assets…"
            aria-label="Search all assets"
            value={query}
            onChange={(e) => setQuery(e.target.value)}
          />
          {query ? (
            <button className="icon" aria-label="Clear search" onClick={() => setQuery('')}>
              <X size={15} />
            </button>
          ) : (
            <kbd>{navigator.platform.includes('Mac') ? '⌘ K' : 'Ctrl K'}</kbd>
          )}
        </div>
        <input
          type="file"
          hidden
          ref={folder}
          webkitdirectory=""
          multiple
          onChange={(e) => {
            if (e.target.files.length) load(fromFolder([...e.target.files]))
            e.target.value = ''
          }}
        />
        <a className="button play-link" href="./game.html" aria-label="Play game" title="Play game">
          <Gamepad2 size={18} />
          <span>Play</span>
        </a>
        <button
          className="button open"
          onClick={choose}
          disabled={loading}
          title="Open game DATA folder"
          aria-label="Open folder"
        >
          <FolderOpen size={17} />
          <span>Open folder</span>
        </button>
        <button
          className="icon helpbtn"
          title="Help & shortcuts"
          aria-label="Help & shortcuts"
          onClick={() => setHelp(true)}
        >
          <CircleHelp size={20} />
        </button>
      </header>
      <div className="workspace">
        {drawer && (
          <button className="scrim" onClick={() => setDrawer(false)} aria-label="Close library" />
        )}
        <aside className={drawer ? 'shown' : ''}>
          <nav>
            {sections.map(([key, Icon], index) => (
              <React.Fragment key={key}>
                {index === 0 && <h3>Library</h3>}
                {index === 2 && <h3>Asset types</h3>}
                <button
                  aria-current={activeSection === key ? 'page' : undefined}
                  onClick={() => changeSection(key)}
                >
                  <Icon size={18} />
                  {key}
                  <span>
                    {key === all
                      ? assets.length
                      : key === favorites
                        ? saved.length
                        : assets.filter((a) => a.type === key).length}
                  </span>
                </button>
              </React.Fragment>
            ))}
          </nav>
          {!!assets.length && (
            <div className="source">
              {brad?.frames && (
                <Pixels frame={brad.frames[1] || brad.frames[0]} palette={brad.palette} />
              )}
              <div className="game">Curse of Enchantia</div>
              <div className="edition">Core Design · 1992</div>
              <div className="status">
                <i />
                {assets.length} files loaded
                <span>{size(assets.reduce((s, a) => s + a.bytes.length, 0))}</span>
              </div>
            </div>
          )}
        </aside>
        <main ref={main}>
          {error && (
            <div role="alert">
              {error}
              <button onClick={() => setError('')} className="icon" aria-label="Dismiss">
                <X size={16} />
              </button>
            </div>
          )}
          {loading ? (
            <div className="empty">
              <img src={chest} alt="" />
              Reading game files…
            </div>
          ) : !assets.length ? (
            <div className="empty">
              <img src={chest} alt="" />
              <h1>Curse of Enchantia</h1>
              <p>
                Open the DOS game folder with DATA and CURSE.EXE for complete room layouts, or select
                DATA alone. Files stay on this device.
              </p>
              <button className="button" onClick={choose}>
                <FolderOpen size={18} />
                Open folder
              </button>
            </div>
          ) : (
            <>
              <div className="toolbar">
                <h1>
                  {query.trim() ? 'Search results' : section} <span>{filtered.length}</span>
                </h1>
                {!list && (
                  <label className="scale">
                    <Grid2X2 size={14} />
                    <input
                      type="range"
                      min="0"
                      max="2"
                      step="1"
                      value={scale}
                      onChange={(e) => setScale(+e.target.value)}
                      aria-label="Thumbnail size"
                      title="Thumbnail size"
                    />
                    <Grid2X2 size={20} />
                  </label>
                )}
                <label className="sort">
                  <ArrowDownWideNarrow size={16} />
                  {orders[sort]}
                  <ChevronDown size={15} />
                  <select
                    aria-label="Sort assets"
                    value={sort}
                    onChange={(e) => setSort(+e.target.value)}
                  >
                    {orders.map((order, i) => (
                      <option key={i} value={i}>
                        {order}
                      </option>
                    ))}
                  </select>
                </label>
                <div className="switch">
                  {[Grid2X2, List].map((Icon, i) => (
                    <button
                      className="icon"
                      key={i}
                      aria-label={i ? 'List view' : 'Grid view'}
                      title={i ? 'List view' : 'Grid view'}
                      aria-pressed={list === !!i}
                      onClick={() => setList(!!i)}
                    >
                      <Icon size={17} />
                    </button>
                  ))}
                </div>
              </div>
              {filtered.length > 0 ? (
                <div className={list ? 'list' : 'grid scale' + scale}>
                  {filtered.map((a) => (
                    <article key={a.name}>
                      <button
                        className="asset"
                        onClick={() => select(a)}
                        aria-label={'Inspect ' + a.name}
                      >
                        <div className={'thumb ' + a.type.split(' ')[0]}>
                          <Thumbnail asset={a} />
                        </div>
                        <div className="caption">
                          <strong>{a.title}</strong>
                          <div>
                            <span>{a.name}</span>
                            <b>·</b>
                            {a.error ? 'Unavailable' : a.info}
                          </div>
                        </div>
                        {list && (
                          <>
                            <span className="filetype">{a.type}</span>
                            <span className="filesize">{(a.bytes.length / 1024).toFixed(1)} KB</span>
                          </>
                        )}
                      </button>
                      <Favorite asset={a} stars={stars} toggle={toggle} />
                    </article>
                  ))}
                </div>
              ) : (
                <div className="empty">
                  {section === favorites && !query ? <Star /> : <Search />}
                  <h2>{section === favorites && !query ? 'No favorites yet' : 'No matching assets'}</h2>
                  <p>
                    {section === favorites && !query
                      ? 'Select the star on any asset to save it here.'
                      : 'Try another filename or asset type.'}
                  </p>
                  <button className="button" onClick={() => changeSection(all)}>
                    Browse all assets <ChevronRight size={16} />
                  </button>
                </div>
              )}
            </>
          )}
        </main>
      </div>
      {selected && (
        <Inspector {...{ asset: selected, assets, filtered, select, stars, toggle, Favorite }} />
      )}
      {help && <Help close={() => setHelp(false)} />}
    </>
  )
}
createRoot(document.querySelector('#root')).render(<App />)
