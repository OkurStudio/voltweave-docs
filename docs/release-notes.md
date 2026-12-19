# Changelog

The release notes of the plugin. Versions before 2.0.0 were release candidates and early builds.

## 2.0.0

Players can now wire the grid themselves. The 0.2.0 grid API, the solver, the Blueprint Actors and the editor cable are unchanged, so existing content needs no changes ([migration](migration.md)).

**New module `VoltweaveGameplay`** (runtime, same plugin folder, no extra plugin dependency):

* **Runtime wiring.** Sockets, carry mode and two-point mode, bends, rewiring and removal. The server validates reach, length, obstruction and compatibility. Slot reservation, late join and disconnect clean-up. Bounded, replicated wire Actors. See [Runtime cable system](systems/runtime-cables.md).
* **Player-built networks.** The builder component with an allow list, reach, a limit and collision checks. See [Runtime building](systems/building.md).
* **13 devices.** Diesel generator with a fuel tank, solar panel, wind turbine, battery rack, portable power station, distribution box, breaker cabinet, control console, work lamp, high bay lamp, wall lamp, ventilation fan and sliding door. See [Included devices](content/devices.md).
* **Fuel, damage and repair.** See [Fuel](systems/fuel.md) and [Faults and repair](systems/faults-repair.md).
* **Automation.** Timers, threshold sensors and logic gates with loop protection. See [Automation and logic](systems/automation.md).
* **Environment sources** with a day cycle and wind, and a provider interface for your own. See [Renewable energy](systems/renewables.md).
* **Panels and the grid snapshot** for control screens on clients. See [Distribution and protection](systems/distribution-protection.md#panels-and-the-network-snapshot).
* **Interaction layer.** The interactor and interactable components, with server-side reach and line-of-sight checks.
* **Versioned save and load** with stable ids. See [Save and load](systems/save-load.md).

**New content:** 37 game-ready meshes, the master material `M_VWV_Surface` (colour, edge wear, dirt), live screen and LED materials and 26 sounds. See [Included meshes and materials](content/meshes-materials.md).

**Quality:**

* Every kit mesh has simple collision, so players no longer walk through walls, machines and shelves. The door frame keeps its opening free.
* The sliding door has two leaves that meet in the middle.
* Socket and switch selection weighs the aim more than the distance; the HUD prompt shows the socket and the switch together.
* The builder retries 2 cm higher when a device that rests on the floor touches the floor collision.
* Orientation: pivots are where the documentation says they are; moving parts have an explicit motion contract (`PosePart`: spin, needle, slide); positions of sockets, interaction points, parts and lights come from anchor files (`Resources/Anchors/*.json`) and are checked by automated tests. See [Custom meshes](customization/custom-meshes.md).
* Interaction points and sockets sit on visible hardware. A line-of-sight check stops an interaction through the body of the device that owns the point.
* Geometry: z-fighting between coplanar faces and duplicate faces were removed in all 37 meshes.

**Verification:** 59 automated tests in development; a dedicated server with two clients and a late joiner (19 of 19 checks, no mismatch); performance measured against 0.2.0 (the core solver shows no regression). See [Performance](performance.md) and [Known limitations](known-limitations.md).

**Packaging:** the plugin descriptor now says `"EnabledByDefault": false`. With it, a Blueprint-only project can package a game that contains the plugin without adding a C++ class (see [Blueprint-only projects](known-limitations.md#blueprint-only-projects)). The plugin must be switched on in *Edit > Plugins* (or in the `.uproject`) after you add it. When you upgrade a project that never listed Voltweave in its `.uproject` (the plugin used to be on by default), tick it once; see the [migration guide](migration.md).

**Other:** the plugin is no longer marked beta. The documentation was rewritten for 2.0: tutorials, system pages, a content guide and a migration guide. The plugin's `Docs` folder is an offline copy exported from this site. The documentation of 0.2.0 stays online as an [archive](archive.md). The six-bay demo plugin is no longer distributed. The free demo project does not contain the plugin: it uses the Voltweave plugin from Fab.

## 0.2.0-rc.3 (release candidate)

Release preparation only. No gameplay features and no solver, component or content changes.

* The plugin descriptors carry the publisher, documentation and support addresses. Support is handled through GitHub Issues of the documentation repository; the [Support](support.md) page explains what never to post in the public tracker.
* The documents inside the plugin link to this site and name the support channel.
* Two tutorial steps corrected: how to bind a component event in the editor, and what an emptying battery does.

## 0.2.0-rc.2 (release candidate)

Packaging and documentation only. No gameplay features and no solver, component or content changes.

* Publisher and copyright set: every source file carries the copyright line of the legal owner, and the plugin descriptors name the publisher OkurStudio.
* The installation and requirements documents now separate editor use from packaging a game, and state which behaviours are tested and which are still being confirmed.
* The package archives use forward-slash paths.

## 0.2.0-rc.1 (release candidate)

Quality release on top of 0.1.0. No new gameplay features.

* Renamed to **Voltweave** (class prefix `VWV`).
* The demo moved to the optional **Voltweave Demo** plugin. The core plugin no longer depends on Enhanced Input and does not change any input settings.
* New: Map Check validation (unwired nodes, broken cables, feedback without a node or with static lights, inert settings).
* Fault tolerance: invalid numbers (NaN, infinity, negative) are sanitised in the solver; *Initial Connections* that point at Actors spawned later connect when those Actors begin play; cables re-wire recreated nodes; State Feedback waits for a node that is added at runtime and keeps the lights' authored intensity across rebinds.
* Authority warnings from clients are rate limited instead of flooding the log.
* New tutorials; the demo HUD scales with resolution, offers `R` restart and `Esc` quit, with a brighter hall and readable boards.
* 33 automated tests in development (random graph invariants, validation, robustness) plus a server and client replication scenario.

## 0.1.0

First feature-complete build for Unreal Engine 5.8.

* Solver: networks, priority and proportional allocation, all-or-nothing consumers and minimum fraction, redundancy, batteries, protection flow.
* Components: Junction, Power Source, Power Consumer, Switch, Breaker / Fuse, Battery, State Feedback; Cable Actor.
* Grid subsystem with network events, console commands and project settings.
* Server-authoritative replication of all state.
* Editor: wiring visualizer, live runtime state in the Details panel, Voltweave Debugger tab.
* Demo level with six bays and ready-made Blueprint Actors.
