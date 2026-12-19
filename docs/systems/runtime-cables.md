# Runtime cable system

Players can pull cables between sockets while the game runs, bend them around obstacles, plug and unplug them, and watch power follow. Every request is validated by the server, and it works in single player, listen server and dedicated server games.

![Carry a cable, plug it in](../assets/img/demo/p03_carry_first_person.jpg)

## The pieces

| Piece | What it is | You add it to |
|---|---|---|
| Voltweave Socket (`UVWVSocketComponent`) | A plug-in place on a device. A wire plugged into it connects the device's node. | Every device a player may wire |
| Voltweave Wire (`AVWVWireActor`) | The finished cable: a replicated Actor with up to 16 bends. Creating it connects the two nodes, destroying it disconnects them. | Created by the wiring component or by `BuildWire` |
| Voltweave Wiring (`UVWVWiringComponent`) | The player's side: carry, bend, plug in, cancel, rewire. | The PlayerController (recommended) or the Pawn |
| Wire style (`UVWVWireStyle`) | Optional data asset: thickness, longest cable, colours, mesh, material. | The wiring component's *Default Style* |

!!! important "Put the wiring component on the PlayerController"
    The component sends server RPCs. Those only reach the server from an Actor that the player's connection owns. The PlayerController always is; a Pawn is while it is possessed.

The wiring component has **no input of its own**. You call its functions from Enhanced Input, legacy input or UI buttons.

## Sockets

Add a *Voltweave Socket* component where the plug should be. Its forward axis (X) is the direction the cable leaves the plug.

| Property | Meaning |
|---|---|
| Node Name | The name of the node component this socket feeds. Empty means the first node of the Actor. |
| Socket Type | Only sockets with the same type connect. The default is `Power`. |
| Direction | `Output` joins only `Input` or `Bidirectional`. Two outputs or two inputs are refused. |
| Max Wires | How many cables may be plugged in at once, 1 to 8. |
| Socket Enabled | A disabled socket refuses new cables. Existing cables stay. |
| Display Name, Plug Color | For prompts and highlighting. |

The owning Actor must replicate for multiplayer. A socket on an Actor without a node logs a warning.

## Carry mode: pull a cable across the room

1. **Begin Wiring** (`BeginWiring(Socket)`): the player takes a cable at a socket. The server checks reach (350 cm), enabled state and free capacity, and **reserves** a slot, so nobody else can take it meanwhile.
2. **Add Waypoint** (`AddWaypoint(Location)`): bends the cable at a point, usually the aim point on a wall or the floor. The server checks that the point is near the player (700 cm), that the cable is long enough and that the segment is not blocked (a sweep on the obstruction channel, *Visibility* by default). At most 16 waypoints.
3. **Remove Last Waypoint** takes the last bend back. **Cancel Wiring** drops the cable and frees the reserved slot.
4. **Commit Wiring** (`CommitWiring(TargetSocket)`): plugs in. The server checks everything again (compatibility, free slot, route, length, inventory) and builds the wire as one step. The two nodes are connected and the grid solves.

While the player carries a cable, you can read `GetSession()` (source, waypoints, used and maximum length), `GetRemainingLengthCm(HandLocation)` and `GetTipLocation()`, and bind **On Wiring Started**, **On Wiring Changed** and **On Wiring Ended** to build a HUD.

Helpers for input and feedback:

| Function | Use |
|---|---|
| `FindTargetSocket(Origin, Direction, MaxDistanceCm = 400, MaxAngleDegrees = 10)` | The socket the player aims at. While carrying, only compatible sockets count. |
| `EvaluateCommit(Socket)` | The result a commit would have, with the same rules as the server. Colour your crosshair with it. |
| `UpdatePreview(HandLocation, HoverSocket)` | Draws the carried cable as a local, unreplicated preview, blue while valid and red otherwise. Call it every frame while carrying. |
| `ClearPreview()` | Removes the preview. |

The carried cable breaks off when the player walks farther away than it is long (plus 120 cm of slack). It is also dropped, and the reserved slot freed, when the player leaves the game, the pawn is destroyed or the device it came from is destroyed.

### Blueprint

The graph below is the whole input side for carry mode. Left mouse button: if a cable is carried, plug it into the aimed socket, otherwise take a cable from it. Right mouse button: drop it.

<figure markdown class="vwv-graph">
  ![Blueprint graph: left mouse button branches on Is Wiring to Commit Wiring or Begin Wiring, right mouse button calls Cancel Wiring](../assets/img/blueprints/wiring-controller.png)
  <figcaption>A PlayerController Blueprint with a Voltweave Wiring component, built and compiled in the Unreal Editor 5.8.</figcaption>
</figure>

Call **Update Preview** from **Event Tick** while *Is Wiring* is true to draw the preview.

### C++

A complete controller with wiring, interacting and building, compiled against the plugin:

```cpp title="MyWiringController.h"
--8<-- "MyWiringController.h"
```

```cpp title="MyWiringController.cpp"
--8<-- "MyWiringController.cpp"
```

## Two-point mode: connect two sockets at once

