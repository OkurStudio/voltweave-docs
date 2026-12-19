# Playable demo guide

The **Voltweave Showcase** is a small first-person game built only from the public Voltweave API. You wake up in an abandoned industrial facility, the power is out, and you bring it back by pulling cables yourself. It is the quickest way to see what the plugin does, and its code is a reference for your own game.

![The hall, offline](assets/img/demo/p01_hall_offline.jpg)

Watch the [official trailer on YouTube](https://youtu.be/0jVh7yb34Qw) to see it first.

!!! info "Where to get it"
    The demo comes in two forms: a packaged Windows build you can play at once, and a UE 5.8 project you can open and read. Both are free. Download: [Windows demo](https://drive.google.com/file/d/1iwvdYXilPqLP3FGbXUt3eZOXDHBUnMrt/view?usp=sharing) and [demo project](https://drive.google.com/file/d/1K-_FyTvHPDUar2qfor3jI9-isW3uTnGt/view?usp=sharing), or see [Get Voltweave](resources.md).

!!! warning "The demo project does not contain the plugin"
    The demo project holds only the showcase game and its map. **The Voltweave plugin is not part of it**: you use the plugin you bought on Fab. See [Open the demo project](#open-the-demo-project).

## Two ways to run it

| Form | What it is | Needs |
|---|---|---|
| **Packaged build** ([`VoltweaveShowcase_2.0.0_Win64.zip`](https://drive.google.com/file/d/1iwvdYXilPqLP3FGbXUt3eZOXDHBUnMrt/view?usp=sharing), 377,764,361 bytes) | A ready game. Unzip and start the executable. **Free and standalone**: no Unreal Engine and no Voltweave plugin needed. | Windows 64-bit |
| **Demo project** ([`VoltweaveShowcaseDemo_2.0.0_UE5.8_Project.zip`](https://drive.google.com/file/d/1K-_FyTvHPDUar2qfor3jI9-isW3uTnGt/view?usp=sharing), 70,022 bytes) | A UE 5.8 project with the showcase module and the showcase map. It does not include Voltweave: it uses the plugin you installed from Fab. Open it in the editor and read or change the showcase. | Unreal Engine 5.8, **the Voltweave plugin 2.0.x you bought on Fab (required)**, and a C++ toolchain, because the showcase (and the plugin, if you copy it into the project) compile once on first open |

The packaged build is a game to play. To build your own game with Voltweave, get the plugin on [Fab](resources.md). The build is not code signed, so Windows SmartScreen may warn you the first time. Check the file source before you run it.

## Open the demo project

The demo project ([download](https://drive.google.com/file/d/1K-_FyTvHPDUar2qfor3jI9-isW3uTnGt/view?usp=sharing)) needs the **Voltweave plugin, version 2.0.x**, which you buy on Fab. It is not inside the project zip. Without it the build stops with *Unable to find plugin 'Voltweave'* and the editor reports the plugin as missing on disk.

1. **Get the plugin** on Fab ([Get Voltweave](resources.md)) and add it to your library.
2. **Install it in one place**, either of these:
    * **In the engine:** install Voltweave to your Unreal Engine 5.8 from the Epic Games Launcher or the Fab library. The demo project finds it by itself.
    * **In the project:** copy the plugin folder `Voltweave` (the one that contains `Voltweave.uplugin`) into the demo project, so that `Plugins\Voltweave\Voltweave.uplugin` exists. Do not use both.
3. **Unzip the demo project** to a folder with a short path, for example `C:\Projects\VoltweaveShowcaseDemo`.
4. **Open `VoltweaveShowcaseDemo.uproject`.** Choose engine 5.8 and answer **Yes** to *Would you like to rebuild now?*. This needs Visual Studio with the *Game development with C++* workload. The first build takes a few minutes.
5. **Check Edit > Plugins:** *Voltweave* and *Voltweave Showcase* must be ticked. The project lists both, so they are ticked already. (Voltweave is not enabled by default in a new project; see [Installation](getting-started/installation.md).)
6. The map `L_Showcase` opens by itself. Press **Play**.

| If you see | It means |
|---|---|
| *Unable to find plugin 'Voltweave'* or *Unable to load plugin 'Voltweave' ... missing on disk* | The plugin is not installed. Install it as above. |
| Build errors that name a Voltweave class or function you cannot find | A different plugin version. The demo project is made for 2.0.x: check *VersionName* in `Voltweave.uplugin`. |
| The map opens but devices, meshes or sounds are missing | Check that *Voltweave* is ticked in **Edit > Plugins** and that it built without errors. Install the plugin in one place only. |

The same steps are in `README_FIRST.md` inside the project zip.

## Controls

| Key | Action |
|---|---|
| `W` `A` `S` `D`, mouse, `Space`, `Shift` | Move, look, jump, sprint |
| Left mouse button | Take a cable from a socket, add a bend while carrying, plug in at a socket |
| Right mouse button | Undo the last bend, drop the cable, or remove a cable you look at |
| `E` | Use the device you look at: start or stop, switch, refuel, repair, reset a breaker |
| `B` | Build mode. Mouse wheel or `Q` choose a device, `R` rotates, left mouse button places, right mouse button removes |
| `H` | Help overlay |
| `F5` / `F9` | Save / load the facility |

## The ten objectives

The HUD lists them and shows a hint for the active one.

| # | Objective | You learn |
|---|---|---|
| 1 | Refuel the generator | Interaction, the [fuel tank](systems/fuel.md) |
| 2 | Start the generator | A source that must be started |
| 3 | Run a cable to the breaker cabinet | [Carrying a cable](systems/runtime-cables.md), bends, plugging in |
| 4 | Feed the distribution box in the hall | Several cables in a chain |
| 5 | Light the hall: plug two lamps into the box | Four outlets, consumers |
| 6 | Power the fan and the sliding door | Power-dependent devices, a door that opens while powered |
| 7 | Overload! Reset the main breaker | [Protection](systems/distribution-protection.md) |
| 8 | Build a battery rack and wire it in | [Runtime building](systems/building.md), [storage](systems/storage.md) |
| 9 | Repair the damaged distribution box | [Faults and repair](systems/faults-repair.md) |
| 10 | Hold the line: keep every lamp on | Combine everything |

<div class="vwv-gallery" markdown>

![Take a cable](assets/img/demo/p03_carry_first_person.jpg)
![Plug it into the cabinet](assets/img/demo/p04_plug_in_cabinet.jpg)
![The hall wakes up](assets/img/demo/p06_hall_awake.jpg)
![Overload](assets/img/demo/p07_overload.jpg)
![Build a battery rack](assets/img/demo/p15_build_mode_hud.jpg)
![Repair the damaged box](assets/img/demo/p09h_fault_box_hud.jpg)

</div>

## How it is built

The demo is deliberately thin. Everything a player does goes through components you can use yourself:

| Feature of the demo | Component or class |
|---|---|
| Carrying, bending and plugging cables | `UVWVWiringComponent` on the player controller |
| Using devices (`E`) | `UVWVInteractorComponent` and the devices' interactables |
| Build mode (`B`) | `UVWVBuilderComponent` |
| Fuel, damage, repair | `UVWVFuelTankComponent`, `UVWVFaultComponent` |
| HUD and the console screens | `UVWVSnapshotSubsystem`, `UVWVPanelComponent` |
| `F5` and `F9` | `UVWVSaveSubsystem` |
| The 13 devices | The [included devices](content/devices.md) |

The scenario logic (objectives, the overload and the damage events) is in the showcase module of the demo project. The input mapping is created in code, so the demo does not change the input settings of a project that uses it.

## Multiplayer

Start the map as a listen server or against a dedicated server and join with two or more clients. Every wiring request is checked by the server. Two players can pull cables at the same time; the server reserves the sockets and the second player gets a message when a socket is taken. The multiplayer behaviour was verified with automated scenarios (a dedicated server, two clients and a late joiner); see [Multiplayer and replication](multiplayer.md).

## Performance

On the machine used for the release checks (Intel i5-14600K, 1080p) the packaged build ran at about 75 frames per second. See [Performance and optimization](performance.md) for what that means for your own project.

## Known issues of the demo

* The showroom level used for the marketing material is not part of the demo package.
* Some surfaces read very dark in shadow (the back of the solar panel, the fan blades).
* Open door leaves stand about 45 cm beyond the frame.

More in [Known limitations](known-limitations.md).

## Using the pieces in your own project

* The demo project's own code (the showcase module) is a reference for your game: it uses only public Voltweave classes.
* The meshes are ordinary static meshes with sensible pivots, UVs and collision. They work without the grid.
* `M_VWV_Surface` has parameters for paint colour, edge wear and dirt. Devices expose them as *Paint Color*, *Wear Amount* and *Grime Amount*.
* A device with a screen binds it to the real state through `SetScreen`. Replace the meshes and keep the logic by changing the mesh of the device.

## The older demo hall

The six-bay hall of the 0.2.0 line is not part of Voltweave 2.0.0 and is not distributed any more. Its description stays in the [archived 0.2.0 documentation](archive.md).
