import { execFileSync } from 'node:child_process'
import { copyFileSync, existsSync, readFileSync, writeFileSync } from 'node:fs'
import { dirname, join } from 'node:path'

copyFileSync('LICENSE', 'dist/LICENSE.txt')
const notices = new Map()
function include(name, file) {
  const text = readFileSync(file, 'utf8').trim()
  if (!notices.has(text)) notices.set(text, [])
  notices.get(text).push(name)
}

const lock = JSON.parse(readFileSync('package-lock.json', 'utf8'))
for (const [dir, pkg] of Object.entries(lock.packages)) {
  if (!dir || pkg.dev) continue
  include(dir.replace(/^node_modules\//, '') + '@' + pkg.version, join(dir, 'LICENSE'))
}

const metadata = execFileSync('cargo', ['metadata', '--locked', '--format-version', '1'])
for (const pkg of JSON.parse(metadata).packages) {
  if (!pkg.source) continue
  const dir = dirname(pkg.manifest_path)
  const name = pkg.name + '@' + pkg.version
  const mit = join(dir, 'LICENSE-MIT')
  include(name, existsSync(mit) ? mit : join(dir, 'LICENSE'))
  const unicode = join(dir, 'LICENSE-UNICODE')
  if (existsSync(unicode)) include(name, unicode)
}

writeFileSync('dist/THIRD-PARTY.txt',
  [...notices].map(([text, names]) => names.join(', ') + '\n\n' + text).join('\n\n-----\n\n') + '\n')
