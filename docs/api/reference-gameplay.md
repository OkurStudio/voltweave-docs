# Gameplay reference

Generated from the public headers of Voltweave 2.0.0. Every name on this page exists in that version. The `VoltweaveGameplay` module (new in 2.0): sockets and wires, interaction, building, devices, fuel, faults, automation, environment sources, panels, snapshots and save and load.

Blueprint names are the display names Unreal shows in the editor. *Server only* means the call has an effect only where the grid is simulated (the server or a standalone game); on a client it logs a warning and does nothing.

## Enumerations

### `EVWVEnvironmentKind`

What drives an environment powered source.

| Value | Meaning |
|---|---|
| `Solar` | Sunlight: follows a day and night cycle, reduced by clouds. |
| `Wind` | Wind: a slowly changing breeze with gusts. |
| `Custom` | Only the environment provider decides. |

### `EVWVFaultEffect`

What a damaged device does while it is faulted.

| Value | Meaning |
|---|---|
| `DisableDevice` | The device stops conducting, like a cut wire. |
| `ReduceOutput` | A power source keeps running at a reduced output (see ReducedOutputScale). |
| `EventsOnly` | Nothing happens electrically: use the events for your own effects. |

### `EVWVGateType`

How a logic gate combines its inputs.

| Value | Meaning |
|---|---|
| `And` | On while every input is on. With no inputs the output is off. |
| `Or` | On while at least one input is on. |
| `Not` | The opposite of the first input. |
| `Xor` | On while an odd number of inputs are on. |

### `EVWVInteractionKind`

What an interactable does to the device it belongs to.

| Value | Meaning |
|---|---|
| `ToggleSwitch` | Opens or closes a Voltweave switch. |
| `ToggleBreaker` | Opens a closed breaker, closes an open or tripped one, replaces a blown fuse. |
| `ResetProtection` | Only brings a tripped breaker or blown fuse back (never switches it off). |
| `ToggleSource` | Starts or stops a power source (a generator with a fuel tank refuses to start while it is empty). |
| `ToggleConsumer` | Switches a consumer on or off. |
| `Refuel` | Pours fuel into the device's fuel tank. |
| `Repair` | Adds health to the device's fault component; a faulted device works again once repaired far enough. |
| `Custom` | Does nothing by itself: use the events for your own gameplay. |

### `EVWVMeasure`

What a sensor measures.

| Value | Meaning |
|---|---|
| `NetworkLoad` | Delivered watts relative to the supply of the node's network (0..1). |
| `NetworkSurplusWatts` | Supply minus demand of the network in watts (negative: shortage). |
| `BatteryCharge` | Charge of the first battery on the sensor's Actor (0..1). |
| `FuelLevel` | Fill level of the first fuel tank on the sensor's Actor (0..1). |
| `Energized` | 1 while the node is energized, otherwise 0. |

### `EVWVPartMotion`

How a moving part of a device moves (see AVWVDevice::PosePart).

| Value | Meaning |
|---|---|
| `Spin` | Turns around an axis without limit (fan blades, rotors). Value = angle in degrees. |
| `Needle` | Swings between two angles around an axis (gauge needles). Value = 0..1. |
| `Slide` | Slides along a direction (door leaves). Value = 0..1 of the travel. |

### `EVWVSocketDirection`

Which way power is meant to flow through a socket. A wire needs two compatible ends.

| Value | Meaning |
|---|---|
| `Bidirectional` | Accepts a wire to any other socket (default). |
| `Output` | Feeds power out, e.g. a generator outlet. Connects to an Input or Bidirectional socket. |
| `Input` | Takes power in, e.g. a machine's inlet. Connects to an Output or Bidirectional socket. |

### `EVWVTimerMode`

What a timer does when it is triggered.

| Value | Meaning |
|---|---|
| `OnDelay` | The output turns on after Delay seconds and stays on until the timer is reset. |
| `Pulse` | The output is on for Duration seconds after the trigger, then off. |
| `Interval` | The output toggles every Period seconds while the timer runs. |

### `EVWVWireResult`

Outcome of a wiring request. Everything except Ok is a rejection, reported to the requesting player.

| Value | Meaning |
|---|---|
| `Ok` | The request was accepted. |
| `NoAuthority` | Called on a machine that is not allowed to change the grid. |
| `InvalidSocket` | The socket is missing, destroyed or not linked to a Voltweave node. |
| `SocketDisabled` | The socket is switched off. |
| `SocketBusy` | The socket has no free slot (a wire is attached or another player is carrying one to it). |
| `Incompatible` | The two sockets have a different type or two outputs/inputs would be joined. |
| `SameNode` | Both ends belong to the same node. |
| `AlreadyConnected` | The two nodes are already wired together. |
| `OutOfReach` | The player is too far away from the socket or the point. |
| `SessionActive` | The player already carries a wire. |
| `NoSession` | The player does not carry a wire. |
| `TooManyWaypoints` | The route has too many waypoints. |
| `TooLong` | The route is longer than the wire the player has. |
| `Blocked` | Something solid is in the way of the wire. |
| `InvalidWaypoint` | The point is not a valid location. |
| `NoWire` | The wire does not exist any more. |
| `NotEnoughWire` | The wire inventory cannot provide that much wire. |
| `Destroyed` | The request referenced something that was destroyed in the meantime. |
| `NotAllowed` | The device class is not on the builder's allow list. |
| `LimitReached` | The player reached the placement limit. |

### `EVWVWiringEndReason`

Why a wiring session (a wire carried by a player) ended.

| Value | Meaning |
|---|---|
| `Committed` | The wire was connected to its target. |
| `Cancelled` | The player cancelled. |
| `PlayerLeft` | The player or pawn left the game or was destroyed while carrying the wire. |
| `SourceDestroyed` | The socket the wire came from was destroyed. |
| `TetherBroken` | The player moved further away than the wire is long. |
| `Replaced` | A new request replaced the session. |

## Voltweave Battery Rack (`AVWVBatteryRack`)

Derives from `AVWVDevice`. Header: `VWVDevices.h`.

A battery rack with a status screen.

## Voltweave Breaker Cabinet (`AVWVBreakerCabinet`)

Derives from `AVWVDevice`. Header: `VWVDevices.h`.

A breaker cabinet with a line input, a load output and a lever. A breaker trips on overload and is reset with an interaction.

## AVWVConsumerDevice (`AVWVConsumerDevice`)

Derives from `AVWVDevice`. Header: `VWVDevices.h`.

Base of consumers with a single consumer node, a power inlet and a state dependent look.

## Voltweave Control Console (`AVWVControlConsole`)

Derives from `AVWVDevice`. Header: `VWVDevices.h`.

A control console with a status screen, three gauges and a main feeder switch.

## AVWVDevice (`AVWVDevice`)

Derives from `AActor`. Header: `VWVDevices.h`.

