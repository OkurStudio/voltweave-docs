# Quick start

This page gets a generator lighting a lamp in about five minutes, and then lets a player pull the cable. It needs the plugin [installed and enabled](installation.md) with *Show Plugin Content* on.

## Part 1: a generator and a lamp

The fastest way is the nine ready-made Blueprint Actors.

1. In the Content Browser open `Voltweave Content/Blueprints` and drag **BP_VWV_Generator** and **BP_VWV_Lamp** into a level, a few meters apart.
2. Drag **BP_VWV_Cable** into the level. In its Details panel set **Start > Actor** to the generator and **End > Actor** to the lamp.
3. Press **Play**. The lamp is lit.
4. While playing, select the generator's *PowerSource* component and untick **Running**. The lamp goes dark.

The full walk-through with screenshots of the Details panel is [Your first power network](first-network.md).

## Part 2: let the player pull the cable

Designer-placed cables are fixed. For games where the player builds the grid you use **sockets** and the **wiring component**.

1. Place two of the 13 devices in the level: search the Place Actors panel for *Voltweave Diesel Generator* and *Voltweave Work Lamp*. Both have sockets (the generator has two outlets, the lamp one inlet) and both replicate.
2. Create a **Player Controller** Blueprint, for example `BP_WiringController`, and add two components to it: **Voltweave Wiring** and **Voltweave Interactor**.
3. In its Event Graph build the graph below. Left mouse button takes a cable at the socket you aim at, or plugs the cable into the socket you aim at. Right mouse button drops the cable.

    <figure markdown class="vwv-graph">
      ![Blueprint graph of a player controller that wires with the left mouse button and cancels with the right mouse button](../assets/img/blueprints/wiring-controller.png)
      <figcaption>The graph as built in the Unreal Editor 5.8. Find Target Socket gets the controller's view point as Origin and the forward vector of its rotation as Direction.</figcaption>
    </figure>

4. In your Game Mode set **Player Controller Class** to `BP_WiringController`, and press **Play**.
5. A device keeps its own state, and the diesel generator starts switched off. To start it, add the *use* input from the [third tutorial](../tutorials/player-wiring.md#step-3-use-things): the **E** key finds the interactable you aim at and uses it. Aim at the generator's control panel and press `E`.
6. Look at an outlet of the generator and press the left mouse button: a cable is in your hand. Walk to the lamp, look at its inlet and press the left mouse button again. The lamp lights up.

!!! tip "Nothing happens when I press the mouse button"
    Check that the Game Mode uses your controller, that the aimed socket is within 350 cm (the wiring component's reach), and read [Troubleshooting](../troubleshooting.md#runtime-wiring).

## Where to go from here

| You want to | Read |
|---|---|
| Follow a complete build with a switch, a breaker, a battery and automation | [Tutorials](../tutorials/index.md) |
| Understand nodes, networks, sockets and signals | [Core concepts](../concepts/core-concepts.md) |
| Write the controller in C++ | [C++ integration](../guides/cpp.md) |
| Play the finished example | [Playable demo guide](../demo.md) |
