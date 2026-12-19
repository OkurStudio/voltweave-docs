# Migration from 0.2.0 to 2.0.0

Voltweave 2.0 is **backward compatible**. The core module (`Voltweave`), its public API, the nine Blueprint Actors, the solver semantics and the cable Actor are unchanged. A project that uses 0.2.0 keeps working after you replace the plugin folder.

## What is new

* A second runtime module, **VoltweaveGameplay**, in the same plugin folder (no new plugin, no new plugin dependency). It provides runtime wiring, the wiring, builder and interactor components, fuel, faults, automation signals, environment sources, panels and the grid snapshot, save and load, and 13 ready-made devices.
* An editor module, **VoltweaveEditor**, that existed already for the debugger and the wiring visualiser.
* New art and audio under `Content/Art` and `Content/Audio`: 37 meshes, one master material, 26 sounds.
* The plugin is no longer marked beta.

## Steps

1. **Back up** your project (or commit it).
2. **Close the editor.**
3. Replace the `Voltweave` folder in your project's `Plugins` folder with the 2.0.0 folder. Delete the old folder first, so no stale files stay.
4. If your game module has a `Build.cs`, add `VoltweaveGameplay` next to `Voltweave` **only if** you want to use the new C++ classes. Existing code needs no change.
5. Open the project and check **Edit > Plugins > Gameplay > Voltweave**: the box must be ticked. Version 2.0.0 is *not enabled by default* (this is what lets a Blueprint-only project package the plugin, see [Blueprint-only projects](known-limitations.md#blueprint-only-projects)). A project that never listed Voltweave in its `.uproject` because the plugin used to be on by default has the plugin switched off after the upgrade until you tick it. Restart the editor when asked.
6. The plugin compiles once. A C++ toolchain is needed, as before.
7. Play. Nothing in existing levels or Blueprints has to change.
8. Use the new features by adding the new components, see the [tutorials](tutorials/index.md).

## What to check

| Check | Why |
|---|---|
| The plugin is enabled in *Edit > Plugins* (or has an entry in the `.uproject`) | 2.0.0 is not enabled by default. Without it the plugin does not load and Voltweave Blueprint nodes show as unknown. |
| The plugin descriptor lists three modules (`Voltweave`, `VoltweaveGameplay`, `VoltweaveEditor`) | A packaged game needs the first two. Unreal handles this like any plugin module. |
| A grid snapshot Actor appears in the World Outliner of play sessions | It is spawned once per world on the server when the gameplay module is loaded. It costs nothing while the grid is steady. |
| The old `Voltweave Cable` Actor still works | It is untouched. Runtime wires are a separate Actor (`Voltweave Wire`). |
| Your own C++ that includes Voltweave headers still compiles | The core headers did not change. |

## Differences to know

| 0.2.0 | 2.0.0 |
|---|---|
| Wiring only in the editor, by cable Actors, *Initial Connections* or `Connect To` | The same, plus players can wire at runtime with the wiring component and sockets |
| A demo plugin with a six-bay hall (the *Voltweave Demo* plugin) | Not distributed any more. The playable [Showcase](demo.md) (a demo project and a packaged build) replaces it. The hall is described in the [archived 0.2.0 documentation](archive.md) |
| No built-in save integration | A save subsystem with versioned save data (`UVWVSaveSubsystem`). See [Save and load](systems/save-load.md) |
| 33 automated tests | 59 automated tests in development (they are not part of the package) |
| 9 Blueprint Actors | The same 9, plus 13 device classes |

## Save data

Saves are new in 2.0. There is nothing to migrate from 0.2.0, because no earlier version wrote Voltweave save data. The data written by 2.0.0 has `Version` 1. A later plugin version migrates older data on load.

## Things that did not change

* Solver behaviour: islands, priority and proportional allocation, all-or-nothing consumers, batteries, protection flow.
* Replication rules: the server decides, clients read.
* Project settings and console commands.
* The Blueprint function library and the grid subsystem API.

## If something does not work

* Delete the `Binaries` and `Intermediate` folders of the plugin and of your project, then open the project again.
* Check that *Show Plugin Content* is on, if you look for the new content.
* See [Troubleshooting](troubleshooting.md), and [support](support.md) for the public tracker.
