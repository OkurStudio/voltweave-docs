# Custom device creation

A device is an Actor with a mesh and a few Voltweave components. You do not need to derive from a Voltweave class: any replicated Actor with a node, a socket and (if you want) an interaction point behaves like the shipped devices. This page builds a pump station in Blueprints and in C++.

## The recipe

| You want | Add this component |
|---|---|
| The device uses power | **Voltweave Power Consumer** (or a Power Source, Battery, Switch, Breaker, Junction) |
| Players can plug a cable into it | **Voltweave Socket**, with *Node Name* set to the node component |
| Players can switch it, repair it, refuel it | **Voltweave Interactable** with a *Kind* and *Target Name* |
| It can be damaged | **Voltweave Fault**, plus an Interactable of kind *Repair* |
| It lights up, glows or changes materials | **Voltweave State Feedback** |
| It shows numbers on a screen | **Voltweave Panel** |
| It survives a save and load, and can be placed by players | **Voltweave Persistent Id** |

Tick **Replicates** on the Actor, or clients will not see anything.

## In Blueprints

1. **Create the Actor.** *Add > Blueprint Class > Actor*, name it `BP_PumpStation`. Tick **Replicates**. Add a mesh as the root.
2. **The node.** Add **Voltweave Power Consumer** and name it `Motor`. Set *Requested Watts* to 400.
3. **The socket.** Add **Voltweave Socket**, name it `PowerInlet`. Move it to where the plug should be, and turn it so its **forward arrow (red X)** points away from the mesh, because the cable leaves along it. Set *Node Name* to `Motor`, *Direction* to **Input** and *Display Name* to "Pump power".
4. **The switch.** Add **Voltweave Interactable** `Switch` on a visible part of the mesh. *Kind* **Toggle Consumer**, *Target Name* `Motor`, *Display Name* "Pump".
5. **The fault.** Add **Voltweave Fault** `Fault` with *Node Name* `Motor` and *Effect* **Disable Device**. Add a second Interactable `Service` with *Kind* **Repair** at a different place.
6. **Test it.** Place the Actor next to a generator. Take a cable at the outlet and plug it into the pump, as in [tutorial 3](../tutorials/player-wiring.md). Press `E` at the switch. In the console run `Voltweave.Debug.Draw 1`.
7. Hook the visuals: in the Blueprint, select `Motor` and add **On Power State Changed** to start a sound and a spinning Timeline when the state is *Powered*.

!!! tip "One name connects everything"
    The names `Motor`, `PowerInlet` and `Switch` are yours. What matters is that three strings match: the socket's *Node Name* and the interactable's *Target Name* both have to be the component name of the node, and the fault's *Node Name* as well. A wrong name logs a warning and shows up in *Build > Check Map*.

## In C++

```cpp title="MyPumpStation.h"
--8<-- "MyPumpStation.h"
```

```cpp title="MyPumpStation.cpp"
--8<-- "MyPumpStation.cpp"
```

The constructor builds the same components. The module needs `Voltweave` and `VoltweaveGameplay` in its `Build.cs`, see [Installation](../getting-started/installation.md#use-the-c-api).

## Derive from AVWVDevice

If you want the paint, wear, screen and part-posing features of the shipped devices, derive from `AVWVDevice` (or from `AVWVConsumerDevice` for something that only consumes). The base class gives you:

| Feature | Where |
|---|---|
| Customisable look: `bOverridePaint`, `PaintColor`, `WearAmount`, `GrimeAmount`, `PaintSlots` | Details panel, section *Look* |
| `AddSocket(Name, NodeName, Direction, Location, Rotation, Display, MaxWires)` | Helper for your constructor |
| `AddInteractable(Name, Kind, TargetName, Display, Location, ReachCm)` | Helper for your constructor |
| `PosePart(Part, Value)` for spinning, needle and sliding parts | Motion contract, see [Custom meshes](custom-meshes.md#6-moving-parts) |
| `SetScreen(Bar0, Bar1, Bar2, bRun, bFault, bPowered)` | Drive a live instrument screen |
| `bFreezeVisuals` | Keeps a pose for screenshots |

!!! note "Derived classes are for convenience"
    Nothing in the grid, wiring, building or save systems requires `AVWVDevice`. They look for components.

## Checklist before you ship a device

1. **Sockets point out.** Look at the arrow of every socket in the viewport.
2. **Interaction points are visible hardware.** A point inside a closed shell cannot be used through the body of the device: the server checks the line of sight (20 cm tolerance in front of the target).
3. **Component names match** (node, socket, interactable, fault).
4. **Replicates is on.**
5. **Persistent Id** if the device may be placed by players or must survive a load.
6. **Allow it in the builder:** add the class to *Allowed Classes* of the player's [builder](../systems/building.md).
7. Run *Build > Check Map*.