Base of the ready-made devices of the Voltweave device catalog: generators, batteries, lamps, panels, doors, fans and more. Every device is a normal replicated Actor with the Voltweave components already wired up: place it in a level (or let players build it with the builder component), plug wires into its sockets and it works. Instrument screens, gauge needles, lamps and moving parts follow the real state of the device on the server and on all clients. Colour and wear are customisable per instance without touching a material: set PaintColor (and optionally WearAmount and GrimeAmount). Devices are the functional part of a scene; decorative props are plain static meshes and never take part in the grid.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Body (`Body`) | `TObjectPtr<UStaticMeshComponent>` |  | The device's visible body. *(runtime state)* |
| Override Paint (`bOverridePaint`) | `bool` | `false` | Replace the main paint colour of the device (the slot named in PaintSlots). *(editable)* |
| Paint Color (`PaintColor`) | `FLinearColor` | `FLinearColor(0.7f, 0.42f, 0.01f)` | The paint colour used when bOverridePaint is on. *(editable)* |
| Wear Amount (`WearAmount`) | `float` | `-1.f` | How worn the paint is on edges and scratches, 0..1. Negative keeps the material default. *(editable)* |
| Grime Amount (`GrimeAmount`) | `float` | `-1.f` | How dirty the device is in crevices and low areas, 0..1. Negative keeps the material default. *(editable)* |
| Paint Slots (`PaintSlots`) | `TArray<FName>` |  | Material slots that receive the paint settings. *(editable)* |
| Body Mesh Asset (`BodyMeshAsset`) | `TSoftObjectPtr<UStaticMesh>` |  | Mesh of the device body, loaded when the device is created. *(editable)* |
| Freeze Visuals (`bFreezeVisuals`) | `bool` | `false` | While true the device does not animate its screens and parts by itself (they stay in the pose you gave them). *(editable)* |
| Part Meshes (`PartMeshes`) | `TMap<FName, TSoftObjectPtr<UStaticMesh>>` |  | Meshes of the moving parts, loaded with the body. *(editable)* |
| Loop Sound (`LoopSound`) | `TObjectPtr<USoundBase>` |  | Sound played while the device is "active" (a running generator, a spinning fan). *(editable)* |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Refresh Look | `void RefreshLook()` | Applies the paint settings again (after changing them at runtime). |
| Pose Part | `void PosePart(FName Part, float Value)` | Puts a moving part into a pose: Spin takes an angle in degrees, Needle and Slide take 0..1 (see EVWVPartMotion). The device uses exactly this function to animate itself, so posing a part shows what the running device does. Combine it with Freeze Visuals to pose parts by hand (screenshots, tests, cut scenes). |
| Get Motion Parts *(pure)* | `TArray<FName> GetMotionParts() const` | Names of all moving parts of this device. |
| Get Part Component *(pure)* | `UStaticMeshComponent* GetPartComponent(FName Part) const` | The component of a moving part (null if the device has no such part). |

## Voltweave Diesel Generator (`AVWVDieselGenerator`)

Derives from `AVWVDevice`. Header: `VWVDevices.h`.

A diesel generator with a fuel tank, control cabinet and two outlets. Start it, refuel it, repair it: all by interaction.

## Voltweave Distribution Box (`AVWVDistributionBox`)

Derives from `AVWVDevice`. Header: `VWVDevices.h`.

A distribution box: four outlets on one junction.

## AVWVGridSnapshotActor (`AVWVGridSnapshotActor`)

Derives from `AActor`. Header: `VWVSnapshot.h`.

One replicated Actor per world that carries the network summaries to the clients. It checks the grid four times per second and only sends something when a network changed noticeably, so a steady grid costs no bandwidth. Spawned by the snapshot subsystem.

## Voltweave High Bay Lamp (`AVWVHighbayLamp`)

Derives from `AVWVConsumerDevice`. Header: `VWVDevices.h`.

A hanging high bay lamp for halls.

## Voltweave Portable Power Station (`AVWVPowerStation`)

Derives from `AVWVBatteryRack`. Header: `VWVDevices.h`.

A portable power station: a small battery with two plug-in terminals.

## Voltweave Sliding Door (`AVWVSlidingDoor`)

Derives from `AVWVConsumerDevice`. Header: `VWVDevices.h`.

An electric sliding door: open while it has power, closed without.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Open Distance Cm (`OpenDistanceCm`) | `float` | `120.f` | Opening width gained when fully open, in centimeters: the two leaves each slide half of it apart. *(editable)* |
| Open When Powered (`bOpenWhenPowered`) | `bool` | `true` | True while the door should be open. By default it opens when powered; override to build locked doors. *(editable)* |

## Voltweave Solar Panel (`AVWVSolarPanel`)

Derives from `AVWVDevice`. Header: `VWVDevices.h`.

A solar panel that produces power by day.

## Voltweave Ventilation Fan (`AVWVVentFan`)

Derives from `AVWVConsumerDevice`. Header: `VWVDevices.h`.

A ventilation fan: it spins up while it is powered.

## Voltweave Wall Lamp (`AVWVWallLamp`)

Derives from `AVWVConsumerDevice`. Header: `VWVDevices.h`.

A caged wall lamp.

## Voltweave Wind Turbine (`AVWVWindTurbine`)

Derives from `AVWVDevice`. Header: `VWVDevices.h`.

A small wind turbine; the rotor turns with the wind.

## Voltweave Wire (`AVWVWireActor`)

Derives from `AActor`. Header: `VWVWireActor.h`.

A wire a player built between two sockets. It is replicated, has at most 16 waypoints between its plugs and is drawn as a bent tube that lights up while power flows. Creating it connects the two nodes electrically, destroying it disconnects them. Spawn wires with the wiring component (players) or UVWVWireActor::BuildWire (server code). The same class is used locally as an unreplicated preview while a player carries a wire.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Root (`Root`) | `TObjectPtr<USceneComponent>` |  |  *(runtime state)* |
| Default Material Asset (`DefaultMaterialAsset`) | `TSoftObjectPtr<UMaterialInterface>` |  |  *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Wire Rebuilt (`OnWireRebuilt`) | `AVWVWireActor* Wire` | Fires on server and clients after the wire was drawn or redrawn. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Build Wire | `static AVWVWireActor* BuildWire(const UObject* WorldContextObject, UVWVSocketComponent* SocketA, UVWVSocketComponent* SocketB, const TArray<FVector>& Waypoints, UVWVWireStyle* Style, EVWVWireResult& OutResult)` | Creates a wire between two sockets and connects their nodes. Server only. Checks compatibility and capacity but not reach or obstruction (see the wiring component for player requests). Returns null and the reason if the wire is refused. |
| Sever | `void Sever()` | Cuts the wire: it disappears and its two nodes are disconnected. Use it for sabotage, damage or scripted events. Server only. |
| Get Socket A *(pure)* | `UVWVSocketComponent* GetSocketA() const` | First plug of the wire. |
| Get Socket B *(pure)* | `UVWVSocketComponent* GetSocketB() const` | Second plug of the wire. |
| Get Other Socket *(pure)* | `UVWVSocketComponent* GetOtherSocket(const UVWVSocketComponent* Socket) const` | The plug at the other end, or null if Socket does not belong to this wire. |
| Get Length Cm *(pure)* | `float GetLengthCm() const` | Length of the wire from plug to plug in centimeters. |
| Get Wire Style *(pure)* | `UVWVWireStyle* GetWireStyle() const` | Style of this wire (may be null for the defaults). |
| Is Live *(pure)* | `bool IsLive() const` | True while both ends carry power. |
| Get Waypoints *(pure)* | `TArray<FVector> GetWaypoints() const` | Interior waypoints in world space, ordered from socket A to socket B. |
| Get Polyline *(pure)* | `TArray<FVector> GetPolyline() const` | The whole route including plugs and leads, from socket A to socket B. |
| Get Distance To Point *(pure)* | `float GetDistanceToPoint(const FVector& Point) const` | Distance from a point to the wire in centimeters. |

