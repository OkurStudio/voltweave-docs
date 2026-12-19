# Multiplayer

The grid is **server authoritative**.

* The server (or a standalone or listen-server host) simulates the grid and is the only one allowed to change it.
* Every node component replicates the state needed to *show* the grid: the wiring, the enabled flag, the energized flag and the network id, and per type the source's output and running flag, the consumer's power state and granted watts, the switch position, the protection device's state, flow and heat, and the battery's energy, state and power.
* Clients never simulate. The component events (**On Power State Changed**, **On Switch Changed** and so on) also fire on clients when the replicated state arrives, so visuals and sounds work the same everywhere. **Voltweave State Feedback** and the **Voltweave Cable** work on clients out of the box.

## Setup checklist

1. The Actor that owns a node **must replicate** (*Replicates* is on). Components of Actors that do not replicate cannot send their state to clients. All `BP_VWV_*` Actors already replicate. **Build > Check Map** reports a node whose Actor does not replicate.
2. Place or spawn the Actors on the server, as usual.
3. Make changes (**Set Switched On**, **Toggle**, **Close Breaker** and so on) **on the server**. On a client these functions log a warning and do nothing. The warning is rate limited, so a call made every frame does not flood the log.

## Letting players interact

Component functions are not RPCs. A client asks the server to act through an Actor it owns, usually its pawn or its player controller:

1. On the client, find the node the player is looking at or pressing a button for.
2. Call a **Run on Server** event on the pawn and pass the node (or the Actor) as a parameter.
3. On the server, **validate** the request (range, line of sight, permissions) and then call the function, for example **Toggle** on a switch.

In C++ this is a `UFUNCTION(Server, Reliable)` on your character. A complete, compiled example is on the [C++ page](guides/cpp.md#let-a-player-act-on-the-grid). Always validate on the server: never trust a client.

## Nodes added while playing

**Add Grid Node To Actor** (server only) creates a node at runtime. It replicates like any other node when the owning Actor replicates, including to clients that join later. Unreal gives replicated dynamic components their own automatically generated names on each machine, so refer to such a node by reference (the return value of the function), not by its component name.

## What clients can see

The solver runs on the server, so aggregated network statistics (**Get Networks**, **Get Network Info** of the grid subsystem) exist only there. Clients can read each node's own values (granted watts, flow, charge and so on), its **Network Id** and its **Energized** flag.

For network totals on a client, Voltweave 2.0 adds the **grid snapshot**: one replicated Actor per world carries a small summary per network. Read it with the snapshot subsystem or a **Voltweave Panel** component, see [Panels and the network snapshot](systems/distribution-protection.md#panels-and-the-network-snapshot).

## Bandwidth

Values are only updated when they change noticeably (for example the output of a source by 0.5 W, the energy of a battery by 0.2 percent of its capacity, the heat of a protection device by 2 percent), so a steady grid sends nothing.

## Runtime wiring, building and interaction (2.0)

The gameplay layer follows the same rule: the server decides.

* **Requests are server RPCs.** The wiring, builder and interactor components send reliable server RPCs; the server validates and applies them. Put these three components on the **PlayerController**, because an RPC reaches the server only from an Actor that the player's connection owns. Rejections come back to the requesting player only (**On Wire Rejected**, **On Placement Rejected**, **On Interaction Rejected**).
* **Reservation.** **Begin Wiring** reserves a socket slot on the server. Two players who ask for the same single-slot socket at the same moment: one wins, the other gets `SocketBusy`. The reservation is released on commit, cancel, tether break, when the carrier leaves, when its pawn is destroyed and when the source device is destroyed.
* **Atomic cables.** A cable is created completely or not at all. Wires are replicated Actors with at most 16 quantized route points. Late joiners receive them through normal replication.
* **The carried cable** (the wiring session) is replicated to the owning player only. Other players see the finished cable, not the one being carried. Use **Update Preview** for a local preview.
* **Authority of devices.** Interactions are checked on the server: reach, an enabled flag, your own **Can Interact** rule and the line of sight. Events (**On Interacted** and the state events) fire on the server and on every client for effects.
* **Fuel and health** replicate in coarse steps (0.1 L and 0.1 health), so a running generator does not flood the network.
* **Placed devices** are spawned by the server and replicate as normal Actors.
* **Save and load** run on the server only, see [Save and load](systems/save-load.md).

### Your own code

1. Ask the server through the components above, or through a *Run on Server* event on the PlayerController.
2. Validate on the server: distance, permission, state.
3. Use component events for visuals; do not copy server state into client variables by hand.
4. Test with the editor: *Play As Client* with two players, see [Checking multiplayer](tutorials/multiplayer-check.md).

## How it is verified

The development repository contains automated scenarios that are not part of the distributed package.

* **Core grid.** A scripted scenario runs on a dedicated server and a connected client. The server switches, trips, overloads and drains the grid step by step and adds a node at runtime, and after each step the state of every node is logged on both sides; all steps must be identical. A client that joins after the scenario must receive the identical final state.
* **Gameplay layer.** A dedicated server with two clients and a late joiner runs a race for one socket, carry and commit, two-point placement, pick-up and rewire, a refused request, and a carrier that leaves while holding a cable. The replicated state of server and clients is compared after every step: in the final run **19 of 19 checks** passed with no mismatch, also under emulated latency and packet loss (80 ms with 2 % loss and 150 ms with 5 % loss).
* A listen server was checked with a smoke run.

These are automated scenarios. **No manual session with two people was played for this release**, and the plugin was not tested with many clients. See [Known limitations](known-limitations.md).
