# Troubleshooting and debugging

## Tools, from quick to detailed

1. **Setup checks (Build > Check Map).** Voltweave adds its findings to the Map Check of the loaded level, see below. Run it first.
2. **The Details panel while playing.** Select a node component of a running Actor. The category **Voltweave | Runtime State** shows live values: *Power State*, *Granted Watts*, *Output Watts*, *Flow Watts*, *Heat*, *Stored Watt Seconds*, *Network Id*, *Energized*. Editing a normal property (for example *Requested Watts* or *Running*) while playing re-evaluates the grid immediately, so you can tune values live.
3. **Wiring in the editor viewport.** Select an Actor: its nodes draw a wire sphere, a line for each live connection and a dashed white line for each *Initial Connections* entry, with a label that shows the state.
4. **Debug draw while playing.** `Voltweave.Debug.Draw 1` (or *Draw Debug By Default* in the project settings) draws every node, wire and state label. Green is energized, red has no power, orange does not conduct.
5. **The Voltweave Debugger tab.** The editor tab *Voltweave Debugger* lists every network and its nodes while a Play In Editor session runs, with supply, demand, delivered power and battery flow. It is registered in the *Developer Tools* group of the **Window** menu.
6. **Console commands.** `Voltweave.Dump` prints networks and nodes to the log, `Voltweave.Solve` forces an evaluation. See [Console commands](api/console.md).
7. **Log network changes.** Enable *Log Network Events* in the [project settings](components/settings.md) to write every blackout, overload and recovery to the log category `LogVoltweave`.

## Setup checks (Map Check)

**Build > Check Map** (or the Map Check window) includes Voltweave findings for the loaded level:

* nodes that are connected to nothing, and *Initial Connections* entries that point nowhere
* cables with a missing end, an end without a Voltweave node, or both ends on the same node
* State Feedback components without a node, without anything to drive, or with static lights that cannot change
* sources, consumers, batteries and protection devices whose settings make them inert (for example a source with 0 W, a battery with no capacity, a protection device with a rating of 0)
* nodes whose Actor does not replicate (an information message: it is fine for single player)

Click a message to select the component.

## Common problems

| Symptom | Likely cause |
|---|---|
| A consumer never gets power | It is not connected. Check the cable's *Start* and *End* or *Initial Connections*, run Check Map and use the viewport wiring. |
| A consumer is `Unpowered` but the generator runs | A switch or breaker on the path is open or tripped, or a node is disabled. The debugger tab shows which networks exist. |
| Everything is dark on multiplayer clients | The owning Actor does not replicate. |
| Calls do nothing on a client | Changes to the grid are server only; see [Multiplayer](multiplayer.md). The log shows a warning. |
| A breaker never trips | *Rated Watts* is 0, or the flow stays below the rating. Check *Flow Watts* and *Heat* in the runtime state. |
| A breaker trips instantly | The flow reached *Instant Trip Ratio* times the rating, a short circuit by design. |
| A machine flickers on and off | It is all-or-nothing and the supply hovers around its demand. Add capacity or give it a different priority. |
| A lamp stays bright in a brownout | In **Voltweave State Feedback**, *Scale By Satisfaction* is off, or the lights are not *Movable* (static lights cannot change intensity). |
| A battery never charges | There is no surplus (supply equals demand), *Charging Allowed* is off, or the battery is full. |
| Wiring is lost after changing a value in Play In Editor | Some editor edits re-run an Actor's construction script, which recreates its components. Cables and *Initial Connections* re-wire automatically. Wiring made with your own **Connect To** calls is lost with the old component; in C++ [redo it from the native hook](guides/cpp.md#redo-wiring-when-a-node-is-recreated). |
| Invalid numbers (NaN, negative watts) | They are treated as zero instead of breaking the grid. Fix the source of the value. |

## Runtime wiring

