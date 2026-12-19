# FAQ

## Setup

**Do I need C++ or Visual Studio?**
You do not have to write C++; everything is available from Blueprints and the Details panel. Whether you need a compiler depends on what you do:

* *Using Voltweave in the editor and Play In Editor:* if your copy contains compiled Editor binaries, no compiler is needed. If Unreal asks to rebuild the plugin modules when opening the project (this is what happens with the source package), you need Visual Studio 2022 with the *Game development with C++* workload once.
* *Packaging a game:* works from a Blueprint-only project, you do not have to add a C++ class. Unreal compiles the plugin into the packaged game, so the C++ toolchain (Visual Studio 2022 or Build Tools, *Game development with C++*) must be installed. Enable the plugin first. We tested a clean Blueprint-only project with a plugin copy in `Plugins` and with a simulated engine install; the real Fab launcher delivery has not been tested. Details: [Blueprint-only projects](known-limitations.md#blueprint-only-projects).

**Which platforms and engine versions are supported?**
Windows 64-bit and Unreal Engine 5.8 only (tested with 5.8.3; the packaging checks and the latest build ran on 5.8.4). The code is plain C++ without platform specific parts, but other platforms and engine versions are neither built nor tested.

**Does it need Enhanced Input or change my input settings?**
No. The plugin has no input of its own. The demos create their own mapping in code without touching your project's input settings, and the tutorials show how to call the wiring and interaction functions from your own input.

## Using it

**Does it work with my existing Actors?**
Yes. Add components to any Actor Blueprint or placed Actor. The components do not care about the Actor's class.

**Where is the Blueprint node for X?**
Search for "Voltweave" in the Blueprint context menu; everything is under the *Voltweave* categories. The [complete reference](api/reference.md) lists the Blueprint name of every function.

**Is it a real circuit simulation?**
No. It is a power budget model designed for games; see [How the grid works](concepts/how-it-works.md).

**How do I make a door that needs power?** See the [door scenario](scenarios/door.md).

**How do I make an emergency light?** See the [emergency light scenario](scenarios/emergency-light.md).

**How do I model a solar panel?** See the [solar panel scenario](scenarios/solar-panel.md).

**Can I connect more than two things?**
Yes. A node may have any number of wires; use junctions as distribution points.

**Can wires be cut or created while playing?**
Yes. Your code can do it on the server: **Connect To**, **Disconnect From**, **Set Node Enabled**, see [Wiring](guides/wiring.md). Players can pull and plug cables themselves with the wiring component, see [Runtime cable system](systems/runtime-cables.md).

**What happens when I mis-wire something?**
Run **Build > Check Map**. At runtime invalid numbers are treated as zero instead of breaking the grid, and calls from clients log a rate-limited warning. See [Troubleshooting](troubleshooting.md).

**Can I use the Blueprint Actors in my game?**
Yes, they are ordinary Blueprints. Duplicate and change them freely. They use only engine basic shapes and one material.

## Scale and features

**How many nodes can I have?**
In a development benchmark, a network of 2001 nodes with 40 breakers was evaluated in about 1.8 ms on a development PC. Large worlds usually consist of many small networks, which is cheaper. See [Time, updates and authority](concepts/time-and-authority.md).

**Does it support World Partition and streaming?**
Nodes register when they begin play and unregister when they end. Wires to nodes that are not loaded are created when both ends exist (cables retry when an end registers). Networks that span streaming cells were not stress tested.

**Does it save and load?**
Yes, since 2.0. The save subsystem saves and restores the electrical state of a world, including player-built wires and placed devices, to a save slot or into your own save game. See [Save and load](systems/save-load.md). The Blueprint node is **Get VWVSave Subsystem**. It does not save the health of fault components or the state of signals, which you can store yourself.

**Is it multiplayer ready?**
Yes: the grid is server authoritative and the state is replicated, including player wiring, building and interaction. It was verified with automated dedicated-server scenarios; no manual two-person session was played. See [Multiplayer](multiplayer.md) and [Known limitations](known-limitations.md).

**Can players pull cables?**
Yes. Add a Voltweave Wiring component to the PlayerController and sockets to your devices. [Tutorial 3](tutorials/player-wiring.md) builds it.

**Can players build things?**
Yes, with the Voltweave Builder component and an allow list of Actor classes. See [Runtime building](systems/building.md).

**Do I have to use the included devices and meshes?**
No. The 13 devices are normal Actors built from public components, and the art is plain static meshes. Use them, replace them or build your own, see [Custom device creation](customization/custom-devices.md).

**What is not supported?**
See [Known limitations](known-limitations.md). The main points: Windows 64-bit and Unreal Engine 5.8 only, a C++ project is required for packaging, and cable capacity (amperage) is not simulated.

**Is there a demo?**
Yes, and it is free. The [Playable demo guide](demo.md) describes the Showcase and the [official trailer](https://youtu.be/0jVh7yb34Qw) shows it. The [Windows demo](https://drive.google.com/file/d/1iwvdYXilPqLP3FGbXUt3eZOXDHBUnMrt/view?usp=sharing) is a standalone game: it needs neither Unreal Engine nor the plugin. The [demo project](https://drive.google.com/file/d/1K-_FyTvHPDUar2qfor3jI9-isW3uTnGt/view?usp=sharing) does not contain the plugin and **requires the Voltweave plugin you bought on Fab** (see [Open the demo project](demo.md#open-the-demo-project)).

**Where do I find the Fab page?**
The product page is linked on [Get Voltweave](resources.md): [Voltweave - Modular Power Grid System on Fab](https://www.fab.com/listings/11af6a8f-5761-485c-a41a-c9e152f08145). The trailer and the two demo downloads are listed there too.
