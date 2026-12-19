# Core concepts

Read this page once. Everything else on the site uses these words.

## Node

A **node** is a component that takes part in the grid: a Power Source, a Power Consumer, a Switch, a Breaker or Fuse, a Battery or a Junction. A node belongs to an Actor, has a name (its component name) and has connections to other nodes. An Actor may hold several nodes.

## Network

Nodes that are connected through conducting nodes form a **network**. Networks are found automatically: connect two nodes and their networks merge, remove a connection or open a switch and a network splits. Inside a network the solver shares the available power between the consumers. Different networks are independent.

## Connection

A connection joins two nodes. In the core grid you make one in the editor with a cable Actor or *Initial Connections*, or at runtime with `ConnectTo`. In the gameplay layer a **wire** made by a player is a connection that also has a route and a visual.

## Socket and wire (gameplay layer)

A **socket** is a place on a device where a wire can be plugged in. It belongs to one node of the same Actor. A **wire** is a replicated Actor that connects two sockets: creating it connects the two nodes, destroying it disconnects them. Sockets decide what may be wired to what (type, direction, free slots).

## Device

A **device** is a ready-made Actor (diesel generator, work lamp, door and so on) with nodes, sockets, interaction points, visuals and sounds already set up. The thirteen devices are listed under [Included devices](../content/devices.md). You can also make your own from components: [Custom devices](../customization/custom-devices.md).

## Player components

Three components live on the **PlayerController** and turn input into server requests:

| Component | Job |
|---|---|
| Voltweave Wiring | Carry a cable, bend it, plug it in, rewire, remove. |
| Voltweave Interactor | Find the interactable the player aims at and use it. |
| Voltweave Builder | Place and remove devices. |

They have no input of their own. You call their functions from Enhanced Input, legacy input or a menu.

## Signal (automation)

A **signal** is an on/off output of a Timer, Threshold Sensor or Logic Gate component that drives devices: it closes a switch, starts a generator, enables a socket. Signals are evaluated a few times per second on the server.

## Authority

The server (or a standalone or listen-server host) simulates the grid and is the only one that may change it. Clients display the replicated state and ask the server through the player components. See [Time, updates and authority](time-and-authority.md) and [Multiplayer](../multiplayer.md).

## Power values

| Value | Unit | Meaning |
|---|---|---|
| Watts (W) | power | What a source can deliver and a consumer asks for. |
| Watt seconds (Ws) | energy | What a battery stores. 3,600,000 Ws is one kilowatt hour. |
| Satisfaction | 0 to 1 | How much of its demand a consumer receives. |
| Heat | 0 to 1 | A protection device's thermal state. At 1 it trips. |

## The words you will see in the editor

| You see | It is |
|---|---|
| *Voltweave Power Source* | A node that supplies power. |
| *Voltweave Power Consumer* | A node that takes power. |
| *Voltweave Socket* | A plug-in place for a wire. |
| *Voltweave Interactable* | A part of a device a player can use. |
| *Voltweave Persistent Id* | A stable identity for save and load. |
| *Runtime State* category | Live values that change while playing (read only). |

Next: [Power grid architecture](architecture.md).
