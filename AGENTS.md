# AGENTS.md — Sunset Road

Instructions for AI coding agents working in `/Users/mehmedakifozkan/sunsetroad`.

## Project Overview

**Sunset Road** is a 3D endless highway driving game built with vanilla HTML, CSS, JavaScript, and Three.js r128 (with bloom post-processing).

- **Current state:** Single self-contained `index.html` (1,182 lines) extracted from OneCompiler. `styles.css` and `script.js` are unused template stubs.
- **Goal:** Ship a monetizable web MVP **before 2027** (target: Dec 21–31, 2026) with zero backend complexity.
- **Primary strategy:** Static hosting + free-to-play core loop + paid **Supporter / Full Garage Pack** unlock (Gumroad / Lemon Squeezy / Ko-fi / Stripe Payment Link) and/or Itch.io release.

## Tech Stack & Environment

- **Runtime:** Browser-native HTML/CSS/JS, Three.js r128 loaded via CDN (`cdnjs` + `jsdelivr`).
- **Build step:** None currently. Do **not** introduce Vite/Webpack/npm/TypeScript unless explicitly requested by the user.
- **Local tools:** Note that `node`, `npm`, and `python3` may not be installed on this machine. Keep changes compatible with opening `index.html` directly in a browser or serving static files via any simple HTTP server.
- **Target platforms:** Desktop (keyboard) and mobile (touch steering wheel + pedals, safe-area insets).

## Repository Layout

```text
/Users/mehmedakifozkan/sunsetroad/
├── index.html          # Main game (HTML + CSS + all JS logic)
├── styles.css          # Legacy OneCompiler stub (unused)
├── script.js           # Legacy OneCompiler stub (unused)
├── AGENTS.md           # This file
└── docs/
    ├── ARCHITECTURE.md # Section-by-section map of index.html
    └── PLAN.md         # Prioritized 10-day MVP & monetization roadmap
```

## Coding Conventions

1. **Minimal, targeted edits:** `index.html` is a compact single-file app. Make surgical edits and preserve the existing style and variable naming.
2. **No broken i18n:** The game supports 8 languages (`en`, `fr`, `ar` RTL, `tr`, `de`, `es`, `pt`, `ru`). Every new UI string must be added to `L` in `index.html` (at minimum `en`, with graceful fallback to `en` for missing keys). Respect `dir="rtl"` for Arabic.
3. **Mobile-first UI:** All new buttons/modals must work on small touch screens and respect `env(safe-area-inset-*)`. Keep touch targets at least ~44px.
4. **Performance first:** Avoid allocating Three.js geometries, materials, or vectors inside the `requestAnimationFrame` loop. Reuse existing pooled objects.
5. **Graceful persistence:** Wrap all `localStorage` reads/writes in `try/catch` so the game still works in private browsing or sandboxed iframes (e.g., Itch.io, CrazyGames).
6. **Zero external backend:** Keep MVP features client-side (local state, URL unlock tokens, static assets).

## Critical Guardrails (Before Charging Money)

- **IP / Trademarks:** `RAW` in `index.html` currently lists real-world car brand/model names (e.g. `Volkswagen|Golf GTI`, `Model S Plaid`, `G63`, `Hilux`). **Do not monetize with real trademarks.** Rename them to original/parody names before publishing a paid build or submitting to game portals.
- **Do not break existing controls or HUD:** Always preserve desktop keyboard controls, mobile steering wheel/pedals, camera toggle, and the menu/garage flow.
- **No silent overwrites:** Before refactoring `index.html` into separate modules, confirm with the user and verify the game still loads cleanly.

## Verification Checklist After Changes

Since there is no automated test suite yet, after editing `index.html`:
1. Confirm there are no syntax errors in the `<script>` block.
2. Verify core flows manually in a browser:
   - Main menu loads with no console errors.
   - Garage opens, cars switch, colors change, stats update.
   - Starting a run works on desktop (and mobile viewport emulation).
   - Crash → retry / back to menu works cleanly.
   - Settings (graphics, traffic, time of day, sound, language including `ar` RTL) apply correctly.
3. Update `docs/PLAN.md` when completing milestone tasks.
