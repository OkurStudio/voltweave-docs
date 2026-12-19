# Power generation

A source supplies power to its network. Everything that produces power in Voltweave is a **Voltweave Power Source** component (`UVWVSourceComponent`) with something around it that decides when and how much: a fuel tank, an environment source, a fault, a signal.

## The Power Source node

| Property | Default | Meaning |
|---|---|---|
| Max Output Watts | 1000 | What the source can deliver at best. |
| Running | on | Whether the source supplies power. |
| Output Scale | 1 | A multiplier from 0 to 1. Environment sources and faults use it. |

The available power is `MaxOutputWatts × OutputScale` while the source runs. Runtime state: *Output Watts* (what it delivers right now) and *Load Fraction* (output divided by available power).

Functions (server only): **Set Running**, **Set Max Output Watts**, **Set Output Scale**. Anywhere: **Get Output Watts**, **Get Available Watts**, **Get Load Fraction**. Events: **On Running Changed**, **On Output Changed**. More on the component: [Power Source](../components/source.md).

## Sources among the devices

| Device | Output | Driven by |
|---|---|---|
| Voltweave Diesel Generator | 5000 W | Fuel tank, started and stopped by hand |
| Voltweave Solar Panel | 1500 W | The day cycle |
| Voltweave Wind Turbine | 2500 W | The wind |
| Voltweave Battery Rack, Voltweave Portable Power Station | see [Storage](storage.md) | Charge |

All numbers are defaults and every component can be edited per instance.

## The diesel generator

The generator is the example of a complete source: a 5 kW Power Source, a 60 L [fuel tank](fuel.md), a [fault](faults-repair.md) component, a [panel](distribution-protection.md#panels-and-the-network-snapshot) for its screen, two output sockets (*Outlet A* and *Outlet B*) and three interaction points:

| Interaction point | Kind | What it does |
|---|---|---|
| StartStop | Toggle Source | Starts the generator, or stops it. An empty tank refuses to start. |
| Refuel | Refuel | Adds 10 L of fuel per use. |
| Service | Repair | Repairs a damaged generator step by step. |

The generator **starts switched off**. A player starts it with the use input; a script starts it with **Try Start Source** on the fuel tank (see [Fuel system](fuel.md)).

![A running generator and its screen](../assets/img/demo/p16_generator_hud.jpg)

## Several sources in one network

Sources add up. Two generators connected to the same network share the load in proportion to their capacity, and a network that loses one of them keeps running on the other. See [Redundancy](../scenarios/redundancy.md) and [Sharing power](../concepts/sharing-power.md).

## Starting and stopping a source from a Blueprint

<figure markdown class="vwv-graph">
  ![Blueprint graph: Event BeginPlay, Delay 5 seconds, Set Running with Power Source as target and New Running unticked](../assets/img/blueprints/generator-timer.png)
  <figcaption>An Actor with a Voltweave Power Source that switches itself off five seconds after the game starts.</figcaption>
</figure>

For a generator that has a fuel tank, use **Try Start Source** instead of **Set Running** with true, so an empty tank cannot be started by script.
