# Fuel system

A **Voltweave Fuel Tank** (`UVWVFuelTankComponent`) makes a power source burn fuel. When the tank is empty, the source stops.

![Refuelling a generator](../assets/img/demo/p14_refuel.jpg)

## How it works

Add the component next to a *Voltweave Power Source* on the same Actor. While the source runs it burns fuel:

```text
liters per hour = Idle Liters Per Hour + (Full Load Liters Per Hour - Idle Liters Per Hour) × load of the source
```

A generator that feeds more lamps empties faster. The tank stops the source when it is empty (**On Fuel Empty**) and tells you when it is low (**On Fuel Low**, below *Low Fuel Fraction*).

| Property | Default (component) | Meaning |
|---|---|---|
| Capacity Liters | 60 | Size of the tank. |
| Initial Fill Fraction | 0.5 | Fill level at the start, 0 to 1. |
| Idle Liters Per Hour | 2 | Consumption of a running source without load. |
| Full Load Liters Per Hour | 14 | Consumption at full load. |
| Time Scale | 1 | Speeds consumption up for gameplay. The Voltweave Diesel Generator uses 20, so 60 L do not last real hours. |
| Low Fuel Fraction | 0.15 | Below this fill level **On Fuel Low** fires. |
| Source Name | empty | The name of the source this tank feeds. Empty means the first source of the Actor. |

## Functions

| Function | Use |
|---|---|
| `Refuel(Liters)` | Adds fuel and returns the accepted amount (the tank may be nearly full). |
| `SetFuelLiters(Liters)` | Sets the level directly. |
| `TryStartSource()` | Starts the source, but refuses an empty tank. Use it instead of **Set Running** with true. |
| `GetFuelLiters()`, `GetFillFraction()` | Read the level. |
| `GetSecondsRemaining()`, `GetCurrentLitersPerHour()` | For a gauge or a warning. |

Events: **On Fuel Low**, **On Fuel Empty**, **On Refueled**. They fire on the server and on the clients.

Refuelling by the player is an interaction: an interactable of kind *Refuel* adds *Fuel Liters Per Use* (default 10) per use. The device does the rest: the red fuel cap of the generator is that interactable. See [Faults and repair](faults-repair.md#interactables) for how interactions work.

## Your own refuelable things

Implement `IVWVRefuelable` (functions `AddFuel` and `GetFuelFraction`) on your own Actors if tools or interactions should refuel them without knowing their class. The fuel tank component implements it.

## Replication

The fill level replicates in steps of 0.1 L, so a running generator does not flood the network. Clients see the level and the events; only the server changes it.

## Example: a generator that stops by itself

An Actor with a source and a fuel tank, started by script: [Automation and logic](automation.md#example-a-generator-that-starts-when-the-battery-is-low) shows a complete C++ Actor that uses a tank and a sensor.
