# Blueprint integration

Everything in Voltweave works from Blueprints. This page is the map: where to find the nodes, which ones you need for a given job, and the rules that keep your graphs correct in multiplayer. For the core nodes (connect, disconnect, network info) see [Blueprint basics](../guides/blueprint.md). The step-by-step builds are in the [tutorials](../tutorials/index.md).

## Find the nodes

Right click in a graph and type "Voltweave" or the name of the function.

| You want to | Nodes |
|---|---|
| Add a component | In the **Components** panel: *Add* and search "Voltweave". The full list is below. |
| Connect nodes at runtime (server) | **Connect To**, **Disconnect From**, **Disconnect All**, **Connect Actors** (see [Wiring](../guides/wiring.md)) |
| Read the grid | **Get Voltweave Grid**, **Get Network Info** |
| Let players pull cables | On the PlayerController's *Voltweave Wiring*: **Find Target Socket**, **Begin Wiring**, **Add Waypoint**, **Remove Last Waypoint**, **Commit Wiring**, **Cancel Wiring**, **Is Wiring**, **Update Preview**, **Clear Preview**, **Place Wire**, **Pick Up Wire End**, **Remove Wire** |
| Use devices | On *Voltweave Interactor*: **Find Interactable**, **Interact**. On *Voltweave Interactable*: **Get Prompt Text**, **Get Action Text** |
| Place and remove devices | On *Voltweave Builder*: **Get Placement Transform**, **Place Device**, **Remove Device**, **Get Placed Devices** |
| Save and load | **Get VWVSave Subsystem**, then **Save to Slot**, **Load from Slot**, **Capture World**, **Restore World** |
| Read the network summary | **Get VWVSnapshot Subsystem**, **Get Network Snapshot**, **Get Snapshot for Node**; or a *Voltweave Panel* |
| Damage and repair | On *Voltweave Fault*: **Apply Damage**, **Repair**, **Set Health** |
| Fuel | On *Voltweave Fuel Tank*: **Refuel**, **Try Start Source**, **Set Fuel Liters** |
| Signals | On *Voltweave Timer*: **Trigger**, **Reset Timer**. On a sensor: **Read**. On any signal: **Get Output**, **Resume Signal** |

!!! note "The node names"
    Blueprint labels follow the C++ names, so the world subsystems appear as **Get VWVSave Subsystem**, **Get VWVSnapshot Subsystem** and **Get VWVWiring Subsystem**, the way the editor shows them.

## Components you can add

*Voltweave Battery*, *Breaker / Fuse*, *Builder*, *Environment Source*, *Fault*, *Fuel Tank*, *Interactable*, *Interactor*, *Junction*, *Logic Gate*, *Panel*, *Persistent Id*, *Power Consumer*, *Power Source*, *Socket*, *State Feedback*, *Switch*, *Threshold Sensor*, *Timer* and *Wiring*.

![The Voltweave components in the Add Component list of the Unreal Editor](../assets/img/editor/add-component-list.png)

The ones that talk to the server (*Wiring*, *Interactor*, *Builder*) belong on the PlayerController.

## Events

Bind an event by selecting the component in the Components panel and clicking **+** next to the event in **Details**. Or use **Assign** nodes in the graph.

| Component | Events |
|---|---|
| Power Consumer | **On Power State Changed** (Consumer, New State, Old State), **On Power Level Changed** |
| Any node | **On Energized Changed** |
| Power Source | **On Running Changed**, **On Output Changed** |
| Switch | **On Switch Changed** |
| Breaker / Fuse | **On Protection State Changed**, **On Tripped** |
| Battery | **On Battery State Changed** |
| Fuel Tank | **On Fuel Low**, **On Fuel Empty**, **On Refueled** |
| Fault | **On Faulted**, **On Repaired**, **On Health Changed** |
| Interactable | **On Interacted** |
| Interactor | **On Interaction Rejected** |
| Socket | **On Wires Changed** |
| Wiring | **On Wiring Started**, **On Wiring Ended**, **On Wiring Changed**, **On Wire Rejected**, **On Wire Built**, **On Wire Rebuilt** |
| Builder | **On Device Placed**, **On Device Removed**, **On Placement Rejected** |
| Panel | **On Panel Updated** |
| Threshold Sensor, Timer, Logic Gate | **On Output Changed** |
| Snapshot subsystem | **On Snapshot Updated** |
| Grid subsystem | **On Network State Changed**, **On Grid Solved**, see [Events](../api/events.md) |

Which of them run where is in the [reference](../api/reference-gameplay.md). As a rule, **state events fire on the server and on every client**; rejection events go only to the requesting player.

## A full example: door, generator, save

<figure markdown class="vwv-graph">
  ![On Power State Changed with a Branch on Powered](../assets/img/blueprints/power-door.png)
  <figcaption>React to power: the door tutorial.</figcaption>
</figure>

<figure markdown class="vwv-graph">
  ![F5 saves, F9 loads and reads the restore report](../assets/img/blueprints/save-load.png)
  <figcaption>Quick save and load: the save page explains the report.</figcaption>
</figure>

## Rules that keep a graph correct

1. **Server only changes.** Functions that change the grid (**Set Running**, **Set Closed**, **Connect To**, **Apply Damage**, **Refuel**, **Place Wire**...) do nothing on a client. They log a rate-limited warning.
2. **Ask the server from the client.** For player actions use the components that send RPCs for you (wiring, interactor, builder), or your own *Run on Server* event on the PlayerController. Never call a server-only function from client code and expect it to work.
3. **React to events instead of polling.** An event fires once per change on every machine; **Event Tick** with a Get node does the same work 60 times per second.
4. **Do not trust a client.** Validate your own custom requests on the server. Override **Can Interact** in a Blueprint child of the interactable for keys and items.
5. **Names are strings.** *Target Name*, *Node Name*, *Source Name* and *Component Name* are the **component names** you see in the Components panel. A typo logs a warning and shows up in *Build > Check Map*.
6. **Replicates must be ticked** on every Actor with a Voltweave node or socket.

## Blueprint or C++?

Both work with the same names. The C++ API is described in [C++ integration](../guides/cpp.md), and the generated [reference](../api/reference.md) lists every class, function and property that Blueprints can see.
