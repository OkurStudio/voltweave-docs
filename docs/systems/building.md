# Runtime building

Players can place and remove devices while the game runs. The **Voltweave Builder** component (`UVWVBuilderComponent`) sends the request to the server, which checks it.

![Placing a battery rack in build mode](../assets/img/demo/p15_build_mode_hud.jpg)

## Setup

Add **Voltweave Builder** to the PlayerController and fill in *Allowed Classes*: the Actor classes this player may place. Requests for any other class are refused.

| Setting | Meaning | Default |
|---|---|---|
| Allowed Classes | Actor classes this player may place. Anything else is refused (`NotAllowed`). | empty |
| Reach Distance Cm | How far from the player a device may be placed or removed. | 600 |
| Max Placed Devices | Per-player limit. 0 means unlimited (`LimitReached`). | 0 |
| Grid Snap Cm | Snap placement to a grid. 0 turns it off. | 0 |
| Placement Channel | Collision channel used to find the floor under the aim point. | Visibility |

## Functions

| Function | Use |
|---|---|
| `GetPlacementTransform(Origin, Direction, YawDegrees, OutTransform)` | Finds where a device would stand. Returns false if there is no floor. Use it for a ghost preview. |
| `PlaceDevice(DeviceClass, Transform)` | Asks the server to place a device. |
| `RemoveDevice(Device)` | Asks the server to remove a device that a builder placed. |
| `GetPlacedDevices()` | The devices this builder placed. |

The server checks the allow list, reach, the limit, and that the spot is free (the spawn is refused with `Blocked` if it collides). A device that rests on the floor and touches the floor collision is retried 2 cm higher.

Devices that were in the level cannot be removed by players. Placed devices that have Voltweave nodes join the grid by themselves. A removed device takes its cables with it, and its network splits.

Events: **On Placement Rejected** (the requesting player), **On Device Placed** and **On Device Removed** (server).

## Any Actor class can be built

Not only the catalog devices: add a Voltweave node, a socket and a [Persistent Id](save-load.md#stable-identities) to your own Actor and allow its class. The [custom device example](../customization/custom-devices.md) is such an Actor.

## Blueprint

1. On a build key, call **Get Placement Transform** with the view point as origin, the camera forward vector as direction and your rotation as yaw.
2. If it returns true, call **Place Device** with the device class and the transform.
3. On a remove key, call **Remove Device** with the Actor the player looks at.

## C++

`AMyWiringController::PlaceLamp` on the [Runtime cable system](runtime-cables.md#c) page shows the allow list and a placement in C++.

## Multiplayer

Requests are server RPCs and only the server spawns devices. The spawned Actors replicate, so every client sees them. Late joiners receive them with normal replication. A placed device is saved with the [save data](save-load.md) (class, transform, settings).