## Voltweave Work Lamp (`AVWVWorkLamp`)

Derives from `AVWVConsumerDevice`. Header: `VWVDevices.h`.

A work lamp on a stand.

## FVWVComponentRef (`FVWVComponentRef`)

Header: `VWVAutomation.h`.

Points at a component of an Actor: the Actor and, if it has several of the right kind, the component's name.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Actor (`Actor`) | `TSoftObjectPtr<AActor>` |  | Actor that owns the component. Leave empty to use the Actor of the component that holds this reference. *(editable)* |
| Component Name (`ComponentName`) | `FName` |  | Name of the component. Leave empty to use the first suitable component. *(editable)* |

## FVWVComponentSave (`FVWVComponentSave`)

Header: `VWVPersistence.h`.

Saved values of one component (a source, a switch, a fuel tank...), keyed by value name.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Component Name (`ComponentName`) | `FName` |  |  *(read only)* |
| Values (`Values`) | `TMap<FName, float>` |  |  *(read only)* |

## FVWVDeviceSave (`FVWVDeviceSave`)

Header: `VWVPersistence.h`.

Saved state of one device.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Key (`Key`) | `FString` |  | Persistent id as text, or the Actor name for devices without an id component. *(read only)* |
| Runtime Spawned (`bRuntimeSpawned`) | `bool` | `false` |  *(read only)* |
| Spawn Class (`SpawnClass`) | `TSoftClassPtr<AActor>` |  |  *(read only)* |
| Transform (`Transform`) | `FTransform` |  |  *(read only)* |
| Components (`Components`) | `TArray<FVWVComponentSave>` |  |  *(read only)* |

## FVWVEdgeSave (`FVWVEdgeSave`)

Header: `VWVPersistence.h`.

A connection between two nodes that is not a player built wire (designer wiring, editor cables).

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Device A (`DeviceA`) | `FString` |  |  *(read only)* |
| Node A (`NodeA`) | `FName` |  |  *(read only)* |
| Device B (`DeviceB`) | `FString` |  |  *(read only)* |
| Node B (`NodeB`) | `FName` |  |  *(read only)* |

## FVWVNetworkSnapshot (`FVWVNetworkSnapshot`)

Header: `VWVSnapshot.h`.

Compact summary of one network, available on server and clients (the core only offers network totals on the server).

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Network Id (`NetworkId`) | `int32` | `INDEX_NONE` |  *(read only)* |
| State (`State`) | `EVWVNetworkState` | `EVWVNetworkState::Idle` |  *(read only)* |
| Node Count (`NodeCount`) | `int32` | `0` |  *(read only)* |
| Supply Capacity Watts (`SupplyCapacityWatts`) | `int32` | `0` | Watts, rounded to 10 W. *(read only)* |
| Demand Watts (`DemandWatts`) | `int32` | `0` |  *(read only)* |
| Delivered Watts (`DeliveredWatts`) | `int32` | `0` |  *(read only)* |
| Battery Discharge Watts (`BatteryDischargeWatts`) | `int32` | `0` |  *(read only)* |
| Battery Charge Watts (`BatteryChargeWatts`) | `int32` | `0` |  *(read only)* |

## FVWVPanelData (`FVWVPanelData`)

Header: `VWVPanelComponent.h`.

Everything a gauge, screen or indicator light of a control panel needs, collected in one place.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Valid (`bValid`) | `bool` | `false` | False while the panel has no node to read. *(read only)* |
| Energized (`bEnergized`) | `bool` | `false` | The node itself is energized. *(read only)* |
| Indicator (`Indicator`) | `EVWVIndicatorState` | `EVWVIndicatorState::Off` |  *(read only)* |
| Network State (`NetworkState`) | `EVWVNetworkState` | `EVWVNetworkState::Idle` | Health of the network the node belongs to. *(read only)* |
| Network Id (`NetworkId`) | `int32` | `INDEX_NONE` |  *(read only)* |
| Node Count (`NodeCount`) | `int32` | `0` |  *(read only)* |
| Supply Watts (`SupplyWatts`) | `float` | `0.f` | Watts the network can deliver, requests and delivers (rounded to 10 W). *(read only)* |
| Demand Watts (`DemandWatts`) | `float` | `0.f` |  *(read only)* |
| Delivered Watts (`DeliveredWatts`) | `float` | `0.f` |  *(read only)* |
| Load Fraction (`LoadFraction`) | `float` | `0.f` | Delivered watts relative to the supply, 0..1. *(read only)* |
| Overloaded (`bOverloaded`) | `bool` | `false` | True if demand exceeds what the network delivers. *(read only)* |
| Battery Fraction (`BatteryFraction`) | `float` | `-1.f` | Charge of the first battery on the panel's Actor (0..1), or a negative value if it has none. *(read only)* |
| Fuel Fraction (`FuelFraction`) | `float` | `-1.f` | Fill level of the first fuel tank on the panel's Actor (0..1), or a negative value if it has none. *(read only)* |

## FVWVRestoreReport (`FVWVRestoreReport`)

Header: `VWVPersistence.h`.

What a load did. Problems never abort a load: missing or duplicate devices are skipped and listed here.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Success (`bSuccess`) | `bool` | `false` |  *(read only)* |
| Devices Restored (`DevicesRestored`) | `int32` | `0` |  *(read only)* |
| Devices Spawned (`DevicesSpawned`) | `int32` | `0` |  *(read only)* |
| Devices Removed (`DevicesRemoved`) | `int32` | `0` |  *(read only)* |
| Devices Missing (`DevicesMissing`) | `int32` | `0` |  *(read only)* |
| Edges Connected (`EdgesConnected`) | `int32` | `0` |  *(read only)* |
| Edges Disconnected (`EdgesDisconnected`) | `int32` | `0` |  *(read only)* |
| Wires Restored (`WiresRestored`) | `int32` | `0` |  *(read only)* |
| Wires Skipped (`WiresSkipped`) | `int32` | `0` |  *(read only)* |
| Warnings (`Warnings`) | `TArray<FString>` |  |  *(read only)* |

## FVWVSaveData (`FVWVSaveData`)

Header: `VWVPersistence.h`.

Everything Voltweave saves about a world. Versioned: new plugin versions can read old data.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Version (`Version`) | `int32` | `VWVSaveDataVersion` |  *(read only)* |
| Devices (`Devices`) | `TArray<FVWVDeviceSave>` |  |  *(read only)* |
| Edges (`Edges`) | `TArray<FVWVEdgeSave>` |  |  *(read only)* |
| Wires (`Wires`) | `TArray<FVWVWireSave>` |  |  *(read only)* |

## FVWVWireSave (`FVWVWireSave`)

Header: `VWVPersistence.h`.

A player built wire with its route.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Device A (`DeviceA`) | `FString` |  |  *(read only)* |
| Socket A (`SocketA`) | `FName` |  |  *(read only)* |
| Device B (`DeviceB`) | `FString` |  |  *(read only)* |
| Socket B (`SocketB`) | `FName` |  |  *(read only)* |
| Waypoints (`Waypoints`) | `TArray<FVector>` |  |  *(read only)* |
| Style (`Style`) | `FSoftObjectPath` |  |  *(read only)* |

