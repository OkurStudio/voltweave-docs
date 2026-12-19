# Installation

## Requirements

| | |
|---|---|
| Unreal Engine | **5.8** |
| Platform | **Windows 64-bit**. Other platforms and engine versions are not supported in this release. |
| Third-party dependencies | None. The plugin does not change your project's input settings. |
| Optional demo | The demos create their own input mapping in code and do not change your project's input settings. |

!!! info "Do I need Visual Studio?"
    **Using Voltweave in the editor** (Blueprints, Play In Editor): if your copy of the plugin contains compiled Editor binaries, you do not need a compiler. If Unreal asks to rebuild the plugin modules when you open the project, which is what happens with the source package, you need Visual Studio 2022 with the *Game development with C++* workload for that one-time build.

    **Packaging a game** works from a **Blueprint-only project**: you do not have to add a C++ class. Voltweave is a code plugin, so Unreal compiles its modules into the packaged game, and that needs the C++ toolchain (Visual Studio 2022 or its Build Tools with the *Game development with C++* workload and a Windows SDK). Tested with Voltweave 2.0.0 and Unreal Engine 5.8.4 on Windows 11 with the Visual Studio 2022 Build Tools: a clean Blueprint-only project with the plugin copied into `Plugins`, and the same project with the plugin installed into the engine's `Plugins/Marketplace` folder from a `BuildPlugin` build. Both packaged games loaded the plugin. **Not tested:** the real Epic Games launcher and Fab installation; nothing was bought or downloaded from Fab. See [Known limitations](../known-limitations.md#blueprint-only-projects).

## What is in the package

One plugin folder, `Voltweave`, with three modules and its content:

| Part | What it is |
|---|---|
| `Voltweave` (runtime module) | The core grid: nodes, solver, subsystem, cable Actor, settings. |
| `VoltweaveGameplay` (runtime module) | Sockets, runtime wires, player components, devices, fuel, faults, automation, environment, panels, snapshot, save and load. |
| `VoltweaveEditor` (editor module) | Debugger tab, wiring visualizer and Map Check findings. Not part of a packaged game. |
| `Content` | Nine Blueprint Actors, 37 meshes, 29 material assets, 7 textures and 26 sounds, shown as the `Voltweave Content` folder. |
| `Resources/Anchors` | One JSON file per mesh with the positions of sockets, interaction points and moving parts. See [Custom meshes](../customization/custom-meshes.md). |
| `Docs` | The plugin's own copy of the documents. This site is the newest version. |

Optional, separate from the plugin: the free **playable demo** (a Windows build and a project), described in the [Playable demo guide](../demo.md). The Windows demo is standalone. The demo project does not contain the plugin and requires the one you install here.

## Install the plugin

1. **From the Fab library** (the product page is linked on [Get Voltweave](../resources.md)): install the plugin to your engine or add it to your project from the Fab library in the Epic Games Launcher.
   **From a zip file** (source package): copy the `Voltweave` folder into your project's `Plugins` folder. Create the folder if it does not exist.
2. Open the project and enable the plugin under **Edit > Plugins**, category *Gameplay*, entry *Voltweave*. The plugin is **not enabled by default**: it must be switched on here (or by a `Voltweave` entry in the `.uproject`), and it must be switched on before you package.
3. Restart the editor. With a source package Unreal asks to rebuild the plugin modules; accept. If your copy already contains compiled Editor binaries, no rebuild is requested.
4. In the Content Browser open **Settings** and enable **Show Plugin Content**. You now see the `Voltweave Content` folder.

## Check that it works

* In any Actor Blueprint, **Add Component** and search for "Voltweave". You should see these components:

    ![The Voltweave components in the Add Component list](../assets/img/editor/add-component-list.png)

* Open **Project Settings > Plugins > Voltweave**: the [settings](../components/settings.md) are there.
* To see the devices, open the **Place Actors** panel, switch to all classes and search for "Voltweave": the 13 devices are listed, for example *Voltweave Diesel Generator*.

Continue with the [Quick start](quick-start.md).

## Use the C++ API

Add both runtime modules to your game module's `Build.cs`. The core module holds the grid, the gameplay module everything built on top of it.

```csharp title="MyGame.Build.cs"
--8<-- "MyGameBuild.cs"
```

If you only use the core grid, `VoltweaveGameplay` can be left out.

## Updating and removing

Close the editor, replace the `Voltweave` folder (or update from the Fab library) and reopen the project. Moving from 0.2.0 needs no changes to your content: see [Migration from 0.2.0 to 2.0.0](../migration.md). To remove Voltweave, first remove all Voltweave components and Actors from your levels and Blueprints, then delete the folder.
