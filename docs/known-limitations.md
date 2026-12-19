# Known limitations

What Voltweave 2.0.0 does not do, and what is known to be imperfect. The list separates what is by design from what is a known issue. Nothing here is hidden: if you run into something that is not listed, [report it](support.md).

## Supported versions and platforms

| | Status |
|---|---|
| Unreal Engine | **5.8** (the plugin descriptor names 5.8.0, tested with 5.8.3) |
| Platform | **Windows 64-bit** |
| Other engine versions and platforms | Not tested and not supported |
| Language | C++ plugin. Blueprints are fully supported, but see the next note |

!!! warning "Blueprint-only projects"
    The plugin is a C++ plugin, distributed as source and compiled when the project opens. A project without C++ source needs a C++ toolchain once. In a check with a packaged Blueprint-only test project the plugin module could not be loaded ("module could not be found"), while a C++ project worked. How a plugin installed through the Fab launcher behaves in a Blueprint-only project has **not** been confirmed. Until it is, use a project with a C++ module (it can be empty) when you package a game. See [Installation](getting-started/installation.md).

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
* The Fab listing and the downloads of the demo are linked from [Get Voltweave](resources.md) once they exist.