## FVWVWiringSession (`FVWVWiringSession`)

Header: `VWVWiringComponent.h`.

The wire a player currently carries. Replicated to the owning player only.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Active (`bActive`) | `bool` | `false` | True while the player carries a wire. *(read only)* |
| Source (`Source`) | `TObjectPtr<UVWVSocketComponent>` |  | Socket the wire is plugged into. *(read only)* |
| Waypoints (`Waypoints`) | `TArray<FVector_NetQuantize10>` |  | Bends placed so far, from the source plug towards the player. *(read only)* |
| Style (`Style`) | `TObjectPtr<UVWVWireStyle>` |  | Style of the wire (null for the defaults). *(read only)* |
| Used Length Cm (`UsedLengthCm`) | `float` | `0.f` | Length of wire already laid, up to the last waypoint. *(read only)* |
| Max Length Cm (`MaxLengthCm`) | `float` | `0.f` | Longest wire the player can build in this session. *(read only)* |

## IVWVEnvironmentProvider (`IVWVEnvironmentProvider`)

Blueprint interface. Header: `VWVEnvironmentSource.h`.

Optional link to your weather or day-night system. Implement it on the GameState or WorldSettings (C++ or Blueprint) and environment sources use your values instead of their built-in cycle.

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Environment Factor | `float GetEnvironmentFactor(EVWVEnvironmentKind Kind) const` | Strength of the environment for a source kind, 0 (none) to 1 (best). Return a negative value to let the built-in model decide. |

## IVWVRefuelable (`IVWVRefuelable`)

Blueprint interface. Header: `VWVFuelTankComponent.h`.

Implement on any Actor that can be refuelled (a generator, a vehicle, a lantern) so players and tools can fill it without knowing its class.

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Add Fuel | `float AddFuel(float Liters)` | Adds fuel. Returns the amount that was accepted in liters. Server only. |
| Get Fuel Fraction | `float GetFuelFraction() const` | Fill level between 0 and 1. |

## IVWVWireInventory (`IVWVWireInventory`)

Blueprint interface. Header: `VWVWireInventory.h`.

Optional bridge to your inventory. Implement it on the player's Pawn, PlayerController or PlayerState (C++ or Blueprint) and the wiring component asks it how much wire the player owns, spends it when a wire is built and gives it back when a wire is removed. Without the interface the player has unlimited wire, limited only by the wire style. All calls happen on the server.

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Available Wire Length | `float GetAvailableWireLength(const UVWVWireStyle* Style) const` | Length of wire of this style the player can use right now, in centimeters. Return a negative value for unlimited. |
| Spend Wire Length | `bool SpendWireLength(const UVWVWireStyle* Style, float LengthCm)` | Takes the length of a finished wire out of the inventory. Return false to refuse (the wire is not built). |
| Refund Wire Length | `void RefundWireLength(const UVWVWireStyle* Style, float LengthCm)` | Puts wire back, e.g. when a player removes a wire. |

## Voltweave Builder (`UVWVBuilderComponent`)

Derives from `UActorComponent`. Header: `VWVBuilderComponent.h`.

Lets players place and remove devices (generators, batteries, lamps, ... any Actor class you allow) while the game runs, so they can build their own power networks together with the wiring component. Add it to the PlayerController. Every request is validated on the server: the class must be on the allow list, the spot must be within reach and free, the player must not exceed the placement limit. Devices that bring Voltweave node components join the grid by themselves; wires attached to a removed device disappear with it.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Allowed Classes (`AllowedClasses`) | `TArray<TSubclassOf<AActor>>` |  | Actor classes this player may place. Requests for other classes are refused. *(editable)* |
| Reach Distance Cm (`ReachDistanceCm`) | `float` | `600.f` | How far from the player a device may be placed or removed. *(editable)* |
| Max Placed Devices (`MaxPlacedDevices`) | `int32` | `0` | Devices one player may have placed at the same time. 0 means unlimited. *(editable)* |
| Grid Snap Cm (`GridSnapCm`) | `float` | `0.f` | Placement positions snap to this grid. 0 disables snapping. *(editable)* |
| Placement Channel (`PlacementChannel`) | `TEnumAsByte<ECollisionChannel>` | `ECC_Visibility` | Channel used to find the floor under the aim point. *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Device Placed (`OnDevicePlaced`) | `AActor* Device`, `TSubclassOf<AActor> DeviceClass` | Fires on the server when a device was placed. |
| On Device Removed (`OnDeviceRemoved`) | `TSubclassOf<AActor> DeviceClass` | Fires on the server when a device was removed. |
| On Placement Rejected (`OnPlacementRejected`) | `EVWVWireResult Reason`, `FName Operation` | Fires for the player when the server refused a request. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Place Device | `void PlaceDevice(TSubclassOf<AActor> DeviceClass, const FTransform& Transform)` | Asks the server to place a device. |
| Remove Device | `void RemoveDevice(AActor* Device)` | Asks the server to remove a device that was placed by a builder. |
| Get Placement Transform | `bool GetPlacementTransform(const FVector& Origin, const FVector& Direction, float YawDegrees, FTransform& OutTransform) const` | Where a device would stand if the player aims along Direction: the aimed surface point snapped to the grid, rotated by YawDegrees. |
| Get Placed Devices *(pure)* | `TArray<AActor*> GetPlacedDevices() const` | Devices this player placed that still exist. |

## Voltweave Environment Source (`UVWVEnvironmentSourceComponent`)

Derives from `UActorComponent`. Header: `VWVEnvironmentSource.h`.

Makes a Voltweave Power Source follow the environment: a solar panel produces by day, a wind turbine with the breeze. The component sets the source's output scale a few times per second on the server (a replicated value, so clients see it too). The built-in models are deterministic and need nothing from your project; plug in your own day and weather through IVWVEnvironmentProvider.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Kind (`Kind`) | `EVWVEnvironmentKind` | `EVWVEnvironmentKind::Solar` |  *(editable)* |
| Source Name (`SourceName`) | `FName` |  | Name of the power source to drive. Leave empty to use the first source of the Actor. *(editable)* |
| Use Provider (`bUseProvider`) | `bool` | `true` | Asks the GameState and the WorldSettings for a provider first. *(editable)* |
| Day Length Seconds (`DayLengthSeconds`) | `float` | `600.f` | Length of a day in real seconds (Solar). *(editable)* |
| Start Time Of Day (`StartTimeOfDay`) | `float` | `0.4f` | Time of day at game start, 0 = midnight, 0.5 = noon (Solar). *(editable)* |
| Cloud Strength (`CloudStrength`) | `float` | `0.3f` | How much clouds can reduce sunlight, 0..1 (Solar). *(editable)* |
| Average Wind (`AverageWind`) | `float` | `0.5f` | Average wind strength 0..1 (Wind). *(editable)* |
| Gustiness (`Gustiness`) | `float` | `0.4f` | How much the wind varies around the average, 0..1 (Wind). *(editable)* |
| Smoothing Seconds (`SmoothingSeconds`) | `float` | `2.f` | Seconds over which the output follows a change. *(editable)* |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Target Factor *(pure)* | `float GetTargetFactor() const` | The factor the model gives right now (0..1), before smoothing. |
| Evaluate Daylight *(pure)* | `static float EvaluateDaylight(float TimeOfDay)` | The built-in day and night curve for a time of day in [0..1] (0 midnight): zero at night, one at noon. |

