# Save and load

`UVWVSaveSubsystem` saves and restores the electrical state of a world: device settings, fuel, battery charge, protection states, the wiring (designer connections and player-built wires with their routes) and the devices that players placed while playing.

It runs on the server (or in single player). It saves nothing but Voltweave state: the positions of ordinary Actors, your inventory and your progress stay with your own save game.

## Quick start

Two functions do everything with the engine's save game system:

| Function | What it does |
|---|---|
| `SaveToSlot(SlotName, UserIndex = 0)` | Captures the world and writes it to a save slot. Returns true on success. |
| `LoadFromSlot(SlotName, UserIndex = 0)` | Reads the slot and restores the world. Returns a report. |

### Blueprint

The node is called **Get VWVSave Subsystem** (a world subsystem getter). F5 saves, F9 loads:

<figure markdown class="vwv-graph">
  ![Blueprint graph: F5 calls Save to Slot on the VWVSave Subsystem and prints Saved or Save failed; F9 calls Load from Slot, breaks the VWVRestore Report and prints Loaded or a warning](../assets/img/blueprints/save-load.png)
  <figcaption>Quick save and quick load, built and compiled in the Unreal Editor 5.8. The load node returns a restore report; Success tells you whether the restore worked.</figcaption>
</figure>

Call **Load from Slot** after the level has finished loading.

### C++

```cpp title="MyGridSaveLibrary.h"
--8<-- "MyGridSaveLibrary.h"
```

```cpp title="MyGridSaveLibrary.cpp"
--8<-- "MyGridSaveLibrary.cpp"
```

## Use it with your own save system

`CaptureWorld(OutData)` reads the state into an `FVWVSaveData` that you can store inside your own save game (it is a plain struct with `SaveGame` properties). `RestoreWorld(Data)` applies it and returns the report. The slot functions are the same two calls plus a `UVWVSaveGame` object.

## What is saved

| Saved | Details |
|---|---|
| Node settings | Source running, output scale and maximum; consumer switch and demand; switch position; protection state; battery energy; node enabled |
| Fuel | The level of every fuel tank |
| Sockets and interactables | The enabled flags |
| Designer connections | The connections that exist without players (cable Actors, *Initial Connections*) |
| Player-built wires | With their routes and style |
| Placed devices | Class, transform and settings of devices that players placed |

## What is not saved

| Not saved | What to do |
|---|---|
| Health of Voltweave Fault components | A restored device keeps the health it had in the new session. Store it in your own save game with `GetHealth` and `SetHealth` if repairs must persist. |
| The state of timers, sensors and gates | They evaluate again after the load. |
| The time of day of an environment source | It starts from its own start time again. |
| Everything outside Voltweave | Your save game. |

## The order of a restore

1. Missing placed devices are spawned, and devices that were placed after the save are removed.
2. All current wires are removed.
3. The designer connection set is made equal to the saved one.
4. The component settings are applied.
5. The saved wires are built.
6. The grid is solved.
7. The exact saved values are applied again, so batteries keep the saved charge.

Problems never abort a load. A missing or duplicate device, a missing component or a wire the server refuses is skipped, listed in the report and written to the log.

## The restore report

`FVWVRestoreReport` has these fields: `bSuccess`, `DevicesRestored`, `DevicesSpawned`, `DevicesRemoved`, `DevicesMissing`, `EdgesConnected`, `EdgesDisconnected`, `WiresRestored`, `WiresSkipped` and `Warnings` (a list of text lines). Show the warnings to your players or testers.

## Stable identities

Devices placed in the level are matched by their Actor name. For devices that must survive being renamed, or that are spawned at runtime, add a **Voltweave Persistent Id** component (`UVWVPersistentIdComponent`). It gets a GUID when it is created: in the editor for placed devices, at spawn for devices placed by the builder. Do not copy an id from one device to another; duplicates are skipped with a warning. `GetDeviceKey(Device)` returns the key used in the data.

## Versions

The save data carries a `Version`, currently **1**. Version 1 is the first format, and older data is migrated step by step when a later plugin version changes the layout. Data written by a newer version than the plugin reads is refused with a warning. Keep this in mind when you update the plugin between a playtest and a release.

## Limits

* Server only. A client cannot save or load.
* It restores the world's Voltweave state into the same level. It does not load a level.
* Positions of ordinary Actors are not saved.
