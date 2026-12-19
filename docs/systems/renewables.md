# Renewable energy

A **Voltweave Environment Source** (`UVWVEnvironmentSourceComponent`) makes a power source follow the weather. A solar panel produces by day, a wind turbine with the breeze.

## How it works

The component sits next to a *Voltweave Power Source* on the same Actor. A few times per second (twice per second) on the server it computes a factor from 0 to 1 and sets the source's *Output Scale* to it. The scale replicates, so clients see the same output. The power available is `Max Output Watts × Output Scale`.

| Property | Default | Meaning |
|---|---|---|
| Kind | Solar | `Solar`, `Wind` or `Custom` (only your provider decides). |
| Source Name | empty | The name of the source to drive. Empty means the first source of the Actor. |
| Use Provider | on | Ask your own environment provider first (see below). |
| Day Length Seconds | 600 | Solar: how long a day lasts. |
| Start Time Of Day | 0.4 | Solar: 0 to 1, where the day starts. |
| Cloud Strength | 0.3 | Solar: how much clouds reduce the output. |
| Average Wind | 0.5 | Wind: the typical wind strength. |
| Gustiness | 0.4 | Wind: how much the wind varies. |
| Smoothing Seconds | 2 | The output follows the target over this time. |

The built-in models are deterministic and need nothing from your project.

| Device | Output | Environment |
|---|---|---|
| Voltweave Solar Panel | 1500 W | Solar |
| Voltweave Wind Turbine | 2500 W | Wind; the rotor turns with the output |

## Using your own day and weather

Implement `IVWVEnvironmentProvider` on the **GameState** or the **WorldSettings**. Every environment source then asks it first. The function returns the strength for a kind from 0 (none) to 1 (best). Return a negative value to let the built-in model decide.

```cpp title="MyWeatherState.h"
--8<-- "MyWeatherState.h"
```

```cpp title="MyWeatherState.cpp"
--8<-- "MyWeatherState.cpp"
```

Set the class as your Game Mode's *Game State Class*, and drive `Daylight` and `WindStrength` from your day and night system. In a Blueprint child of your GameState, add the **Voltweave Environment Provider** interface under *Class Settings > Interfaces* and implement **Get Environment Factor**.

!!! note "Server side"
    The environment source runs on the server. Make sure the GameState function returns the right values on the server; clients do not evaluate it.

## Make your own solar panel

1. Create an Actor Blueprint with a *Voltweave Power Source* (for example 1000 W).
2. Add a *Voltweave Environment Source* and leave *Kind* at *Solar*.
3. Add sockets or connect the Actor by a cable, and play.

The [solar panel scenario](../scenarios/solar-panel.md) builds the same thing step by step with the core Actors.
