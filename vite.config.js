import { defineConfig } from 'vite'
import { readdir, readFile, access } from 'node:fs/promises'
import path from 'node:path'

// Development only. No imports of game files, so they never enter dist/.
export default defineConfig({
  base: './',
  build: { rollupOptions: { input: ['index.html', 'game.html'] } },
  server: { fs: { deny: ['.env', '.env.*', '*.{crt,pem}', '**/.git/**', '**/game/**'] } },
  plugins: [
    {
      name: 'enchantia-data',
      async configureServer(server) {
        const dir = path.resolve('game/DATA')
        const names = (await readdir(dir).catch(() => [])).filter((n) =>
          /^[a-z0-9_]+\.(map|spr|brd|dat|sfx|rs[1-5]|pal)$/i.test(n),
        )
        const exe = path.resolve('game/CURSE.EXE')
        if (
          await access(exe).then(
            () => true,
            () => false,
          )
        )
          names.push('CURSE.EXE')
        server.middlewares.use('/originals', async (req, res) => {
          const name = req.url.slice(1).split('?')[0]
          if (!name) {
            res.setHeader('Content-Type', 'application/json')
            return res.end(JSON.stringify(names))
          }
          if (!names.includes(name)) {
            res.statusCode = 404
            return res.end()
          }
          try {
            res.setHeader('Content-Type', 'application/octet-stream')
            res.end(await readFile(name === 'CURSE.EXE' ? exe : path.join(dir, name)))
          } catch {
            res.statusCode = 404
            res.end()
          }
        })
      },
    },
  ],
})