| Symptom | Likely cause and fix |
|---|---|
| Nothing happens when I press the wiring input | The Wiring component is not on the PlayerController (or a possessed Pawn), the Game Mode does not use your controller, or the input is not bound. Add a **Print String** after **Begin Wiring** to test the input. |
| **Find Target Socket** returns nothing | Too far (default 400 cm) or not aimed well enough (10 degrees). The Actor has no socket, or the socket is disabled. Draw the origin and direction with **Draw Debug Line**. |
| The cable is picked up but cannot be plugged in | Read the reason of **On Wire Rejected**. `Incompatible`: two outputs or two inputs, or different socket types. `SocketBusy`: no free slot. `SameNode`: both plugs feed the same node. `AlreadyConnected`: these nodes are wired already. |
| `OutOfReach` | The player is more than *Reach Distance Cm* (350) from the plug. |
| `Blocked` | The route hits something on the obstruction channel (*Visibility* by default). Place a bend that goes around it, or change *Obstruction Channel*. |
| `TooLong` or `NotEnoughWire` | The route is longer than the wire style allows, or the player's wire inventory refused it. |
| The cable leaves the plug in the wrong direction | The socket's forward arrow (X) points into the mesh. Rotate the socket component. |
| The carried cable disappears | The player walked farther than the cable is long (plus 120 cm slack), the source device was destroyed or the player left. See **On Wiring Ended** (`Reason`). |
| A client cannot wire, the host can | The component is on an Actor that the client does not own. Move it to the PlayerController. |
| The cable looks right, but the lamp stays dark | The wire exists, but the source is off. A diesel generator **starts switched off**: use its start panel. Check `Voltweave.Debug.Draw 1`. |
| A late joiner does not see cables | The Actors that own the sockets do not replicate. |

## Interaction

| Symptom | Likely cause and fix |
|---|---|
| **Find Interactable** returns nothing | Too far (300 cm) or too far off the aim (8 degrees), or *Interaction Enabled* is off on the point. |
| The use does nothing | Read **On Interaction Rejected**. Your **Can Interact** returned false, or the line of sight is blocked by the device's body. Point at visible hardware. |
| The prompt text is empty | Set *Display Name* on the interactable. |
| Refuel and repair do nothing | The interactable's *Target Name* does not match a component name, or the device has no fuel tank or fault component. Check *Build > Check Map*. |

## Devices, fuel and faults

| Symptom | Likely cause and fix |
|---|---|
| The generator does not run | Empty tank (a fuel tank refuses to start when empty), a fault, or it was never started. Use **Try Start Source** or the start panel. |
| A source stops by itself | The fuel is empty, or a threshold sensor or timer that targets it turned it off. A signal owns its targets. |
| The sensor and my own start fight | Both change the same source. Use one owner, or combine through a logic gate. |
| A device stays dead after one repair | A device works again once its health is above *Repaired Fraction* (0.6 of the maximum). One use adds *Repair Per Use* (25), so use the *Service* point several times or call **Repair** with a larger amount. |
| A solar panel produces nothing | It is night in the built-in day, or your environment provider returns 0. A negative return value means "use the built-in model". |
| The battery is empty after loading | A save restores the saved charge exactly. Check that the data was saved after the battery drained. |

## Building

| Symptom | Likely cause and fix |
|---|---|
| **Place Device** is rejected with `NotAllowed` | The class is not in *Allowed Classes* of the builder. |
| `LimitReached` | The player has *Max Placed Devices* devices. |
| `Blocked`, or **Get Placement Transform** returns false | No floor in reach, or the spot collides. Move the aim point. |
| A placed device is not wired | Placing does not wire. Connect it with a cable or by the player. |

## Save and load

| Symptom | Likely cause and fix |
|---|---|
| **Get VWVSave Subsystem** cannot be found | The node is named after the C++ class. Type "VWVSave" in the context menu of a graph that belongs to an Actor, a controller or another object that has a world. |
| **Load from Slot** reports failure | The slot does not exist, or its data is of a newer version. Look at the report's warnings and at the log category `LogVoltweave`. |
| Wires are missing after a load | Check the report: wires whose sockets or devices do not exist are skipped and listed. Devices that were in the level need a stable name; devices spawned at runtime need a **Voltweave Persistent Id**. |
| Health or signals are not restored | They are not part of the save data, see [what is not saved](systems/save-load.md#what-is-not-saved). |

## Build and install

| Symptom | Likely cause and fix |
|---|---|
| The editor asks to rebuild the plugin | The plugin is distributed as source. Accept, and install the *Game development with C++* workload of Visual Studio 2022 once. |
| "Plugin 'Voltweave' failed to load because module 'Voltweave' could not be found" in a packaged game | The plugin is not enabled in the project (Edit > Plugins, or a `Voltweave` entry in the `.uproject`), so Unreal did not compile it into the game, or the copy is an older build whose descriptor lacks `"EnabledByDefault": false`. Enable the plugin, close the editor and package again. See [Blueprint-only projects](known-limitations.md#blueprint-only-projects). |
| Unresolved externals in your C++ | Your `Build.cs` is missing `Voltweave` or `VoltweaveGameplay`. See [Installation](getting-started/installation.md). |
| The plugin is missing in the Plugins window | The folder must be `Plugins/Voltweave` with the `.uplugin` inside. Engine version must be 5.8. |

## Still stuck?

See [Support](support.md) for what to include in a report.
