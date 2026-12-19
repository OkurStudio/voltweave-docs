# Documentation 2.0: change report

Branch `docs/2.0` of this repository (nothing is committed to `main`, nothing is pushed, the live site is unchanged).
Prepared against Voltweave **2.0.0** for **Unreal Engine 5.8 / Windows 64-bit**.

## 1. Summary

The site was rewritten around the real 2.0.0 code. Every API name was compared with the plugin source, every C++ example is compiled against the plugin headers, and the Blueprint examples were built and compiled in the Unreal Editor 5.8 and photographed there.

| | Before (0.2.0-rc.3) | Now |
|---|---|---|
| Pages | 42 | 75 (all in English) |
| Modules documented | `Voltweave` | `Voltweave`, `VoltweaveGameplay`, `VoltweaveEditor` |
| Generated API reference | 1 page | 2 pages (core 63 + gameplay), index page `api/reference.md` |
| Compiled C++ example files | 12 | 28 (14 classes), 0 errors, 0 warnings |
| Blueprint graph screenshots | 0 | 4 real editor captures plus editor panels |
| Brand | default Material theme | Voltweave palette, self-hosted Roboto, current mark and store images |

## 2. Where the 30 requested topics live

| # | Topic | Page |
|---|---|---|
| 1 | Introduction and features | `introduction.md`, `index.md` |
| 2 | Installation | `getting-started/installation.md` |
| 3 | Quick start | `getting-started/quick-start.md` |
| 4 | Core concepts | `concepts/core-concepts.md` |
| 5 | Power grid architecture | `concepts/architecture.md` |
| 6 | Runtime cable system | `systems/runtime-cables.md` |
| 7 | Power generation | `systems/generation.md` |
| 8 | Fuel system | `systems/fuel.md` |
| 9 | Battery and energy storage | `systems/storage.md` |
| 10 | Renewable energy | `systems/renewables.md` |
| 11 | Distribution and protection | `systems/distribution-protection.md` |
| 12 | Faults and repair | `systems/faults-repair.md` |
| 13 | Runtime building | `systems/building.md` |
| 14 | Automation and logic | `systems/automation.md` |
| 15 | Save and load | `systems/save-load.md` |
| 16 | Multiplayer and replication | `multiplayer.md` (extended), `tutorials/multiplayer-check.md` |
| 17 | Blueprint integration | `integration/blueprint.md` |
| 18 | C++ API reference | `guides/cpp.md`, `api/reference*.md` (generated from the headers) |
| 19 | Included devices | `content/devices.md` |
| 20 | Included meshes and materials | `content/meshes-materials.md` (tables generated from the anchor files) |
| 21 | Custom device creation | `customization/custom-devices.md` |
| 22 | Custom meshes, anchors and orientation | `customization/custom-meshes.md` |
| 23 | Playable demo guide | `demo.md` |
| 24 | Performance and optimization | `performance.md` |
| 25 | Troubleshooting | `troubleshooting.md` (extended) |
| 26 | Known limitations | `known-limitations.md` |
| 27 | FAQ | `faq.md` (corrected and extended) |
| 28 | Migration from 0.2.0 to 2.0.0 | `migration.md` |
| 29 | Changelog | `release-notes.md` (2.0.0 section added) |
| – | Fab, trailer, demo areas | `resources.md` (text only, see section 6) |

Plus six tutorials (`tutorials/`), progressing from one generator and one lamp to switches and breakers, player wiring, battery automation, solar and weather, and a multiplayer check.

## 3. Pages added, changed, removed

**Added (new):** `introduction`, `getting-started/quick-start`, `concepts/core-concepts`, `concepts/architecture`, `tutorials/` (7 pages), `systems/` (10), `integration/blueprint`, `content/` (2), `customization/` (2), `demo` (the Showcase guide), `performance`, `known-limitations`, `migration`, `resources`, `api/reference-core`, `api/reference-gameplay`.

**Rewritten or extended:** `index`, `getting-started/installation`, `multiplayer`, `faq`, `troubleshooting`, `release-notes`, `guides/cpp`, `api/index`, `api/types`, `api/reference` (now an index to the two generated pages).

**Moved:** the old six-bay demo page is now `demo-hall.md` (with a note that it belongs to the 0.2.0 line).

**Unchanged and still valid** (the core module is identical to 0.2.0-rc.3): `concepts/{how-it-works,sharing-power,protection,time-and-authority,limitations}`, `components/*`, `scenarios/*`, `guides/{blueprint,wiring}`, `getting-started/first-network`, `api/{blueprint-library,grid-subsystem,events,console}`, `support`, `legal`.

**Removed:** nothing is lost. `docs/api/reference.md` was regenerated as two module pages plus an index.

## 4. Corrections to statements that were wrong or stale

