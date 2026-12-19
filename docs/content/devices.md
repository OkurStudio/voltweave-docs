# Included devices

Voltweave 2.0 ships thirteen ready-made devices. Each is a replicated Actor with the Voltweave components already set up: a game-ready mesh, sockets for cables, interaction points, sounds, and visuals that follow the real state of the device on the server and on every client. Drop one into a level, plug cables into its sockets and it works.

![The devices of the demo hall](../assets/img/brand/17_whats_included.jpg)

Devices are the **functional** part of a scene. The [decorative props](meshes-materials.md) (barrels, crates, pipes, shelves) are plain static meshes and never take part in the grid.

The devices are C++ classes in the class group `Voltweave`. Find them under *Place Actors > All Classes* (search for "Voltweave"), or pick one as the parent when you create a Blueprint class.

## The catalog

| Device | C++ class | What it does | Sockets (direction) | Interaction points |
|---|---|---|---|---|
| Voltweave Diesel Generator | `AVWVDieselGenerator` | 5 kW source with a 60 L fuel tank, an instrument screen, a fuel needle, engine sound. Starts switched off. | *OutletA*, *OutletB* (output) | *StartStop*, *Refuel*, *Service* |
| Voltweave Solar Panel | `AVWVSolarPanel` | 1.5 kW source that follows the day. | *Output* (output) | *Service* |
| Voltweave Wind Turbine | `AVWVWindTurbine` | 2.5 kW source that follows the wind. The rotor turns with the output. | *Output* (output) | *Service* |
| Voltweave Battery Rack | `AVWVBatteryRack` | 1 kWh battery bank (3,600,000 Ws) with a status screen. | *TerminalA*, *TerminalB* (both ways) | *Service* |
| Voltweave Portable Power Station | `AVWVPowerStation` | 100 Wh battery (360,000 Ws). | *Terminal*, *TerminalB* (both ways) | *Service* |
| Voltweave Distribution Box | `AVWVDistributionBox` | Junction with four outlets, two cables each. | *Outlet1* to *Outlet4* (both ways) | *Service* |
| Voltweave Breaker Cabinet | `AVWVBreakerCabinet` | Breaker rated 3000 W with a line input and a load output. It trips on overload. | *LineIn*, *LoadOut* (both ways) | *Handle*, *Service* |
| Voltweave Control Console | `AVWVControlConsole` | Main feeder switch, a status screen and three gauges that show supply, demand and load. | *In*, *Out* (both ways) | *MainSwitch*, *Service* |
| Voltweave Work Lamp | `AVWVWorkLamp` | 150 W lamp on a stand. | *Inlet* (input) | *Switch* |
| Voltweave High Bay Lamp | `AVWVHighbayLamp` | 200 W hanging hall lamp. | *Inlet* (input) | none |
| Voltweave Wall Lamp | `AVWVWallLamp` | 80 W caged wall lamp. | *Inlet* (input) | none |
| Voltweave Ventilation Fan | `AVWVVentFan` | 400 W fan that spins up while powered. | *Inlet* (input) | *Switch* |
| Voltweave Sliding Door | `AVWVSlidingDoor` | 250 W electric double door. It opens while powered, with a 2.26 m opening. | *Inlet* (input) | *Service* |

All numbers are defaults. Every component of a device is a normal Voltweave component that you can edit on each instance in the Details panel.

Two abstract base classes are the foundation for your own devices: `AVWVDevice` (components, sockets, visuals, parts) and `AVWVConsumerDevice` (a device that consumes power). See [Custom device creation](../customization/custom-devices.md).

## Who connects to whom

A cable joins an *output* with an *input* (or anything with a both-ways socket). Generators and solar panels offer outputs, lamps, fans and doors take inputs, and distribution box, breaker cabinet, console and batteries pass power both ways. So a generator outlet can feed a lamp directly, a lamp cannot feed a lamp, and two generator outlets cannot be joined. The rules are described in [Runtime cable system](../systems/runtime-cables.md#sockets).

## Component names

Interaction points and signals refer to components by name. The devices use these names:

| Device | Components (besides the mesh parts, sockets and interaction points) |
|---|---|
| Diesel Generator | `Power` (source), `Fuel`, `Fault`, `Panel`, `Feedback` |
| Solar Panel | `Power`, `Sun` (environment source), `Fault` |
| Wind Turbine | `Power`, `Wind` (environment source), `Fault` |
| Battery Rack, Power Station | `Battery`, `Fault`, `Feedback` |
| Distribution Box | `Junction`, `Fault` |
| Breaker Cabinet | `Breaker`, `Fault` |
| Control Console | `Feeder` (switch), `Panel`, `Fault` |
| Lamps, Fan, Door | `Load` (consumer), `Fault`, and `Light` and `Feedback` on the lamps |

Select a device in the Outliner to see them in the Details panel.

## Making a device your own

Every device has a **Look** section:

* **Override Paint** and **Paint Color** repaint the main paint slot without touching a material. **Wear Amount** and **Grime Amount** (0 to 1) control edge wear and dirt. **Paint Slots** lists the material slots that receive these settings (default `Paint_Main`).
* The colours of the other parts (`Paint_Red`, `Paint_Blue`, `Metal_Raw`) are material instances in *Voltweave Content/Art/Materials*. Duplicate one and assign it to a slot to restyle further.
* **Freeze Visuals** keeps a device in the pose you gave it, for screenshots.

## Live instruments

Screens, gauge needles, lamps and moving parts are driven from the replicated state, so every player sees the same values.

* Screens use the material instance `MI_VWV_ScreenLive` (master `M_VWV_ScreenLive`). It shows three bars and RUN, FAULT and power lamps. A device sets them with `SetScreen`; you can drive the screen of your own mesh by giving a slot this material and setting the parameters `Bar0`, `Bar1`, `Bar2`, `Run`, `Fault` and `Power`.
* Needles are separate meshes (`SM_VWV_Needle`) that the device rotates.
* LED slots use `M_VWV_LED` (`Color`, `Emissive`), driven by the [State Feedback](../components/feedback.md) component.

## Sound

Devices play the synthesised sounds of the plugin for their events: spark, repair, breaker trip, generator start, stop and sputter, power up, door motor. They are Sound Wave assets under *Voltweave Content/Audio*. Assign your own sounds in a Blueprint child of a device to replace them.

## Using devices in Blueprint and C++

A device is a normal Actor class. Place it with **Spawn Actor from Class** (on the server) or the **Voltweave Builder**, find its components with **Get Component by Class** and connect it to other devices with a cable, **Connect To** or the player's wiring. The [Playable demo guide](../demo.md) shows all of them together.

!!! tip "Start with the generator"
    The diesel generator is the best example of a complete device. Look at the class `AVWVDieselGenerator` (the plugin source is included) to see how the node, fuel tank, fault, panel and interaction points fit together.
