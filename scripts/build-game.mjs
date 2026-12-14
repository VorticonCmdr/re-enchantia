import { spawnSync } from 'node:child_process'
import { copyFileSync } from 'node:fs'
import { join } from 'node:path'

const target = 'wasm32-unknown-unknown'
const build = spawnSync('cargo', ['build', '--locked', '--release', '--target', target, '-p', 'enchantia'], {
  stdio: 'inherit',
})
if (build.error) throw build.error
if (build.status !== 0) process.exit(build.status ?? 1)
copyFileSync(
  join(process.env.CARGO_TARGET_DIR || 'target', target, 'release/enchantia.wasm'),
  'web/engine.wasm',
)
