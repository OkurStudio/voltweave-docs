# Introduction and features

Voltweave is a power grid for Unreal Engine games. It answers questions such as "is this lamp powered?", "what happens when the generator runs out of fuel?" and "what if a player plugs a cable into the wrong place?", on the server and on every client, without you writing a simulation.

It has two layers that you can adopt separately:

| Layer | What it gives you | Module |
|---|---|---|
| **Core grid** | Nodes (source, consumer, switch, breaker or fuse, battery, junction), a solver that shares power between them, events, a cable Actor for the editor, debugging tools. Existed since 0.1.0. | `Voltweave` |
| **Gameplay layer** (new in 2.0) | Sockets and runtime wires, player components for wiring, interacting and building, 13 devices, fuel, faults, automation, environment sources, panels, save and load. | `VoltweaveGameplay` |

An editor module, `VoltweaveEditor`, adds the debugger tab, the wiring visualizer and the Map Check findings. All three modules live in one plugin folder.

![Every wire is a real connection](assets/img/brand/03_grid_overview.jpg)

## Features

| Feature | What you get | Read more |
|---|---|---|
| Sources | Generators, solar panels, wind turbines, mains: capacity, on/off, output scale | [Power generation](systems/generation.md) |
| Consumers | Lamps, machines, doors: demand, priority, brownouts, all-or-nothing | [Power Consumer](components/consumer.md) |
| Storage | Batteries that charge from surplus and discharge on shortage | [Battery and energy storage](systems/storage.md) |
| Protection | Breakers and fuses with a thermal curve and instant short-circuit trip | [Distribution and protection](systems/distribution-protection.md) |
| Runtime cables | Carry a cable, bend it, plug it in, rewire, remove | [Runtime cable system](systems/runtime-cables.md) |
| Fuel | Consumption that follows the load, refuelling, low and empty events | [Fuel system](systems/fuel.md) |
| Faults | Health, damage, repair interactions, effects | [Faults and repair](systems/faults-repair.md) |
| Building | Players place and remove devices, server checked | [Runtime building](systems/building.md) |
| Automation | Timers, threshold sensors with hysteresis, logic gates with loop protection | [Automation and logic](systems/automation.md) |
| Environment | Day and night, clouds and wind drive solar and wind sources | [Renewable energy](systems/renewables.md) |
| Save and load | Versioned save of settings, wiring, routes and placed devices | [Save and load](systems/save-load.md) |
| Multiplayer | Server authoritative, tested with a dedicated server, two clients and a late joiner | [Multiplayer](multiplayer.md) |
| Devices and art | 13 devices, 37 meshes, one master material, 26 sounds | [Included devices](content/devices.md) |
| Demo | A first person facility with ten objectives, as a packaged build and a project | [Playable demo guide](demo.md) |

## What it is not

* It is not an electrical engineering simulator. It shares watts between consumers and tracks energy in batteries and heat in protection devices; it does not solve voltage, current or phase. Cable capacity (amperage) is not simulated. See [Known limitations](known-limitations.md).
* It is not a save game framework or an inventory. It saves its own state and offers hooks for yours.
* The plugin has no input mapping of its own: you call its functions from your input handling. The [Quick start](getting-started/quick-start.md) shows how.

## Who this documentation is for

You can follow it if you know how to create an Actor Blueprint, add components, and bind an event. The [tutorials](tutorials/index.md) are Blueprint first, and the C++ parts only assume that you have a C++ game module. The pages never ask you to edit the plugin.

## Supported versions

| | |
|---|---|
| Engine | Unreal Engine **5.8** |
| Platform | **Windows 64-bit** |
| Plugin version described | **2.0.0** |

Other engine versions and platforms (Linux, console, mobile, macOS) are not supported in this release and have not been tested.