`PlaceWire(SocketA, SocketB, Waypoints, Style)` connects two sockets in one request, for building games where the player picks both ends in a menu. The player must be within 2500 cm (*Placement Reach Cm*) of one of the plugs. Without waypoints the cable hangs between the plugs with a small sag.

## Rewiring and removing

* `PickUpWireEnd(Wire, EndSocket)` unplugs one end and carries it on, keeping the route laid so far. Commit it elsewhere to rewire.
* `RemoveWire(Wire)` deletes a wire. The player must be near it.
* `AVWVWireActor::Sever()` cuts a wire from your own server code: sabotage, damage, scripted events.

## Rejections

A refused request changes nothing and reports a reason to the requesting player only. Bind **On Wire Rejected** (`Reason`, `Operation`) to show a message.

| Reason | Meaning |
|---|---|
| `NoAuthority` | The request did not come from an owning player. |
| `InvalidSocket`, `SocketDisabled` | The socket does not exist or is switched off. |
| `SocketBusy` | No free slot, or another player reserved it first. |
| `Incompatible` | Different socket type, or two outputs, or two inputs. |
| `SameNode`, `AlreadyConnected` | Both plugs feed the same node, or the nodes are wired already. |
| `OutOfReach` | The player is too far from the plug. |
| `SessionActive`, `NoSession` | A cable is carried already, or none is. |
| `TooManyWaypoints`, `InvalidWaypoint` | More than 16 bends, or a bend too far away. |
| `TooLong` | The route is longer than the style's maximum or the cable left. |
| `Blocked` | The sweep hit something on the obstruction channel. |
| `NoWire`, `Destroyed` | The wire to pick up or remove does not exist. |
| `NotEnoughWire` | The wire inventory refused. |
| `NotAllowed`, `LimitReached` | Used by the builder and the interactor. |

## Limiting cable with an inventory

Implement the **Wire Inventory** interface (`IVWVWireInventory`) on the Pawn, PlayerController or PlayerState. The wiring component then asks how much cable the player owns, charges the finished length and refunds it when a cable is removed. Return a negative available length for "unlimited". Without the interface, cable is limited only by the wire style.

```cpp title="MyWirePlayerState.h"
--8<-- "MyWirePlayerState.h"
```

```cpp title="MyWirePlayerState.cpp"
--8<-- "MyWirePlayerState.cpp"
```

Set the class as your Game Mode's *Player State Class*. All three functions run on the server only.

## Wire styles

Create a **Voltweave Wire Style** data asset (right click, *Miscellaneous > Data Asset*, class `UVWVWireStyle`) and assign it to the wiring component's *Default Style*, or pass it to **Begin Wiring**.

| Property | Default | Meaning |
|---|---|---|
| Thickness Cm | 2.2 | Diameter of the cable. |
| Max Length Cm | 2500 | Longest cable a player can build with this style. |
| Live colour, dead colour | | Colour while power flows and while the wire is dead. |
| Material | engine material | Should expose the vector parameters `Color` and `Emissive`. |
| Segment Mesh, axis, diameter | engine cylinder | The mesh that is bent along the route. |
| Hanging Sag | 0.04 | How far a cable without waypoints sags, as a fraction of its length. |
| Plug Lead Cm | 10 | How far the cable leaves a plug straight before it bends. |

## Building wires from server code

`AVWVWireActor::BuildWire` connects two sockets without a player. It checks compatibility and capacity, not reach or obstruction. In Blueprints the node is called **Build Wire**.

```cpp title="MyWireTools.cpp"
--8<-- "MyWireTools.cpp"
```

```cpp title="MyWireTools.h"
--8<-- "MyWireTools.h"
```

## Tuning

| Setting | Where | Default |
|---|---|---|
| Reach to a plug | Wiring, *Reach Distance Cm* | 350 cm |
| Distance of a bend from the player | Wiring, *Waypoint Distance Cm* | 700 cm |
| Two-point reach | Wiring, *Placement Reach Cm* | 2500 cm |
| Tether slack | Wiring, *Tether Slack Cm* | 120 cm |
| Obstruction channel | Wiring, *Obstruction Channel* | Visibility |
| Longest cable, thickness, colours | Wire style | 2500 cm, 2.2 cm |

## Multiplayer behaviour

* Requests are server RPCs. The client never changes the grid by itself, and a rejected request changes nothing.
* Two players who ask for the same single-slot socket at the same moment: the first request wins, the second gets `SocketBusy`.
* A player who leaves while carrying a cable releases the reserved socket. A partly built cable never exists: the wire appears completely or not at all.
* Wires are replicated Actors with bounded data (16 quantized points). A client that joins late receives all existing wires through normal replication.
* The cable that is being carried is replicated to the owning player only.

## Known limits

* Cables are visual routes, not rope physics. They do not swing or collide with moving objects after they are built.
* The sweeps test the route when it is laid. A device placed on a cable later does not move it.
* Cable capacity (amperage) is not simulated.
* A socket can end up accepting more than one plug in some cases, because a socket stands for a node and has no occupied state of its own. Use *Max Wires* to bound it. See [Known limitations](../known-limitations.md).
