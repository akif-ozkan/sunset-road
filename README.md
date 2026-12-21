# Sunset Road

A 3D endless highway driving game built with vanilla HTML, CSS, JavaScript, and Three.js r128. Weave through sunset traffic, earn coins from every run, and unlock 50 original cars right in the browser.

## Features

- **50 original cars** across 7 body styles (hatch, sedan, coupe, sport, hyper, SUV, pickup) with custom stats and paint swatches
- **In-game economy & garage** — earn coins based on distance driven and buy faster cars
- **Supporter / Full Garage Pack** — optional one-time unlock hook (`PAY_URL` + unlock code / `?unlock=<code>`)
- **Desktop & mobile controls** — keyboard steering on desktop, touch steering wheel + pedals on mobile
- **3 times of day** (Sunset, Day, Night), **3 graphics presets**, and **3 traffic densities**
- **8 languages** including Arabic (RTL)
- **Shareable high scores** + PWA `manifest.json` for fullscreen mobile play

## Run Locally

No build step required. Just open `index.html` or serve the folder locally:

```bash
python3 -m http.server 8000
```

Then open `http://localhost:8000`.

## Project Structure

- `index.html` — self-contained game (HTML, CSS, Three.js scene, audio, economy, UI)
- `manifest.json` — PWA metadata for mobile home-screen installs
- `AGENTS.md` — coding conventions and guardrails for AI agents
- `docs/ARCHITECTURE.md` — section map of `index.html`
- `docs/PLAN.md` — prioritized MVP & monetization roadmap
