# Custom meshes, anchors and orientation

How to put your own art on a Voltweave device, or build a new device that looks and behaves like the shipped ones. The quick answer: pivots at the bottom, the front towards +Y, sockets pointing out of the mesh.

## 1. Coordinate system

Every shipped device faces **+Y** at yaw 0: a viewer standing at +Y looks at the front and sees +X on the right. +Z is up, units are centimetres.

| Where | Front | Right | Up | Units |
|---|---|---|---|---|
| Unreal | +Y | +X | +Z | cm |
| Blender (the source files of the plugin art) | -Y | +X | +Z | m |

When you export from Blender use `axis_forward = -Y`, `axis_up = Z` and scale 100. Unreal is left handed, so a rotation changes sign when you go between the two programs.

`FRotator` takes `(Pitch, Yaw, Roll)`. Pitch is about Y, yaw about Z, roll about X. Turning a device in the level is a yaw only; a rotator written as `(0, 0, 90)` rolls it onto its side.

## 2. Pivots

| Kind of mesh | Pivot |
|---|---|
| Stands on the floor or a shelf | **Bottom centre.** z = 0 is the lowest point. |
| Wall devices (breaker cabinet, box, wall lamp, fan) | Bottom centre. Their back face is the lowest-Y face. Put it against the wall and give the actor the wall's yaw. |
| Hangs from the roof (high bay lamp) | Top centre: the mount of the suspension rod. |
| Moving parts (fan blades, rotor, needle, lever) | On the axis of rotation. |

## 3. Anchors

The sockets, interaction points, lights and moving parts of every shipped mesh are described next to the geometry in a JSON file under `Resources/Anchors/<mesh>.json` of the plugin. For each mesh it lists the bounds and, in Unreal coordinates relative to the pivot, every anchor:

| Anchor kind | Fields | Used for |
|---|---|---|
| `socket` | `location`, `direction` | Where the plug goes and which way the cable leaves |
| `interactable` | `location` | Where the player aims to use |
| `part` | `location`, `normal`, `up` | A moving part and its axis |
| `light` | `location`, `direction` | A lens |

Open a file to copy the numbers of a mesh into your own device. Example from `SM_VWV_Generator_Diesel`:

```json
"OutletA": { "kind": "socket", "location": [135.25, -13.43, 87.75], "direction": [1.0, 0.0, 0.0] },
"StartStop": { "kind": "interactable", "location": [76.75, 48.57, 76.25] }
```

The numbers are the relative locations used by the generator's sockets and interaction points. The sizes of all included meshes are listed on [Included meshes and materials](../content/meshes-materials.md).

## 4. Sockets and cables

The **forward vector (X) of a socket component** is the direction a plug sticks out, and the cable leaves along it. A socket on a wall device points away from the wall, a socket on a top face points up. If a cable leaves into the mesh, rotate the socket, not the mesh. A short straight piece of cable (*Plug Lead Cm*, 10 cm by default) always leaves the plug straight before it bends.

## 5. Interaction points

Put a point on a part the player can see and reach: a receptacle for a socket, a switch, a handle, a cap, a service plate. Not inside a closed housing and not behind a window plate. The server refuses a use whose line of sight is blocked by the device's own body, with 20 cm of tolerance in front of the target because the collision of a device is simple boxes, not its exact surface.

**Collision.** The shipped devices use one bounding box. If your mesh has a recess the player must reach into (a tilted panel, a sloped deck), add a few boxes in the static mesh editor instead of a single large box, so the point is not covered by the collision.

## 6. Moving parts

A moving part is a static mesh component of the device. It moves through one function, `AVWVDevice::PosePart(Part, Value)`.

| Motion | Value | Meaning |
|---|---|---|
| Spin | degrees | Rotation about the part's own local Y from the rest orientation. |
| Needle | 0 to 1 | Swing about the needle's local Y between a minimum and a maximum angle. |
| Slide | 0 to 1 | Translation from the rest location along a direction, up to a travel in centimetres. |

The rest orientation is defined by a **normal** (the way the part faces, also the spin axis) and an **up** vector (the way its length points). A fan and a tilted gauge needle differ only in these two vectors.

## 7. Materials

The art kit uses one master material, `M_VWV_Surface`, with edge wear and cavity dirt computed from the mesh (no baked maps) and world-aligned detail textures. The look of every part is a material instance of this master.

* To recolour: create a material instance of `M_VWV_Surface` (or duplicate one of the `MI_VWV_Paint_*` instances) and assign it to a slot.
* To use your own materials on a Voltweave device, assign them to the mesh slots in a Blueprint child; the device logic does not depend on materials. Only the instrument screen (`MI_VWV_ScreenLive`) and the LED (`M_VWV_LED`) slots are driven by the device.

## 8. Checking your own meshes

1. Model the front towards -Y in Blender (towards +Y in Unreal), up on +Z, the pivot as in section 2.
2. Import, then place the mesh at yaw 0, 90, 180 and 270. Every part and plug must stay where you expect.
3. Add a socket to every plug and check its arrow.
4. Press **Play** and use every interaction point from three sides.
5. Run *Build > Check Map*.

!!! info "The plugin's own checks"
    The plugin's automation tests turn every shipped device to six different yaws and check that the imported mesh has the exported bounds, every socket sits at its anchor and points the modelled way, every interaction point is selectable from outside and not through the body, and every moving part keeps its axis.