## Voltweave Fault (`UVWVFaultComponent`)

Derives from `UActorComponent`. Header: `VWVFaultComponent.h`.

Health and repair for a device. Damage it from your game (explosions, overloads, enemies, a script) with ApplyDamage; when the health falls to the fault threshold the device fails the way you chose, and players bring it back with Repair (the Repair interaction does this). Health is replicated, so every player can see the device's condition and show sparks, smoke and sounds from the events.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Max Health (`MaxHealth`) | `float` | `100.f` | Health of a new device. *(editable)* |
| Fault Threshold Fraction (`FaultThresholdFraction`) | `float` | `0.25f` | The device is faulted while its health is at or below this fraction of MaxHealth. *(editable)* |
| Repaired Fraction (`RepairedFraction`) | `float` | `0.6f` | The device is repaired (fault ends) once its health is above this fraction. *(editable)* |
| Effect (`Effect`) | `EVWVFaultEffect` | `EVWVFaultEffect::DisableDevice` | What a fault does to the device. *(editable)* |
| Reduced Output Scale (`ReducedOutputScale`) | `float` | `0.3f` | Output scale of a source while faulted, for the ReduceOutput effect. *(editable)* |
| Node Name (`NodeName`) | `FName` |  | Node that fails. Leave empty to use every node of the Actor. *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Faulted (`OnFaulted`) | `UVWVFaultComponent* Fault` | Fires on server and clients when the device becomes faulted. |
| On Repaired (`OnRepaired`) | `UVWVFaultComponent* Fault` | Fires on server and clients when the device is repaired. |
| On Health Changed (`OnHealthChanged`) | `UVWVFaultComponent* Fault` | Fires on server and clients when the health changed. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Apply Damage | `void ApplyDamage(float Amount)` | Removes health. Server only. |
| Repair | `void Repair(float Amount)` | Adds health. Server only. |
| Set Health | `void SetHealth(float NewHealth)` | Sets the health directly. Server only. |
| Get Health *(pure)* | `float GetHealth() const` | Current health. |
| Get Health Fraction *(pure)* | `float GetHealthFraction() const` | Health between 0 and 1. |
| Is Faulted *(pure)* | `bool IsFaulted() const` | True while the device is faulted. |

## Voltweave Fuel Tank (`UVWVFuelTankComponent`)

Derives from `UActorComponent`. Header: `VWVFuelTankComponent.h`.

A fuel tank for a power source. While the source runs it burns fuel: a little when idle and more the harder the source is loaded (the load comes from the grid, so a generator that feeds more lamps empties faster). When the tank is empty the source stops. Add the component to the Actor that has the Voltweave Power Source. Everything is decided on the server; the fill level is replicated.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Capacity Liters (`CapacityLiters`) | `float` | `60.f` | Tank size in liters. *(editable)* |
| Initial Fill Fraction (`InitialFillFraction`) | `float` | `0.5f` | Fuel in the tank when the game starts, as a fraction of the capacity. *(editable)* |
| Idle Liters Per Hour (`IdleLitersPerHour`) | `float` | `2.f` | Consumption while the source runs without load, in liters per hour. *(editable)* |
| Full Load Liters Per Hour (`FullLoadLitersPerHour`) | `float` | `14.f` | Consumption at full load in liters per hour. Real consumption is interpolated by the source's load. *(editable)* |
| Time Scale (`TimeScale`) | `float` | `1.f` | Speeds fuel consumption up for gameplay (a value of 60 burns one hour of fuel per minute). *(editable)* |
| Low Fuel Fraction (`LowFuelFraction`) | `float` | `0.15f` | A low fuel warning is sent when the fill level falls below this fraction. *(editable)* |
| Source Name (`SourceName`) | `FName` |  | Name of the power source this tank feeds. Leave empty to use the first source of the Actor. *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Fuel Low (`OnFuelLow`) | `UVWVFuelTankComponent* Tank` | Fires on the server and clients when the fuel falls below the warning threshold. |
| On Fuel Empty (`OnFuelEmpty`) | `UVWVFuelTankComponent* Tank` | Fires on the server and clients when the tank runs empty. |
| On Refueled (`OnRefueled`) | `UVWVFuelTankComponent* Tank` | Fires on the server and clients when fuel is added. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Refuel | `float Refuel(float Liters)` | Adds fuel, returns the accepted amount in liters. Server only. |
| Set Fuel Liters | `void SetFuelLiters(float Liters)` | Sets the fill level. Server only. |
| Try Start Source | `bool TryStartSource()` | Starts the source if there is fuel. Use this instead of calling SetRunning on the source. Server only. Returns false for an empty tank. |
| Get Fuel Liters *(pure)* | `float GetFuelLiters() const` | Fuel in liters (replicated in steps of 0.1 L). |
| Get Fill Fraction *(pure)* | `float GetFillFraction() const` | Fill level between 0 and 1. |
| Get Seconds Remaining *(pure)* | `float GetSecondsRemaining() const` | Estimated seconds of running time left at the current load, or a negative value if the source does not burn fuel right now. |
| Get Current Liters Per Hour *(pure)* | `float GetCurrentLitersPerHour() const` | Current consumption in liters per hour (before TimeScale). Server only. |
| Is Low *(pure)* | `bool IsLow() const` | True if the fill level is below the warning threshold. |
| Get Source *(pure)* | `UVWVSourceComponent* GetSource() const` | The power source this tank feeds. |

## Voltweave Interactable (`UVWVInteractableComponent`)

Derives from `USceneComponent`. Header: `VWVInteraction.h`.

Makes part of a device usable by players: a lever, a button, a valve. Place it where the player should aim and pick what it does. The player's interactor component finds it, the server checks reach and rules and then applies the action to the device's Voltweave component, so it works in multiplayer without extra code. Everything else (lever animation, sound) hooks into OnInteracted, which fires on the server and on every client.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Kind (`Kind`) | `EVWVInteractionKind` | `EVWVInteractionKind::ToggleSwitch` | What this interactable does. *(editable)* |
| Target Name (`TargetName`) | `FName` |  | Name of the component it acts on. Leave empty to use the first suitable component of the Actor. *(editable)* |
| Display Name (`DisplayName`) | `FText` |  | Name shown to the player. The prompt adds the action, e.g. "Main breaker: Reset". *(editable)* |
| Reach Cm (`ReachCm`) | `float` | `250.f` | How far from the player this can be used. *(editable)* |
| Repair Per Use (`RepairPerUse`) | `float` | `25.f` | Health restored per use, for the Repair kind. *(editable)* |
| Fuel Liters Per Use (`FuelLitersPerUse`) | `float` | `10.f` | Liters poured per use, for the Refuel kind. *(editable)* |
| Interaction Enabled (`bInteractionEnabled`) | `bool` | `true` | A disabled interactable is skipped by the interactor. *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Interacted (`OnInteracted`) | `UVWVInteractableComponent* Interactable`, `AController* Instigator` | Fires on the server and on all clients after a successful interaction. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Action Text *(pure)* | `FText GetActionText() const` | Text of the action that would happen now, e.g. "Switch off". Works on clients. |
| Get Prompt Text *(pure)* | `FText GetPromptText() const` | Display name plus action, ready for a HUD prompt. |
| Can Interact | `bool CanInteract(AController* Instigator) const` | Extra gate for your own rules (needs a key, an item, a skill). Override in a Blueprint child component. Server only. |

