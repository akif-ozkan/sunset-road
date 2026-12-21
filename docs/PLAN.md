# Sunset Road — 10-Day MVP & Monetization Plan (Before 2027)

**Window:** Dec 21, 2026 → Dec 31, 2026  
**Objective:** Launch a polished, legally clean web MVP and collect your first revenue before 2027.

## Core Strategy

- **Ship on the web** (no App Store / Play Store review delay).
- **Keep it free-to-play with one clear paid offer:** **Supporter / Full Garage Pack (\$2.99–\$4.99)** via Gumroad, Lemon Squeezy, Ko-fi, or Stripe Payment Link — plus an **Itch.io** page ("Pay what you want" / \$2.99 minimum).
- **No backend required:** MVP runs 100% client-side on free static hosting (Cloudflare Pages, Netlify, or GitHub Pages).

---

## Priority Matrix

- **P0 (Must ship to make money):** Legal car names, coin/cash progression, garage car locks, Supporter Pack unlock UI, payment link, static deploy + Itch.io page, social preview tags.
- **P1 (Drives conversion & viral growth):** Near-miss bonus cash + HUD popup, "Share Score / Challenge a Friend" button on crash screen, PWA manifest + icon, subtle polish (audio/feel).
- **P2 (After 2027):** Separate JS/CSS build pipeline, online leaderboards, ad-portal SDKs (CrazyGames / Poki), custom 3D car meshes, seasonal events.

---

## Step-by-Step Schedule

### Phase 1 — Foundation & Legal Cleanup (Day 1: Dec 21)
- [x] Pull source code from OneCompiler into local workspace.
- [x] Create `AGENTS.md`, `docs/ARCHITECTURE.md`, and `docs/PLAN.md`.
- [x] **Rename real car brands/models in `RAW`** to original/parody names so the game is safe to monetize.
- [x] Initialize a `git` repository locally so every change is safe and reversible.

### Phase 2 — Retention Loop (Days 2–3: Dec 22–23)
- [x] Versioned `localStorage` save state (`ST.money`, `ST.own`, `ST.drive`, `best`) — already built in `index.html` (fixed starter car reference `nm('Şahin')` → `nm('Klasik')`).
- [x] Award **coins** at the end of each run based on distance driven (`earn(m)`).
- [x] Starter car free/unlocked; other cars priced by power/shape (`price(c)`).
- [x] Garage UI shows coin balance (`#wal`), lock state, and **Buy** button (`#gBuy`).

### Phase 3 — Monetization Flow (Day 4: Dec 24)
- [ ] Create one live payment link (Gumroad / Lemon Squeezy / Ko-fi / Stripe) and paste it into `PAY_URL` in `index.html`.
- [x] Add a clean **"Unlock All Cars ($2.99)"** button in the main menu (`#bSup`) and garage (`#gSup`).
- [x] Wire up client-side unlock mechanism (`UNLOCK_CODES` prompt + `?unlock=<code>` URL parameter) that sets `ST.supporter = true` and unlocks all 50 cars.
- [x] Ensure every new UI string is added to `L` (`en` minimum, with fallback to `en`).

### Phase 4 — Launch Polish (Days 5–6: Dec 25–26)
- [x] Add **Share Score** button on the crash screen (`#msg`) with `navigator.share` + clipboard fallback.
- [x] Add OpenGraph & Twitter Card meta tags, title, description, and SVG favicon.
- [x] Add `manifest.json` so mobile players can "Add to Home Screen".
- [ ] Test on both desktop and mobile viewports (including RTL Arabic mode and low-end graphics preset).

### Phase 5 — Deploy & Publish (Day 7: Dec 27)
- [ ] Deploy static build to **Netlify / Cloudflare Pages / GitHub Pages**.
- [ ] Publish on **Itch.io** as an HTML5 web game (enable "Pay what you want" / Supporter tip).
- [ ] Verify the live payment link and unlock flow end-to-end on a real device.

### Phase 6 — Distribution & Iteration (Days 8–10: Dec 28–31)
- [ ] Record 2–3 short vertical gameplay clips (15–30s: sunset highway, high-speed overtakes, garage preview).
- [ ] Post to TikTok / Reels / Shorts, X, and Reddit (`r/WebGames`, `r/IndieGaming`, `r/threejs`).
- [ ] Watch player feedback, fix urgent bugs, tune coin/price balance, and push updates immediately.

### Phase 7 — Mobile Store Rollout (Post-Web Launch)

#### 7A. Google Play Store (First)
- [x] Add store-ready privacy policy page (`privacy.html`).
- [x] Add PNG app icons (`192x192`, `512x512`) and link them in `manifest.json`.
- [ ] Generate signed `.aab` package via **PWABuilder** (Trusted Web Activity) or **Capacitor** from the live HTTPS URL.
- [ ] Create Google Play Developer account (\$25 one-time), upload `.aab`, screenshots, icon, feature graphic, and `privacy.html` URL.
- [ ] Complete closed testing (14 days if required for new personal account) and publish to production.

#### 7B. Apple App Store (Second)
- [ ] Wrap the game using **Capacitor** (iOS project via Xcode on macOS).
- [ ] Test touch steering wheel, safe-area insets, sound unlock, and WebGL performance on real iOS devices.
- [ ] Note: Replace external web payment links (`PAY_URL`) with Apple In-App Purchase (or ship as a free/paid app) to comply with App Store Guideline 3.1.1.
- [ ] Enroll in Apple Developer Program (\$99/year), prepare App Store screenshots & metadata, and submit via Xcode / App Store Connect.

---

## Definition of Done (MVP Ready)

- Zero real-world trademarked car names in the UI or code.
- Players earn coins every run and can unlock cars in the garage.
- Live payment link works and clearly explains what the buyer gets.
- Game is playable on a public HTTPS URL and on Itch.io.
- Crash screen encourages both **instant retry** and **sharing a high score**.
