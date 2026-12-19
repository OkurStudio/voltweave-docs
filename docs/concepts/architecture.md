# Power grid architecture

This page shows how the pieces fit together, so you know where to look when something does not behave.

## Modules and layers

```mermaid
flowchart TB
  subgraph Game["Your game"]
    PC["PlayerController<br/>Wiring, Interactor, Builder"]
    GM["Game state or world settings<br/>(optional IVWVEnvironmentProvider)"]
    SG["Your save game<br/>(optional)"]
  end
  subgraph Gameplay["VoltweaveGameplay (runtime)"]
    DEV["Devices, sockets, wires"]
    SIG["Fuel, faults, signals, environment"]
    SNAP["Snapshot and panels"]
    SAVE["Save subsystem"]
  end
  subgraph Core["Voltweave (runtime)"]
    NODES["Node components"]
    GRID["Grid subsystem and solver"]
  end
  ED["VoltweaveEditor (editor only)<br/>debugger, visualizer, Map Check"]
  PC --> DEV
  GM --> SIG
  SG --> SAVE
  DEV --> NODES
  SIG --> NODES
  SNAP --> GRID
  SAVE --> DEV
  NODES --> GRID
  ED -.-> GRID
```

* The **core** knows nothing about players. It owns the nodes, the network graph and the solver.
* The **gameplay layer** only uses the public API of the core: sockets and wires create and remove connections, sensors read node values, fuel tanks and fault components start and stop sources.
* The **editor module** is never part of a packaged game.

## One frame of the grid

1. A change happens on the server: a player plugs in a wire, a switch is flipped, a fuel tank runs empty, a signal changes.
2. The change marks the affected networks dirty. The grid subsystem re-solves them when needed. The solver is plain C++ and does not allocate Unreal objects.
3. The solver gives every node a result (granted watts, output watts, flow, battery power).
4. The nodes apply the result, update their replicated properties and raise events on the server.
5. The replicated properties arrive on the clients, where the same events fire from the property notifications.

Measured costs are on the [Performance](../performance.md) page.

## What replicates

| What | How | Where it is used |
|---|---|---|
| Node state (energized, network id, per type values) | Replicated properties of the node components | Visuals, sounds, HUD |
| Wires | Replicated Actors with at most 16 quantized route points | Cable visuals and late join |
| Sockets, interactables | Replicated enabled flags and use counters | Prompts, animation |
| Fuel, health | Coarse steps (0.1 L, 0.1 health) | Gauges, repair prompts |
| Network totals | One snapshot Actor per world, change only, four checks per second, rounded to 10 W | Panels and screens on clients |
| The cable a player is carrying | To the owning player only | Carry preview |

Requests go the other way, as server RPCs on the player components. The server validates every one of them and answers a refusal only to the player who asked.

## Where state lives

| State | Owner |
|---|---|
| The grid, wires, sockets, fuel, health | The server |
| Input, the cable preview, UI | The local client |
| Your inventory, progress, positions of ordinary Actors | Your game |

[Save and load](../systems/save-load.md) captures the first row, and leaves the other rows to you.

## Extension points

| You want to | Use |
|---|---|
| React to anything that changes | The events of the components and the grid subsystem ([Events](../api/events.md)) |
| Limit cable per player | The wire inventory interface ([Runtime cable system](../systems/runtime-cables.md#limiting-cable-with-an-inventory)) |
| Use your own day and weather | The environment provider interface ([Renewable energy](../systems/renewables.md)) |
| Add a device | Components on your own Actor ([Custom device creation](../customization/custom-devices.md)) |
| Decide who may use a thing | Override `CanInteract` on the interactable ([Faults and repair](../systems/faults-repair.md)) |
| Drive screens | The panel component and the snapshot subsystem ([Distribution and protection](../systems/distribution-protection.md#panels-and-the-network-snapshot)) |
