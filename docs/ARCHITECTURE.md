# Architecture Map — Sunset Road

Quick reference for the single-file codebase in [`index.html`](../index.html) (1,182 lines).

## File Sections

| Lines | Section | Key Symbols / Elements |
|------:|---------|------------------------|
| 1–66 | HTML `<head>` & CSS | `#hud`, `#ctl`, `#menu`, `#main`, `#garage`, `#setS`, `#helpS`, RTL rules |
| 67–116 | DOM Structure | Score/dash gauges, touch wheel & pedals, menu/garage/settings/help overlays |
| 118–126 | External CDN Scripts | Three.js r128 + `CopyShader`, `LuminosityHighPassShader`, `GammaCorrectionShader`, `EffectComposer`, `MaskPass`, `ShaderPass`, `RenderPass`, `UnrealBloomPass` |
| 127–199 | i18n | `LANGS` (8 languages incl. `ar` RTL), `L` dictionary |
| 200–264 | Car Catalog & Stats | `RAW`, `CARS`, `SH` (shape definitions), `GR` (grip), `SN` (sound?), `COLS` (paint swatches) |
| 265–319 | Gauge SVG Helpers | `P`, `buildGauge` (`#speedo`, `#tach`) |
| 320–425 | Renderer, Lighting, TOD | `HASFX`, `TOD` (sunset/day/night), `buildEnv`, `setTOD`, `carLights`, `applySize`, `applyQ` |
| 426–530 | Environment & City | `winTex`, `SPAN`, `buildings`, `placeBuilding` |
| 531–679 | Procedural Car Builder | `extr`, `bodyGeo`, `makeWheel`, `rollWheels`, `makeCar` |
| 680–703 | Car Selection & Gears | `GM`, `GA`, `refreshCar`, `selectCar` |
| 704–725 | Traffic & Particles | `TI`, `respawn`, speedlines (`slGeo`), sparks (`spGeo`, `spark`) |
| 726–1182 | Audio, Input, Game Loop, UI Wiring | Driving physics, collisions, camera modes, menu/garage events, `requestAnimationFrame` loop |

## Safe Extension Points for MVP

- **Economy / Progression:** Add a single versioned `localStorage` save object (e.g., `sunset_road_save_v1`) storing `{ best, coins, ownedCars, supporterUnlocked }`.
- **Car Locks:** In the garage card renderer and `selectCar` / play handler, check whether a car is starter/free, owned via coins, or unlocked via supporter status.
- **Monetization Hook:** Add a config constant at the top of the inline script (e.g., `const PAY_URL = '';`) so payment links can be swapped without touching UI logic.
- **Share / Viral Loop:** Hook into the crash/game-over screen (`#msg`) to add a "Share Score" button using `navigator.share` with clipboard fallback.
- **Metadata / PWA:** Add OpenGraph `<meta>` tags, favicon, and `manifest.json` in `<head>` for better social previews and mobile home-screen installs.

## Notes on Refactoring

Do **not** split `index.html` into ES modules until after the MVP is live and making money, unless the single file becomes a concrete blocker. Keeping it self-contained makes Itch.io uploads, static hosting, and portal submissions effortless.