| Where | Old | Now |
|---|---|---|
| FAQ | "no built-in save integration" | The 2.0 save subsystem is described; what it does not save is listed |
| FAQ, Blueprint pages | Save node called "Get Voltweave Save Subsystem" (in the plugin's own `Docs`) | The real node name is **Get VWVSave Subsystem** (also *Get VWVSnapshot Subsystem*, *Get VWVWiring Subsystem*), checked in the editor |
| Multiplayer | "Clients cannot see network totals" | The grid snapshot and the panel component give clients the totals |
| Multiplayer | Verification of one client | Dedicated server with 2 clients and a late joiner, 19 of 19 checks, and a lag and loss run |
| Demo page | Only the six-bay hall | New Showcase guide, the hall is kept as history |
| Debugging (plugin doc) | 33 tests | 59 tests (the site no longer repeats the stale number) |
| Plugin `Upgrade.md` | "two runtime modules" | Three modules in the descriptor (two runtime, one editor) |
| Plugin `Showcase.md` | `PickUpWire` | The real function is `PickUpWireEnd` |
| Installation | Fab library install as a fact | "When the listing is published", no unverified Fab behaviour |

## 5. Verification that was run

| Check | Result |
|---|---|
| `python -m mkdocs build --strict` | Passes with no warnings (75 pages) |
| `python tools/verify_docs.py` (adapted: two reference pages, version 2.0.0) | 0 findings: every `` `UVWV…` ``/`` `AVWV…` ``/`` `FVWV…` ``/`` `EVWV…` `` name exists in the extracted API, bold/italic names are known, version strings are consistent, no binaries or assets in the repository |
| API data | `tools/extract_api.py` reads the headers of both modules (63 classes, structs and interfaces, 18 enums, 28 delegates). Defaults, ranges and function names in the prose were additionally read from the headers and `.cpp` files |
| `tools/verify_snippets.ps1` | 28 example files (`.h`/`.cpp`, 14 classes) copied into the development test module and built: `Result: Succeeded`, 0 warnings in the examples. The product repository was left as it was (apart from Python cache files that were already modified before) |
| `python tools/check_site.py` (new) | 76 built pages: every internal link, anchor and image resolves (0 findings). External addresses are listed and not fetched: only the repository and the issue tracker of this project |
| Blueprint examples | 5 Blueprint assets were built in the editor with the real nodes and compiled with warnings treated as errors; 4 graphs were captured (door, wiring controller, generator timer, save/load) and 2 editor panels |
| Layout | Desktop and phone-size (375 px) views checked in the built-in browser: no horizontal overflow, tables, code, diagrams and images render |
| Stale references | No `0.2.0-rc` version names outside the history pages; `0.2.0` appears only in migration or history wording |

## 6. Links: nothing fake

`resources.md` lists the Fab listing, the trailer, the demo build and the demo project as **text areas without hyperlinks**, marked "not published yet" or "not hosted yet". `MarketplaceURL` in the plugin descriptor is empty, so no Fab address exists to link to. The only external links are the project's own GitHub repository and issue tracker (already on the live site) and the Material for MkDocs credit in the footer.

## 7. Where images come from

| Source | Images |
|---|---|
| Real Unreal Editor 5.8 captures made for this phase | `img/blueprints/*` (4 graphs), `img/editor/*` (Details panel of the sensor, Components panel, Add Component list) |
| Real in-game captures from the marketing pack | `img/demo/*` (17 shots of the Showcase) |
| Store images of the marketing pack | `img/brand/*` (17 images, brand marks) |
| Rendered or generated for this phase | none |

## 8. Known gaps and honest limits

1. **No screenshot of the `E` use graph.** The captured wiring controller graph does not contain the interaction nodes. Tutorial 3 and the faults page show the chain as a labelled diagram (Mermaid) instead of an editor capture. A real capture needs one more editor session; it is the only Blueprint graph without one.
2. Not captured: the Plugins window, Project Settings, Map Check and the Voltweave Debugger tab (their text descriptions are unchanged from the earlier, verified pages).
3. **Multiplayer was verified only by automated scenarios.** No manual two-person session was played. This is stated on the multiplayer, tutorial and limitations pages.
4. **Blueprint-only projects:** a packaged Blueprint-only test project could not load the module. How the Fab launcher copy behaves is unconfirmed. Stated, not hidden, on installation, FAQ and limitations.
5. The six-bay `Voltweave Demo` plugin of the 0.2.0 line is not in the 2.0.0 release folders; the old page says so. If it should still be shipped, say so and the migration and installation text can be adjusted.
6. Supported: **UE 5.8, Windows 64-bit only.** Other versions and platforms are untested.

## 9. Product follow-ups found while verifying (not changed, as instructed)

1. **Unity build collision in the Showcase plugin.** `VWVShowcaseFilmBot.cpp` (commit e326283) and `VWVShowcaseQA.cpp` both define the anonymous-namespace constants `PawnRadius`, `PawnHalfHeight` and `StandZ`. Building the full editor target fails with C2086/C2374 because UnrealBuildTool merges the files into one unity file (it ignored `-DisableUnity` and `-NoUnity` here). Recommended fix: rename the constants or add `#undef`/unique names. Workaround used for this phase: build only `-Module=VoltweaveTests`.
2. **Plugin-shipped `Docs/` should be synced with this site** before the Fab upload: the node name "Get Voltweave Save Subsystem", the stale "33 tests", the "two runtime modules" wording and the `PickUpWire` name differ from the code.
3. The plugin docs repeat several statements that this site now words more carefully (Fab launcher behaviour, multiplayer verification).

## 10. How to preview

```powershell
cd E:\Projects\Voltweave\Docs-site
python -m mkdocs serve -a 127.0.0.1:8765
```

Open `http://127.0.0.1:8765/voltweave-docs/`. A static copy is in `site/` (ignored by git); rebuild with `python -m mkdocs build --strict`.

## 11. Publishing (not done)

The live site deploys through GitHub Actions on a push to `main`. Nothing was pushed. After approval the steps are: review `docs/2.0`, merge it into `main`, push; the workflow builds and publishes. The old pages stay reachable in the git history.