## Voltweave Interactor (`UVWVInteractorComponent`)

Derives from `UActorComponent`. Header: `VWVInteraction.h`.

Lets a player use interactables. Add it to the PlayerController. Call FindInteractable every frame (or on a timer) with the camera location and direction to show a prompt, and Interact when the player presses the button.

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Interaction Rejected (`OnInteractionRejected`) | `EVWVWireResult Reason`, `UVWVInteractableComponent* Interactable` | Fires for the player when the server refused an interaction. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Find Interactable | `UVWVInteractableComponent* FindInteractable(const FVector& Origin, const FVector& Direction, float MaxDistanceCm = 300.f, float MaxAngleDegrees = 8.f) const` | Finds the interactable the player aims at. |
| Interact | `void Interact(UVWVInteractableComponent* Interactable)` | Asks the server to use an interactable. |

## Voltweave Logic Gate (`UVWVLogicGateComponent`)

Derives from `UVWVSignalComponent`. Header: `VWVAutomation.h`.

Combines other signals: "pump runs when the tank is low AND the generator is on". Inputs are timers, sensors or other gates.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Gate (`Gate`) | `EVWVGateType` | `EVWVGateType::And` |  *(editable)* |
| Inputs (`Inputs`) | `TArray<FVWVComponentRef>` |  | The signals combined by the gate (Not uses the first one). *(editable)* |

## Voltweave Panel (`UVWVPanelComponent`)

Derives from `UActorComponent`. Header: `VWVPanelComponent.h`.

Collects the readings a control panel shows: the network totals of the node it watches, the node's own state, and the charge and fuel level of the same Actor. It works on the server and on clients and fires OnPanelUpdated only when a reading changed, so screens, gauges and lamps (UMG, materials, meshes) just bind to it. The network totals reach clients through the grid snapshot, which is cheap and bounded.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Node Name (`NodeName`) | `FName` |  | The node whose network the panel shows. Leave empty to use the first node of the Actor. *(editable)* |
| Update Interval (`UpdateInterval`) | `float` | `0.2f` | How often the readings are compared, in seconds. *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Panel Updated (`OnPanelUpdated`) | `const FVWVPanelData& Data` | Fires on server and clients when any reading changed. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Data *(pure)* | `FVWVPanelData GetData() const` | The current readings. |
| Refresh | `void Refresh()` | Reads the sources again right now. |

## Voltweave Persistent Id (`UVWVPersistentIdComponent`)

Derives from `UActorComponent`. Header: `VWVPersistence.h`.

Gives an Actor a stable identity for saving. Add it to every device whose state should survive a save and load. Devices placed in the level get their Id automatically in the editor; devices spawned while playing (see the builder component) get one when they are created. Without this component the Actor's name is used, which is stable for level devices but not for spawned ones.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Id (`Id`) | `FGuid` |  | Stable identifier of the device. Assigned automatically; do not copy it between devices. *(editable)* |
| Runtime Spawned (`bRuntimeSpawned`) | `bool` | `false` | True for devices that were spawned while the game was running: the loader recreates them from SpawnClass. *(runtime state)* |
| Spawn Class (`SpawnClass`) | `TSoftClassPtr<AActor>` |  | Class used to recreate a runtime spawned device. *(runtime state)* |

## UVWVSaveGame (`UVWVSaveGame`)

Derives from `USaveGame`. Header: `VWVPersistence.h`.

The save game object written to a slot.

## UVWVSaveSubsystem (`UVWVSaveSubsystem`)

Derives from `UWorldSubsystem`. Header: `VWVPersistence.h`.

Saves and restores the electrical state of a world: device settings, fuel, battery charge, protection states, the wiring (designer connections and player built wires with their routes) and devices that players placed while playing. Server (or single player) only. Use it with your own save system through Capture/Restore, or with the slot functions for a quick start. It does not save anything but Voltweave state; positions of ordinary Actors stay with your save game.

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Capture World | `bool CaptureWorld(FVWVSaveData& OutData) const` | Reads the current state of all Voltweave devices of the world. |
| Restore World | `FVWVRestoreReport RestoreWorld(const FVWVSaveData& Data)` | Applies saved data to the world: recreates placed devices, reconnects everything and restores all settings. |
| Save To Slot | `bool SaveToSlot(const FString& SlotName, int32 UserIndex = 0) const` | Captures the world and writes it to a save slot. |
| Load From Slot | `FVWVRestoreReport LoadFromSlot(const FString& SlotName, int32 UserIndex = 0)` | Reads a save slot and restores the world from it. |
| Get Device Key *(pure)* | `static FString GetDeviceKey(const AActor* Device)` | Stable key of a device Actor as used in the save data. |

## UVWVSignalComponent (`UVWVSignalComponent`)

Derives from `UActorComponent`. Header: `VWVAutomation.h`.

Base of the automation components (timer, sensor, logic gate). A signal is an on/off output that can drive devices: it closes a switch, starts a generator, switches a consumer, closes a breaker, enables a node or socket. Signals are evaluated a few times per second on the server, never recursively, and a signal that flips too often (a gate wired to its own output) is suspended and reported, so a bad setup can never freeze the game.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Targets (`Targets`) | `TArray<FVWVComponentRef>` |  | Devices this signal drives. When the output is on they are "on" (closed, running, switched on, enabled), otherwise "off". *(editable)* |
| Invert Output (`bInvertOutput`) | `bool` | `false` | Inverts the output before it is applied. *(editable)* |
| Evaluation Interval (`EvaluationInterval`) | `float` | `0.2f` | Seconds between two evaluations. *(editable)* |
| Max Changes Per Second (`MaxChangesPerSecond`) | `int32` | `4` | A signal that changes more often than this per second is suspended (protection against feedback loops). *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Output Changed (`OnOutputChanged`) | `UVWVSignalComponent* Signal`, `bool bOutput` | Fires on server and clients when the output changes. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Output *(pure)* | `bool GetOutput() const` | The output after inversion. Works on server and clients. |
| Is Suspended *(pure)* | `bool IsSuspended() const` | True if the signal was suspended because it changed too often. Reset with ResumeSignal. |
| Resume Signal | `void ResumeSignal()` | Lets a suspended signal work again. Server only. |

## UVWVSnapshotSubsystem (`UVWVSnapshotSubsystem`)

Derives from `UWorldSubsystem`. Header: `VWVSnapshot.h`.

Access to the network summaries on server and clients.

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Snapshot Updated (`OnSnapshotUpdated`) |  | Fires on server and clients when any summary changed. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Network Snapshot | `bool GetNetworkSnapshot(int32 NetworkId, FVWVNetworkSnapshot& OutSnapshot) const` | Summary of a network. On the server it is read from the grid directly, on clients from the replicated snapshot. |
| Get Snapshot For Node | `bool GetSnapshotForNode(const UVWVNodeComponent* Node, FVWVNetworkSnapshot& OutSnapshot) const` | Summary of the network a node belongs to. |
| Get All Snapshots | `TArray<FVWVNetworkSnapshot> GetAllSnapshots() const` | All network summaries. |

