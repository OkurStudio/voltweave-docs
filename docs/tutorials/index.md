# Tutorials

Six short tutorials that grow one project from a single lamp to automation and multiplayer. Each page can be followed on its own, and each one ends with something you can run.

| # | Tutorial | You build | Needs |
|---|---|---|---|
| 1 | [A generator and a lamp](generator-and-lamp.md) | Your own source and lamp Actors, and a door that reacts to power | Blueprint |
| 2 | [A switch and a breaker](switch-and-breaker.md) | A switch, an overload and a breaker that trips | Blueprint |
| 3 | [Players pull cables](player-wiring.md) | A controller that wires, uses devices and places a lamp | Blueprint, optional C++ |
| 4 | [A battery and automation](battery-automation.md) | A generator that starts when the battery is low | Blueprint or C++ |
| 5 | [Solar power and the weather](solar-weather.md) | A solar panel that follows your own day and night | Blueprint, optional C++ |
| 6 | [Checking multiplayer](multiplayer-check.md) | A test session with a server and two clients | Editor |

## Before you start

* Unreal Engine 5.8 and Voltweave [installed and enabled](../getting-started/installation.md), with *Show Plugin Content* on.
* A level to work in. A blank level is fine.
* For the C++ parts: a C++ game module that has `Voltweave` and `VoltweaveGameplay` in its `Build.cs`.

## Conventions

* Names such as **Add Component** or **Get Player Viewpoint** are the labels you see in the editor.
* The Blueprint pictures are real screenshots of graphs that were built and compiled in the Unreal Editor 5.8 for this documentation, so the node names and connections are what you get.
* Every C++ listing is compiled against the plugin headers whenever the documentation is built.
