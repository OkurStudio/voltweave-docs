# Distribution and protection

Power has to get from the generators to the lamps. Voltweave has three devices for that, a model for overloads, and a way to show the result on screens.

![The breaker trips, the player resets it](../assets/img/demo/p07_overload.jpg)

## Distribution devices

| Device | What it is | Sockets | Interaction |
|---|---|---|---|
| Voltweave Distribution Box | A junction with four outlets. It conducts and does nothing else. | four outlets, two cables each | Service (repair) |
| Voltweave Breaker Cabinet | A breaker rated 3000 W with a line input and a load output. It trips on overload. | *LineIn* and *LoadOut* | *Handle* (open, close or reset) and *Service* |
| Voltweave Control Console | A main feeder switch with a status screen and three gauges that show the network. | *In* and *Out* | *MainSwitch* and *Service* |

A cable from a generator outlet to the *LineIn* of the cabinet, and a cable from *LoadOut* to the distribution box, gives a protected feeder. Lamps and fans plug into the box.

## Protection model

A breaker or fuse measures the power that flows through it. When the flow exceeds the rating it heats up on an inverse-time curve and opens when it gets too hot. Above *Instant Trip Ratio* times the rating it trips at once, like a short circuit. The model is described on [Protection devices](../concepts/protection.md) and the component on [Breaker and Fuse](../components/protection.md).

In a game this means: plug too many consumers into a feeder and the breaker trips after a few seconds. The player walks to the cabinet, reduces the load and resets the breaker with the *Handle* interaction.

!!! tip "Shape the difficulty"
    *Rated Watts*, *Time To Trip At Double Load* and *Auto Reset Delay Seconds* decide how forgiving the cabinet is. Set the auto reset for a relaxed game and leave it at 0 for one that demands attention.

## Interaction kinds that act on protection

| Kind | What it does |
|---|---|
| Toggle Breaker | Opens a closed breaker, closes an open or tripped one, replaces a blown fuse. |
| Reset Protection | Only brings a tripped breaker or a blown fuse back. It never switches anything off. |
| Toggle Switch | Opens or closes a switch node. |

## Panels and the network snapshot

A screen on a device needs numbers about its network. The numbers exist where the grid is simulated; for clients Voltweave sends a small summary.

**Voltweave Panel** (`UVWVPanelComponent`) collects the readings a screen needs and fires **On Panel Updated** only when a reading changed. It works on clients.

| Panel reading | Meaning |
|---|---|
| `bValid`, `bEnergized` | The panel found its node, and the node has power. |
| `NetworkId`, `NodeCount` | Which network it belongs to and how large it is. |
| `SupplyWatts`, `DemandWatts`, `DeliveredWatts` | Network totals. |
| `LoadFraction`, `bOverloaded` | Delivered against available, and whether demand exceeds supply. |
| `BatteryFraction`, `FuelFraction` | Charge and fuel level, or -1 if the Actor has none. |

Properties: *Node Name* (the node whose network is read) and *Update Interval* (0.2 s).

The totals reach clients through the **grid snapshot**: one replicated Actor per world that carries a small summary per network. It checks four times per second and sends only changes, rounded to 10 W, so a steady grid costs no bandwidth. `UVWVSnapshotSubsystem` gives access on the server and on clients: `GetNetworkSnapshot(NetworkId)`, `GetSnapshotForNode(Node)`, `GetAllSnapshots()` and the event **On Snapshot Updated**.

A wall screen, as an Actor that consumes 20 W and shows what its network delivers:

```cpp title="MyPanelDisplay.h"
--8<-- "MyPanelDisplay.h"
```

```cpp title="MyPanelDisplay.cpp"
--8<-- "MyPanelDisplay.cpp"
```

## State on the device itself

Lamps, LEDs, gauge needles and moving parts of the devices follow the replicated state of their nodes, so every player sees the same. If you do not want to write that yourself for your own Actors, the core [State Feedback](../components/feedback.md) component drives lights and materials from a node with no scripting.