## Voltweave Socket (`UVWVSocketComponent`)

Derives from `USceneComponent`. Header: `VWVSocketComponent.h`.

A place on an Actor where a player can plug in a wire, like a power outlet or a terminal. The socket belongs to one Voltweave node of the same Actor: a wire plugged into the socket connects that node. Place the component where the plug should be; the socket's forward axis (X) is the direction the wire leaves it. The owning Actor must replicate for multiplayer games. Wires and reservations are managed by the server.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Display Name (`DisplayName`) | `FText` |  | Name shown to the player (UI prompts). *(editable)* |
| Socket Type (`SocketType`) | `FName` | `TEXT("Power")` | Only sockets with the same type can be wired together. Use different names for e.g. "Power" and "Data". *(editable)* |
| Direction (`Direction`) | `EVWVSocketDirection` | `EVWVSocketDirection::Bidirectional` | Direction of power flow. Output sockets only join Input or Bidirectional ones. *(editable)* |
| Max Wires (`MaxWires`) | `int32` | `1` | How many wires can be plugged in at the same time. *(editable)* |
| Node Name (`NodeName`) | `FName` |  | Name of the Voltweave node component this socket feeds. Leave empty to use the first node of the Actor. *(editable)* |
| Plug Color (`PlugColor`) | `FLinearColor` | `FLinearColor(0.1f, 0.35f, 1.f)` | Hint for UI and highlighting: colour of the plug. *(editable)* |
| Socket Enabled (`bSocketEnabled`) | `bool` | `true` | A switched off socket refuses new wires. Existing wires stay. *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Wires Changed (`OnWiresChanged`) | `UVWVSocketComponent* Socket` | Fires on server and clients when a wire is plugged in or removed. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Linked Node *(pure)* | `UVWVNodeComponent* GetLinkedNode() const` | The node this socket feeds. |
| Get Plug Location *(pure)* | `FVector GetPlugLocation() const` | World location of the plug. |
| Get Plug Direction *(pure)* | `FVector GetPlugDirection() const` | Direction the wire leaves the plug. |
| Get Wires *(pure)* | `TArray<AVWVWireActor*> GetWires() const` | Wires plugged into this socket. |
| Get Wire Count *(pure)* | `int32 GetWireCount() const` | Number of wires plugged in. |
| Get Free Slots *(pure)* | `int32 GetFreeSlots() const` | Slots that are still free (not plugged in and not reserved by a carrying player). |
| Is Reserved *(pure)* | `bool IsReserved() const` | True if a player is carrying a wire towards this socket. |
| Check Compatibility *(pure)* | `EVWVWireResult CheckCompatibility(const UVWVSocketComponent* Other) const` | Checks whether a wire between this socket and Other would be accepted, ignoring reach and route: both sockets must be valid and enabled, of the same type, with matching directions, belong to different nodes that are not wired yet. Free capacity of Other is checked; this socket is assumed to be the one the player already holds. |

## Voltweave Threshold Sensor (`UVWVThresholdSensorComponent`)

Derives from `UVWVSignalComponent`. Header: `VWVAutomation.h`.

Turns a reading into an on/off signal with hysteresis: start a generator when the battery is low, shed loads at a power shortage.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Measure (`Measure`) | `EVWVMeasure` | `EVWVMeasure::BatteryCharge` |  *(editable)* |
| On Above (`OnAbove`) | `float` | `0.8f` | The output turns on when the reading rises above this value. *(editable)* |
| Off Below (`OffBelow`) | `float` | `0.3f` | The output turns off when the reading falls below this value (keep it lower than OnAbove for hysteresis). *(editable)* |
| Node Name (`NodeName`) | `FName` |  | Node whose network is measured. Leave empty to use the first node of the Actor. *(editable)* |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Reading *(pure)* | `float GetReading() const` | The last measured value. |

## Voltweave Timer (`UVWVTimerComponent`)

Derives from `UVWVSignalComponent`. Header: `VWVAutomation.h`.

Time based automation: lights that come on after a delay, doors that close again, a pump that cycles.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Mode (`Mode`) | `EVWVTimerMode` | `EVWVTimerMode::Pulse` |  *(editable)* |
| Delay (`Delay`) | `float` | `5.f` | Seconds until the output turns on (OnDelay). *(editable)* |
| Duration (`Duration`) | `float` | `5.f` | Seconds the output stays on (Pulse). *(editable)* |
| Period (`Period`) | `float` | `3.f` | Seconds between toggles (Interval). *(editable)* |
| Start On Begin Play (`bStartOnBeginPlay`) | `bool` | `false` | Starts the timer when the game begins. *(editable)* |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Trigger | `void Trigger()` | Starts (or restarts) the timer. Server only. |
| Reset Timer | `void ResetTimer()` | Stops the timer and turns the output off. Server only. |

## UVWVWireStyle (`UVWVWireStyle`)

Derives from `UPrimaryDataAsset`. Header: `VWVWireStyle.h`.

Look and limits of a wire. Create one in the Content Browser (Miscellaneous > Data Asset > VWVWireStyle) and hand it to the wiring component or a wire actor. Every setting has a sensible default, so wires also work without a style.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Display Name (`DisplayName`) | `FText` |  | Name shown in UI. *(editable)* |
| Thickness Cm (`ThicknessCm`) | `float` | `2.2f` | Wire diameter in centimeters. *(editable)* |
| Max Length Cm (`MaxLengthCm`) | `float` | `2500.f` | Longest wire a player can build with this style. *(editable)* |
| Live Color (`LiveColor`) | `FLinearColor` | `FLinearColor(0.1f, 0.9f, 0.3f)` | Colour while power flows through the wire. *(editable)* |
| Dead Color (`DeadColor`) | `FLinearColor` | `FLinearColor(0.02f, 0.02f, 0.025f)` | Colour of the insulation while the wire is dead. *(editable)* |
| Material (`Material`) | `TObjectPtr<UMaterialInterface>` |  | Material of the wire. It should expose the vector parameters "Color" and "Emissive". A plain engine material is used when empty. *(editable)* |
| Segment Mesh (`SegmentMesh`) | `TObjectPtr<UStaticMesh>` |  | Mesh of one wire segment. It is bent along the route. Uses the engine cylinder when empty. *(editable)* |
| Segment Forward Axis (`SegmentForwardAxis`) | `int32` | `2` | Axis of the segment mesh that runs along its length (0 = X, 1 = Y, 2 = Z). The engine cylinder runs along Z. *(editable)* |
| Segment Mesh Diameter Cm (`SegmentMeshDiameterCm`) | `float` | `100.f` | Diameter of the segment mesh in centimeters; the wire is scaled so its thickness matches ThicknessCm. *(editable)* |
| Hanging Sag (`HangingSag`) | `float` | `0.04f` | How far a wire without waypoints (hanging between two sockets) sags, as a fraction of its length. *(editable)* |
| Plug Lead Cm (`PlugLeadCm`) | `float` | `10.f` | Distance the wire leaves a plug straight before it bends, in centimeters. *(editable)* |

