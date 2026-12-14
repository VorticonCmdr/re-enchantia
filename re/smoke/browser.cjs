// Optional browser smoke test. Both servers are local and supplied by the caller.
const { chromium } = require(process.env.ENCHANTIA_PLAYWRIGHT || 'playwright')
const { mkdirSync } = require('node:fs')
const assert = require('node:assert/strict')
const path = require('node:path')
;(async () => {
  const ports = process.argv.slice(2)
  if (ports.length !== 2 || !ports.every((p) => /^\d+$/.test(p)))
    throw new Error('Usage: node re/smoke/browser.cjs DEV_PORT PREVIEW_PORT')
  mkdirSync('re/work/browser', { recursive: true })
  const b = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true })
  const errors = []
  try {
    for (const mode of ['dev', 'static', 'mobile']) {
      const mobile = mode === 'mobile'
      const p = await b.newPage({
        viewport: mobile ? { width: 390, height: 844 } : { width: 1280, height: 840 },
        isMobile: mobile,
        hasTouch: mobile,
      })
      const button = (name) => p.getByRole('button', { name, exact: true }).first()
      const shot = async (label) => p.screenshot({ path: 're/work/browser/' + mode + '-' + label + '.png' })
      p.on('pageerror', (e) => {
        errors.push(e.message)
        console.log('error', e.message)
      })
      p.on('console', (m) => {
        if (['warning', 'error'].includes(m.type())) console.log(m.text().slice(0, 200))
      })
      p.setDefaultTimeout(12000)
      const base = 'http://127.0.0.1:' + ports[mode === 'static' ? 1 : 0] + '/'
      try {
        await p.goto(base + 'index.html')
        await p.getByRole('link', { name: 'Play game' }).click()
        if (mode === 'static') {
          await button('Open game folder').waitFor()
          await shot('install')
          await p.locator('input[type=file]').setInputFiles(path.resolve('game'))
        }
        await button('Play game').waitFor()
        await p.waitForTimeout(130)
        await shot('title')
        console.log(mode, 'loaded', await p.locator('canvas').boundingBox())
        await button('Mute').click()
        await button('Unmute').click()
        for (const speed of ['2×', '0.5×', '1×']) {
          await button('Change speed').click()
          assert.equal(await button('Change speed').textContent(), speed)
        }
        await button('Play game').click()
        await button('Skip intro').click()
        await button('Skip intro').waitFor({ state: 'hidden' })
        await p.waitForTimeout(950)
        await shot('cell')
        if (mobile) await button('Actions').tap()
        else await p.keyboard.press('Escape')
        await p.waitForTimeout(320)
        await shot('actions')
        const icon = () =>
          p.locator('canvas').evaluate((canvas) => {
            const rgba = canvas.getContext('2d').getImageData(164, 7, 18, 11).data
            return Array.from(rgba)
          })
        const bar = await icon()
        await button('Save checkpoint').click()
        await p.getByText('Checkpoint saved').waitFor()
        await button('Fullscreen').click()
        await button('Exit fullscreen').waitFor()
        assert(await p.locator('.player.expanded').isVisible())
        console.log(
          'Fullscreen mode',
          await p.evaluate(() => (document.fullscreenElement ? 'native' : 'fallback')),
        )
        await shot('fullscreen')
        await button('Exit fullscreen').click()
        if (mobile) {
          await p.setViewportSize({ width: 844, height: 390 })
          await shot('landscape')
        }
        await button('Pause').click()
        await button('Resume').waitFor()
        await button('Controls').click()
        await button('Close').click()
        await button('Restart').click()
        await p.locator('dialog').getByText('Restart', { exact: true }).click()
        await button('Play game').waitFor()
        await p.reload()
        if (mode === 'static') {
          await button('Open game folder').waitFor()
          await p.locator('input[type=file]').setInputFiles(path.resolve('game'))
        }
        await button('Load checkpoint').click()
        await p.getByText('Checkpoint loaded').waitFor()
        await p.waitForTimeout(300)
        await shot('restored')
        assert.deepEqual(await icon(), bar)
        console.log(mode, 'checkpoint restored')
      } catch (e) {
        console.log((await p.locator('body').innerText()).slice(0, 350))
        await shot('failed')
        throw e
      }
      await p.close()
    }
    assert.deepEqual(errors, [])
  } finally {
    await b.close()
  }
})()
