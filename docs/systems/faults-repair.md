# Faults and repair

Devices can be damaged and repaired. A **Voltweave Fault** component (`UVWVFaultComponent`) holds the health; interactables let players repair, refuel and switch.

![A damaged distribution box and its repair task](../assets/img/demo/p09h_fault_box_hud.jpg)

## Health and the fault threshold

Health runs from 0 to *Max Health* (default 100). When it falls to the fault threshold (*Fault Threshold Fraction*, default 0.25) the device **fails**. It works again when it is repaired above *Repaired Fraction* (default 0.6). The two thresholds give hysteresis, so a device does not flicker between states.

| Property | Default | Meaning |
|---|---|---|
| Max Health | 100 | |
| Fault Threshold Fraction | 0.25 | At or below this fraction of the health the device fails. |
| Repaired Fraction | 0.6 | Above this fraction it works again. |
| Effect | Disable Device | What failing does, see below. |
| Reduced Output Scale | 0.3 | Used by the *Reduce Output* effect. |
| Node Name | empty | The node that fails. Empty means the first node. |

| Effect | What failing does |
|---|---|
| Disable Device | The node stops conducting, like a cut wire. |
| Reduce Output | A power source keeps running at *Reduced Output Scale*. |
| Events Only | Nothing electrical. Use the events for your own effects. |

## Damaging and repairing from your game

| Function | Use |
|---|---|
| `ApplyDamage(Amount)` | Explosions, enemies, overload punishment, a script. |
| `Repair(Amount)` | Brings health back. |
| `SetHealth(NewHealth)` | Sets health directly. |
| `GetHealth()`, `GetHealthFraction()`, `IsFaulted()` | Read the state. |

Events: **On Faulted**, **On Repaired**, **On Health Changed**. They fire on the server and on the clients, so a device can show sparks and smoke everywhere. Health replicates in steps of 0.1.

`AVWVWireActor::Sever()` cuts a cable, which is the fault of a wire. See [Runtime cable system](runtime-cables.md).

## Interactables

A **Voltweave Interactable** (`UVWVInteractableComponent`) is a part of a device that a player can use: a lever, a button, a valve, a hatch. It is a scene component, so you place it where the player should aim.

| Property | Default | Meaning |
|---|---|---|
| Kind | Toggle Switch | What it does. See the table below. |
| Target Name | empty | The name of the component it acts on. Empty means the first suitable component of the Actor. |
| Display Name | | Shown in the prompt: "Main breaker: Reset". |
| Reach Cm | 250 | How close the player must be. |
| Repair Per Use | 25 | Health per use of a *Repair* interactable. |
| Fuel Liters Per Use | 10 | Fuel per use of a *Refuel* interactable. |
| Interaction Enabled | on | A disabled point refuses all use. |

| Kind | Acts on | Effect |
|---|---|---|
| Toggle Switch | Voltweave Switch | Opens or closes. |
| Toggle Breaker | Voltweave Breaker / Fuse | Opens a closed breaker, closes an open or tripped one, replaces a blown fuse. |
| Reset Protection | Voltweave Breaker / Fuse | Only brings a tripped breaker or blown fuse back. |
| Toggle Source | Voltweave Power Source | Starts or stops. A fuel tank refuses to start when empty. |
| Toggle Consumer | Voltweave Power Consumer | Switches on or off. |
| Refuel | Voltweave Fuel Tank | Adds fuel. |
| Repair | Voltweave Fault | Adds health. |
| Custom | nothing | Fires **On Interacted** only. You decide what happens. |

**On Interacted** fires on the server and on every client, for the lever animation and sound. **Get Prompt Text** and **Get Action Text** give the text for your HUD.

### Who may use it

The server calls `CanInteract(Instigator)` before it acts. It is a Blueprint native event: make a Blueprint child of the interactable component and override it for keys, items or team rules. Returning false refuses the use, and the player gets **On Interaction Rejected**.

## The interactor

A **Voltweave Interactor** (`UVWVInteractorComponent`) on the PlayerController finds and uses interactables.

* `FindInteractable(Origin, Direction, MaxDistanceCm = 300, MaxAngleDegrees = 8)` finds the one the player aims at. Call it every frame (or on a timer) to show a prompt.
* `Interact(Interactable)` asks the server to use it.
* The server checks reach, the enabled flag, `CanInteract` and a line of sight. A point behind a closed panel cannot be used through the panel; the line of sight check tolerates 20 cm for the surface a point sits on. (The interaction line-of-sight tolerance is listed in [Known limitations](../known-limitations.md).)

### Use things

<figure markdown class="vwv-graph">
  ![Blueprint graph: E Pressed runs Interact; Find Interactable gets the view point location as Origin and the forward vector of its rotation as Direction, and its Return Value is the Interactable of Interact](../assets/img/blueprints/use-interactable.png)
  <figcaption>The use input, built and compiled in the Unreal Editor 5.8: both functions belong to the Voltweave Interactor component of the PlayerController. Find Interactable also drives your prompt: call Get Prompt Text on its result in Event Tick and show it in your HUD.</figcaption>
</figure>

The same kind of chain as the wiring graph in [Runtime cable system](runtime-cables.md#blueprint): the nodes sit on the PlayerController, **Find Interactable** and **Interact** are functions of the *Voltweave Interactor* component. E Pressed, Find Interactable with the view point as origin and direction, then Interact.

A complete C++ version is in `AMyWiringController::UseAimedDevice` on the [Runtime cable system](runtime-cables.md#c) page.

## A device that fails and gets repaired

The custom device example combines a consumer, a socket, a switch, a fault component and a repair interactable in one Actor: see [Custom device creation](../customization/custom-devices.md).