## Voltweave Wiring (`UVWVWiringComponent`)

Derives from `UActorComponent`. Header: `VWVWiringComponent.h`.

Lets a player pull wires between sockets. Add it to the PlayerController (recommended) or to the Pawn. Two ways to wire, both validated on the server: - Carry mode: BeginWiring on a socket, AddWaypoint to bend the wire around obstacles, CommitWiring on a second socket. The wire the player has left shrinks with every waypoint; the player can undo waypoints or cancel. - Two-point mode: PlaceWire connects two sockets at once, for building games where the player picks both ends in a menu. PickUpWireEnd unplugs one end of a finished wire and carries it on (rewiring), RemoveWire deletes a wire. The component has no input of its own: call these functions from your input handling (Enhanced Input, legacy input, UI). Every request is a server RPC; nothing changes on the client until the server accepted it.

**Properties**

| Name | Type | Default | Description |
|---|---|---|---|
| Default Style (`DefaultStyle`) | `TObjectPtr<UVWVWireStyle>` |  | Style used when a request does not name one. *(editable)* |
| Reach Distance Cm (`ReachDistanceCm`) | `float` | `350.f` | How far the player may stand from a plug to pick it up or plug into it. *(editable)* |
| Waypoint Distance Cm (`WaypointDistanceCm`) | `float` | `700.f` | How far from the player a waypoint may be placed. *(editable)* |
| Placement Reach Cm (`PlacementReachCm`) | `float` | `2500.f` | In two-point mode the player must be within this distance of one of the two plugs. *(editable)* |
| Tether Slack Cm (`TetherSlackCm`) | `float` | `120.f` | The carried wire breaks off when the player is this much farther away than the wire is long. *(editable)* |
| Obstruction Channel (`ObstructionChannel`) | `TEnumAsByte<ECollisionChannel>` | `ECC_Visibility` | Collision channel the wire must not pass through. *(editable)* |

**Events**

| Name | Parameters | Description |
|---|---|---|
| On Wiring Started (`OnWiringStarted`) | `UVWVSocketComponent* Source` | Fires for the player when a wire was picked up. |
| On Wiring Ended (`OnWiringEnded`) | `EVWVWiringEndReason Reason`, `AVWVWireActor* Wire` | Fires for the player when the carried wire is gone: connected, cancelled, torn off... |
| On Wiring Changed (`OnWiringChanged`) |  | Fires when waypoints or the used length changed. |
| On Wire Rejected (`OnWireRejected`) | `EVWVWireResult Reason`, `FName Operation` | Fires for the player when the server refused a request. Show the reason in your UI. |
| On Wire Built (`OnWireBuilt`) | `AVWVWireActor* Wire` | Fires on the server when a player built a wire. |

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Begin Wiring | `void BeginWiring(UVWVSocketComponent* Socket, UVWVWireStyle* Style = nullptr)` | Picks up a wire at a socket and starts carrying it. |
| Add Waypoint | `void AddWaypoint(FVector Location)` | Bends the carried wire around something: adds a waypoint at the location. |
| Remove Last Waypoint | `void RemoveLastWaypoint()` | Takes back the last waypoint. |
| Commit Wiring | `void CommitWiring(UVWVSocketComponent* Target)` | Plugs the carried wire into a socket and connects the two nodes. |
| Cancel Wiring | `void CancelWiring()` | Drops the carried wire. |
| Place Wire | `void PlaceWire(UVWVSocketComponent* SocketA, UVWVSocketComponent* SocketB, const TArray<FVector>& Waypoints, UVWVWireStyle* Style = nullptr)` | Two-point mode: connects two sockets at once along the optional waypoints. |
| Pick Up Wire End | `void PickUpWireEnd(AVWVWireActor* Wire, UVWVSocketComponent* EndSocket)` | Unplugs one end of a finished wire and carries it on, keeping the route laid so far. |
| Remove Wire | `void RemoveWire(AVWVWireActor* Wire)` | Removes a finished wire. |
| Is Wiring *(pure)* | `bool IsWiring() const` | True while the player carries a wire. |
| Get Session *(pure)* | `const FVWVWiringSession& GetSession() const` | The carried wire. |
| Get Remaining Length Cm *(pure)* | `float GetRemainingLengthCm(const FVector& HandLocation) const` | Wire left, in centimeters, if the free end is at HandLocation (negative: too far). |
| Get Tip Location *(pure)* | `FVector GetTipLocation() const` | The point where the carried wire currently ends: the last waypoint or the lead of the source plug. |
| Find Target Socket | `UVWVSocketComponent* FindTargetSocket(const FVector& Origin, const FVector& Direction, float MaxDistanceCm = 400.f, float MaxAngleDegrees = 10.f) const` | Finds the socket the player aims at. While carrying a wire only sockets the wire could connect to are found. |
| Evaluate Commit | `EVWVWireResult EvaluateCommit(UVWVSocketComponent* Target) const` | Checks the carried wire against a target without changing anything (same rules as the server). Use it to colour a preview. |
| Update Preview | `void UpdatePreview(const FVector& HandLocation, UVWVSocketComponent* HoverSocket = nullptr)` | Draws the carried wire as a local, unreplicated preview from the source plug over the waypoints to HandLocation or, with a HoverSocket, to that plug. The preview is blue while valid and red otherwise. Call it every frame while carrying. |
| Clear Preview | `void ClearPreview()` | Removes the preview. Done automatically when the session ends. |

## UVWVWiringSubsystem (`UVWVWiringSubsystem`)

Derives from `UWorldSubsystem`. Header: `VWVWiringSubsystem.h`.

Keeps track of every socket and wire of a world and answers "what is the player aiming at?". Sockets and wires register themselves; you never create or call anything to keep it up to date.

**Functions**

| Blueprint name | C++ signature | Description |
|---|---|---|
| Get Sockets | `TArray<UVWVSocketComponent*> GetSockets() const` | All sockets of this world. |
| Get Wires | `TArray<AVWVWireActor*> GetWires() const` | All finished wires of this world (not previews). |
| Find Best Socket | `UVWVSocketComponent* FindBestSocket(const FVector& Origin, const FVector& Direction, float MaxDistanceCm = 400.f, float MaxAngleDegrees = 10.f, const UVWVSocketComponent* CompatibleWith = nullptr, bool bRequireLineOfSight = true, const AActor* IgnoredActor = nullptr) const` | Finds the socket the player is aiming at: the one closest to the aim ray inside the cone. @param CompatibleWith If set, only sockets that could be wired to this socket are returned. @param bRequireLineOfSight If true, sockets hidden behind geometry are skipped. @param IgnoredActor Actor that never blocks the line of sight (the player). |
| Find Wire Near | `AVWVWireActor* FindWireNear(const FVector& Point, float MaxDistanceCm = 30.f) const` | Finds the wire closest to a point, e.g. the end of the aim ray. Returns null if none is within MaxDistanceCm. |
| Find Best Interactable | `UVWVInteractableComponent* FindBestInteractable(const FVector& Origin, const FVector& Direction, float MaxDistanceCm = 300.f, float MaxAngleDegrees = 8.f, const AActor* IgnoredActor = nullptr) const` | Finds the interactable the player aims at: the one closest to the aim ray inside the cone and in line of sight. |

