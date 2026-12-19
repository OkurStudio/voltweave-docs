# Documentation 2.0: change report

Branch `docs/2.0` of this repository. Status: see section 11 (final edits, publication).
Prepared against Voltweave **2.0.0** for **Unreal Engine 5.8 / Windows 64-bit**.

## 1. Summary

The site was rewritten around the real 2.0.0 code. Every API name was compared with the plugin source, every C++ example is compiled against the plugin headers, and the Blueprint examples were built and compiled in the Unreal Editor 5.8 and photographed there.

| | Before (0.2.0-rc.3) | Now |
|---|---|---|
| Pages | 42 | 75 (all in English) |
| Modules documented | `Voltweave` | `Voltweave`, `VoltweaveGameplay`, `VoltweaveEditor` |
| Generated API reference | 1 page | 2 pages (core 63 + gameplay), index page `api/reference.md` |
| Compiled C++ example files | 12 | 28 (14 classes), 0 errors, 0 warnings |
| Blueprint graph screenshots | 0 | 5 real editor captures (door, wiring controller, generator timer, save/load, `E` interaction) plus editor panels |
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

**Removed later (final edits):** the six-bay demo page `demo-hall.md`. That demo plugin is not redistributed; its description lives in the 0.2.0 archive.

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

1. Not captured: the Plugins window, Project Settings, Map Check and the Voltweave Debugger tab (their text descriptions are unchanged from the earlier, verified pages).
2. **Multiplayer was verified only by automated scenarios.** No manual two-person session was played. This is stated on the multiplayer, tutorial and limitations pages.
3. **The real Epic Games launcher / Fab installation was not tested** (nothing is downloaded or bought from Fab). Blueprint-only packaging was tested with a project-local copy and with a simulated engine install (see section 11). The pages say so.
4. The trailer, the playable demo build and the demo project are **not hosted** yet; the site names them as text only, without links.
5. Supported: **UE 5.8, Windows 64-bit only.** Other versions and platforms are untested.

## 9. Product follow-ups found while verifying

Resolved in the final edits (section 11): the Showcase unity-build collision, the plugin-shipped `Docs/` sync and the Blueprint-only question.

## 10. How to preview

```powershell
cd E:\Projects\Voltweave\Docs-site
python -m mkdocs serve -a 127.0.0.1:8765
```

Open `http://127.0.0.1:8765/voltweave-docs/`. A static copy is in `site/` (ignored by git); rebuild with `python -m mkdocs build --strict`.

## 11. Publishing (not done)

The live site deploys through GitHub Actions on a push to `main`. Nothing was pushed. After approval the steps are: review `docs/2.0`, merge it into `main`, push; the workflow builds and publishes. The old pages stay reachable in the git history.

## 11. Final edits before publication

| # | Request | Result |
|---|---|---|
| 1 | Unity-build collision (FilmBot / QA) | The anonymous-namespace constants were renamed per file (`FilmPawnRadius`..., `QAPawnRadius`...). No behaviour change. Verified: a forced unity build (`-DisableAdaptiveUnity -ForceUnity`, FilmBot and QA in one unity file) and the normal adaptive editor build both end in `Result: Succeeded`. |
| 2 | Blueprint-only compatibility | Root cause found in the UE 5.8 source: a plugin in the project's `Plugins` folder counts as *enabled by default*, so UAT did not treat the Blueprint-only project as a code project and the module never reached the packaged game. Fix: `"EnabledByDefault": false` in `Voltweave.uplugin` (descriptor only, no mechanics). Verified in clean Blueprint-only projects (`Tools/Release/Test-BlueprintOnlyPackage.ps1`): before the fix the packaged game fails with "module could not be found"; with the fix the modules are compiled and the packaged game mounts the plugin without errors; a plugin installed into the engine from a `BuildPlugin` build also works; a C++ project is unaffected. **Not testable here:** the real Epic launcher / Fab delivery. Stated on the site and in the plugin README. |
| 3 | Plugin-shipped docs in sync | `Plugins/Voltweave/Docs` is now an exported copy of the 75 site pages (`tools/export_plugin_docs.py`, checked by `tools/check_export.py`, 0 findings); the old 17 files with stale names are gone. README and CHANGELOG were adjusted. |
| 4 | Real `E` graph screenshot | `docs/assets/img/blueprints/use-interactable.png`, captured in the UE 5.8 editor from a compiled Blueprint; replaces the Mermaid diagrams on the player wiring tutorial and the faults page. |
| 5 | Old 0.2.0 docs reachable | Built from commit `1548caf` into `/voltweave-docs/0.2/` by the deploy workflow (`tools/build_archive.py`), with a banner and `noindex`. Listed on `docs/archive.md`. |
| 6 | Six-bay demo not redistributed | `demo-hall.md` removed; mentions reworded; the migration page says it is not distributed any more. |
| 7 | Real Fab link | `https://www.fab.com/listings/11af6a8f-5761-485c-a41a-c9e152f08145` (found by a public search, not logged in) on the resources page, home page, FAQ, installation and limitations. Trailer, demo build and demo project stay text-only. |

## 12. Trailer link and free demo project without the plugin (2026-12-20)

| Change | Where |
|---|---|
| Official trailer linked (`https://youtu.be/0jVh7yb34Qw`, checked: the video exists, titled "Voltweave 2.0 - Modular Power Grid System", channel OkurStudio) | `resources.md`, `demo.md`, `index.md`, `faq.md`, `known-limitations.md` |
| The demo project zip no longer contains the Voltweave plugin; it uses the plugin installed from Fab. New section "Open the demo project" with the steps (install in the engine or copy into `Plugins`, rebuild, check Edit > Plugins) and the three messages a customer can see | `demo.md`, `resources.md`, `faq.md`, `known-limitations.md`, `getting-started/installation.md`, `release-notes.md` |
| Demo project size "about 18 MB" became "under 1 MB" | `demo.md`, `resources.md` |
| The Windows demo and the demo project stay text-only: the Google Drive link supplied for the Windows demo hosts a file named `VoltweaveShowcaseDemo_2.0.0_UE5.8_Project.zip` (18,906,793 bytes), the OLD project zip with the plugin inside, not the Windows build, so it is not linked | `resources.md` |

## 13. Final distribution links (2026-12-20)

Both downloads are on Google Drive and were checked from outside any account: HTTP 200 without sign-in, file names and exact sizes match the release files (`VoltweaveShowcase_2.0.0_Win64.zip` 377,764,361 bytes; `VoltweaveShowcaseDemo_2.0.0_UE5.8_Project.zip` 70,022 bytes). The pages `resources.md`, `demo.md`, `index.md`, `faq.md`, `known-limitations.md` and `getting-started/installation.md` link them and state that the Windows demo is free and standalone while the demo project requires the Voltweave plugin from Fab. The earlier Drive file that carried the plugin is not linked anywhere.
