<div align="center">

<img src="icons/icon-192.png" width="96" height="96" alt="Sunset Road icon" />

# Sunset Road

**A 3D endless highway racer with 50 procedural cars, bloom post-processing, and 8 languages — packed into a single 100 KB HTML file.**

[![Play Live](https://img.shields.io/badge/▶_PLAY_LIVE-Sunset_Road-ff8a4c?style=for-the-badge)](https://akif-ozkan.github.io/sunset-road/)
[![Play on itch.io](https://img.shields.io/badge/itch.io-Sunset_Road-FA5C5C?style=for-the-badge&logo=itch.io&logoColor=white)](https://akif-ozkan.itch.io/sunset-road)
[![Three.js](https://img.shields.io/badge/Three.js-r128-000000?style=for-the-badge&logo=three.js)](https://threejs.org/)
[![Single File](https://img.shields.io/badge/Zero_Build-~100_KB_HTML-ffd27a?style=for-the-badge)](index.html)
[![License: MIT](https://img.shields.io/badge/License-MIT-e8456b?style=for-the-badge)](LICENSE)

[**Play Now**](https://akif-ozkan.github.io/sunset-road/) · [**Report Bug**](https://github.com/akif-ozkan/sunset-road/issues) · [**Privacy Policy**](privacy.html)

<br/>

<img src="docs/preview.gif" width="480" alt="Sunset Road live gameplay preview" />

</div>

---

## Why This Project Exists

No bundler. No framework. No `node_modules`.  
Just **vanilla HTML, CSS, JavaScript, and Three.js r128** delivering a smooth, mobile-ready 3D highway racer straight in the browser.

## Highlights

- **50 procedural cars** across 7 body styles (`hatch`, `sedan`, `coupe`, `sport`, `hyper`, `suv`, `pickup`) with custom power, top speed, acceleration, and paint swatches
- **Near-Miss combo system** — weave closely past traffic at speed to build `x2`, `x3` multipliers and earn bonus coins

## Screenshots

| Main Menu | Gameplay & Near-Miss |
| :---: | :---: |
| <img src="docs/screenshot-menu.png" width="380" alt="Sunset Road main menu" /> | <img src="docs/screenshot-gameplay.png" width="380" alt="Sunset Road gameplay" /> |
- **Single-file architecture** — entire game (scene, bloom post-processing, Web Audio engine synth, physics, garage, economy, i18n) lives in [`index.html`](index.html)
- **Desktop & mobile ready** — keyboard steering on desktop, touch steering wheel + pedals with safe-area insets on mobile
- **3 times of day** — Sunset, Day, and Night with dynamic lighting and bloom
- **In-game economy** — earn coins every run based on distance driven and unlock faster cars
- **8 languages** — English, French, Arabic (full RTL), Turkish, German, Spanish, Portuguese, and Russian
- **PWA ready** — installable fullscreen landscape experience via [`manifest.json`](manifest.json)
- **Cinema mode** — press `H` while driving to hide the HUD for clean gameplay clips

## Controls

| Action | Desktop | Mobile |
| --- | --- | --- |
| Steer | `←` / `→` or `A` / `D` | On-screen steering wheel |
| Accelerate / Brake | `↑` / `↓` or `W` / `S` | Gas / Brake pedals |
| Toggle Clean HUD | `H` | — |
| Menu / Back | `Esc` | Menu button |

## Run Locally

No build step required:

```bash
git clone https://github.com/akif-ozkan/sunset-road.git
cd sunset-road
python3 -m http.server 8000
```

Then open `http://localhost:8000`.

## Project Structure

```text
├── index.html          # Entire game (HTML, CSS, Three.js scene, audio, economy, UI)
├── manifest.json       # PWA metadata for mobile home-screen installs
├── icons/              # 192px and 512px PNG app icons
├── privacy.html        # Privacy policy (web & store listings)
├── .well-known/        # Android TWA assetlinks.json
├── AGENTS.md           # Coding conventions & guardrails for AI agents
└── docs/
    ├── ARCHITECTURE.md # Section-by-section map of index.html
    ├── PLAN.md         # MVP, monetization & mobile store roadmap
    └── VIDEO_KIT.md    # Short-form vertical video recording guide
```

## Contributing

Issues and pull requests are welcome! Some fun ideas to tackle:
- Near-miss combo counter (`2x`, `3x`, floating bonus)
- Weather effects (rain / fog)
- Extra highway biomes (desert, coastal, neon city)
- Additional camera modes

## License

Released under the [MIT License](LICENSE).
