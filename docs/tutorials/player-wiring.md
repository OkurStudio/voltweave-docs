# 3. Players pull cables

The player takes a cable at a generator, bends it around a corner, plugs it into a lamp, starts the generator and places an extra lamp. Everything is validated by the server.

**You need:** a level with a floor and a few walls, a **Voltweave Diesel Generator** and a **Voltweave Work Lamp** placed in it (*Place Actors > All Classes*, search for "Voltweave"). **Time:** about 20 minutes.

![The finished demo: wires, a generator and a breaker cabinet](../assets/img/brand/03_grid_overview.jpg)

## Step 1: the controller

1. Create a **Player Controller** Blueprint, `BP_WiringController`.
2. Add the components **Voltweave Wiring** and **Voltweave Interactor** and, for step 4, **Voltweave Builder**.
3. In your Game Mode, set **Player Controller Class** to this Blueprint.

All three components belong on the PlayerController: they send server requests, and only an Actor owned by the player's connection may do that.

## Step 2: carry a cable

Build this graph. It gets the camera's view point, finds the socket the player aims at and either picks up a cable there or plugs the carried cable in. The right mouse button drops the cable.

<figure markdown class="vwv-graph">
  ![Blueprint graph of the wiring controller: Left Mouse Button, Find Target Socket, Is Wiring, Branch, Commit Wiring, Begin Wiring; Right Mouse Button into Cancel Wiring](../assets/img/blueprints/wiring-controller.png)
  <figcaption>Get Player Viewpoint gives Location (Origin) and Rotation; Get Forward Vector turns the rotation into the Direction of Find Target Socket.</figcaption>
</figure>

The nodes, in the order of the graph:

1. **Left Mouse Button (Pressed)** starts the chain.
2. **Get Player Viewpoint** (Pawn category) gives `Location` and `Rotation`. **Get Forward Vector** turns the rotation into a direction.
3. **Get Voltweave Wiring** (the component variable) is the target of the three wiring calls.
4. **Find Target Socket** (`Origin` = Location, `Direction` = forward vector, defaults 400 cm and 10 degrees) returns the socket.
5. **Is Wiring** decides a **Branch**. True: **Commit Wiring** with the socket as `Target`. False: **Begin Wiring** with the socket as `Socket` (leave *Style* empty for the default).
6. **Right Mouse Button (Pressed)** calls **Cancel Wiring**.

Play. Look at the generator's outlet, press the left mouse button, walk to the lamp, look at its inlet and press the left mouse button again.

!!! note "Reach"
    The player must be within 350 cm of a plug to take or plug a cable. This is *Reach Distance Cm* of the wiring component. Far plugs report `OutOfReach` through **On Wire Rejected**.

### Bends and the preview

To bend the cable around a corner, add a second action (for example *Middle Mouse Button* or `Q`) that calls **Add Waypoint** with the point the player aims at. The line trace is the usual **Line Trace By Channel** from the view point forward; use the *Impact Point* of the hit, lifted a few centimeters along the *Impact Normal*. **Remove Last Waypoint** takes the last bend back. In **Event Tick**, while **Is Wiring** is true, call **Update Preview** with a point in front of the camera: the carried cable is drawn blue while it is valid and red otherwise.

## Step 3: Use things

The diesel generator starts switched off. A player starts it, refuels it and repairs it with the **Voltweave Interactor**.

<figure markdown class="vwv-graph">
  ![Blueprint graph: E Pressed runs Interact; Find Interactable gets the view point location as Origin and the forward vector of its rotation as Direction, and its Return Value is the Interactable of Interact](../assets/img/blueprints/use-interactable.png)
  <figcaption>The use input, built and compiled in the Unreal Editor 5.8: both functions belong to the Voltweave Interactor component of the PlayerController. Find Interactable also drives your prompt: call Get Prompt Text on its result in Event Tick and show it in your HUD.</figcaption>
</figure>

The nodes, in the order of the graph:

1. **E (Pressed)** starts the chain.
2. **Get Player Viewpoint** gives `Location`; **Get Forward Vector** turns its `Rotation` into a direction.
3. **Find Interactable** (target: the *Voltweave Interactor* component variable) takes them as `Origin` and `Direction` (defaults 300 cm and 8 degrees) and returns the interactable the player aims at.
4. **Interact** (same target) uses it. The server checks reach and line of sight.

Play, aim at the generator's START/STOP panel and press `E`. The generator runs. Aim at the red fuel cap and press `E` to add ten liters.

## Step 4: place a device

With the **Voltweave Builder** on the controller, add `Voltweave Work Lamp` to its **Allowed Classes** (select the component in the controller Blueprint and use the array in **Details**). On a key press:

1. **Get Placement Transform** with the view point as Origin, the forward vector as Direction and 0 as `YawDegrees`. It returns false if there is no floor in reach.
2. When it returns true, call **Place Device** with the class and the transform.

## The same in C++

The whole controller, with wiring, interacting and placing, in one class. Bind the four functions to your input.

```cpp title="MyWiringController.h"
--8<-- "MyWiringController.h"
```

```cpp title="MyWiringController.cpp"
--8<-- "MyWiringController.cpp"
```

For Enhanced Input, create an Input Action per function and call them from the bindings of your player controller or character as usual. The plugin does not depend on Enhanced Input and never changes your input settings.

## If something does not work

| Symptom | Check |
|---|---|
| Nothing is picked up | The Game Mode uses your controller. The socket is within 350 cm and you aim at it (Find Target Socket, 10 degrees). The device Actor replicates. |
| The cable cannot be plugged in | Read the `Reason` of **On Wire Rejected**: `Incompatible` (two outputs?), `OutOfReach`, `Blocked`, `TooLong`. |
| The lamp stays dark | The generator is off: use it first. Check *Voltweave.Debug.Draw 1*. |
| A client cannot wire | The components must be on the PlayerController (or a possessed Pawn), not on a level Actor. |

Next: [A battery and automation](battery-automation.md).
