# Known limitations

What Voltweave 2.0.0 does not do, and what is known to be imperfect. The list separates what is by design from what is a known issue. Nothing here is hidden: if you run into something that is not listed, [report it](support.md).

## Supported versions and platforms

| | Status |
|---|---|
| Unreal Engine | **5.8** (the plugin descriptor names 5.8.0; tested with 5.8.3 and 5.8.4) |
| Platform | **Windows 64-bit** |
| Other engine versions and platforms | Not tested and not supported |
| Language | C++ plugin. Blueprints are fully supported; Blueprint-only projects can package, see [Blueprint-only projects](#blueprint-only-projects) |

## Blueprint-only projects

!!! success "Packaging works without a C++ class, with a C++ toolchain"
    Voltweave is a C++ plugin. A **Blueprint-only project can package a game with it**, and you do not have to convert the project: Unreal creates a temporary code target for the project and compiles the plugin's modules into the packaged game. That needs the C++ toolchain (Visual Studio 2022 or its Build Tools with the *Game development with C++* workload, and a Windows SDK). Enable the plugin first (see [Installation](getting-started/installation.md)).

    Tested with Voltweave 2.0.0 and Unreal Engine 5.8.4 on Windows 11 with the Visual Studio 2022 Build Tools: a clean Blueprint-only project with the plugin copied into `Plugins`, and the same project with the plugin installed into the engine's `Plugins/Marketplace` folder from a `BuildPlugin` build. Both packaged games loaded the plugin. **Not tested:** the real Epic Games launcher and Fab installation; nothing was bought or downloaded from Fab.

??? info "What was tested, what was found and why"
    * **Finding.** With the descriptor of the first 2.0.0 build, a Blueprint-only project packaged without errors but the packaged game stopped at start with "Plugin 'Voltweave' failed to load because module 'Voltweave' could not be found". The cause is in Unreal's own rule (read in the engine source of 5.8): plugins that live in the project's `Plugins` folder count as *enabled by default*, so the packaging tool saw no difference to the default and did not treat the project as a code project. No game binaries were built.
    * **Fix.** The descriptor now says `"EnabledByDefault": false`. The plugin differs from the default, Unreal treats the Blueprint-only project as a project that needs code, creates temporary targets (`Intermediate/Source`) and compiles the three modules into the game.
    * **Results (Voltweave 2.0.0, Unreal Engine 5.8.4, Windows 64-bit).** Plugin in `Plugins`, descriptor without the setting: the packaged game fails as described. Plugin in `Plugins`, descriptor with the setting: packaging compiles the modules, the packaged game mounts the plugin and starts without errors. Plugin installed into the engine (`Engine/Plugins/Marketplace`, from a `BuildPlugin` build, the way a store delivery is built): packaging compiles the project target against the precompiled modules, the packaged game starts without errors. A C++ project: works as before.
    * **Not tested.** The Epic Games launcher and Fab delivery themselves. The engine-install test above is a simulation. If the real delivery differs, the [issue tracker](support.md) is the place to say so.
    * **The check is repeatable:** `Tools/Release/Test-BlueprintOnlyPackage.ps1` in the development repository creates the clean project, packages it and starts the packaged game.

## By design

| Limitation | Why and what to do |
|---|---|
| The grid is a watt budget, not a circuit simulation. No volts, amperes, phases or frequency. | Fast, predictable, easy to tune. See [Grid limitations](concepts/limitations.md). |
| **Cable capacity (amperage) is not simulated.** A thin cable carries as much as a thick one. | Limit through breakers and fuses. |
| Cables are visual routes, not rope physics. They do not swing, tangle or collide with moving objects once built. | Place a cable again if the world changes. |
| A wire has at most 16 bends and 64 visual segments. | Break a very long run into two wires with a junction. |
| Every change of the grid is made by the server. | See [Multiplayer and replication](multiplayer.md). |
| The save data covers Voltweave state only, and **not** the health of faults, timer state and the time of day of environment sources. | See [Save and load](systems/save-load.md#what-is-not-saved). |
| Signals own their targets: a sensor that drives a generator also overrides the manual start. | Combine inputs with a logic gate. |
| The built-in sun and wind models are deterministic and simple. | Give your own values through the environment provider. |

## Known issues

| Issue | Detail |
|---|---|
| A socket can end up with more than one plug in some cases. | A socket stands for a node and has no occupied state of its own. Bound it with *Max Wires*. |
| The interaction line-of-sight tolerance is 20 cm. | A point close to the body of its own device can be used from a slight angle through the surface. The tolerance exists because the collision of a device is simple boxes. |
| No cover animations. | Cabinet doors and hatches do not open; the service points are plates and handles on the surface. |
| Open door leaves stand about 45 cm beyond the frame. | A visual issue of the sliding door. |
| The back of the solar panel and the fan blades read very dark in shadow. | Material and lighting. |
| The packaged demo is not code signed. | Windows SmartScreen may warn on first start. |
| The showroom level used for the marketing images is not part of the demo. | |
| Frame rate of the packaged demo: about 75 fps at 1080p on an RX 6600. | No quality setting for the sky atmosphere and the skylights. See [Performance](performance.md). |

## Multiplayer testing

Multiplayer behaviour was checked with **automated scenarios**: a dedicated server with two clients and a late joiner (19 of 19 checks, no state mismatch), also with 80 ms and 150 ms latency and 2 % to 5 % packet loss. A listen server was checked with a smoke run. **No manual session with two people was played for this release.**

## Documentation

* The code in this documentation was compiled against the plugin headers, and the Blueprint graphs were built and compiled in the Unreal Editor 5.8.
* The Blueprint screenshots show the editor as it was when the documentation was made.
* The Fab listing is linked from [Get Voltweave](resources.md). The trailer and the demo downloads are linked there. The demo project needs the Voltweave plugin from Fab: it is not inside the project zip. The Windows demo needs nothing else.
