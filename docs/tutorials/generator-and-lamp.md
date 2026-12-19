# 1. A generator and a lamp

You build two Actors from components, connect them and react to the power in a Blueprint.

**You need:** a level and the plugin enabled. **Time:** about 15 minutes.

## Step 1: the generator

1. In the Content Browser create an **Actor** Blueprint and name it `BP_MyGenerator`.
2. Open it. In the **Components** panel choose **Add** and search for "Voltweave". Add **Voltweave Power Source**. Name it `PowerSource`.
3. Select it. In **Details** set *Max Output Watts* to 1000 and keep *Running* on.
4. In the Actor's class defaults tick **Replicates**. Your Actor will work in multiplayer later without more changes.
5. **Compile** and save.

## Step 2: the lamp

1. Create a second Actor Blueprint, `BP_MyLamp`, with the component **Voltweave Power Consumer**. Name it `PowerConsumer`. Set *Requested Watts* to 100.
2. Add a **Point Light** and set its *Mobility* to **Movable**. Static lights cannot change at runtime.
3. Add **Voltweave State Feedback**. In *Preset* choose *Lamp* and keep *Targets* empty, so it drives all lights of this Actor.
4. Tick **Replicates**, compile and save.

## Step 3: connect them

Place both Actors in the level. Two ways to connect them, use either:

* **A cable Actor.** Drag `BP_VWV_Cable` from `Voltweave Content/Blueprints` into the level and set its **Start > Actor** and **End > Actor** to your two Actors.
* **Initial Connections.** Select the generator's `PowerSource` in the level. Under *Initial Connections* add one entry and pick the lamp Actor.

Press **Build > Check Map** to see whether anything is unconnected, then play. The lamp is lit.

## Step 4: react to power in a Blueprint

You want something to happen when the lamp's power changes. A door that opens while it has power is the classic example.

1. Create an Actor Blueprint `BP_MyPowerDoor` with a **Voltweave Power Consumer** named `PowerConsumer` (and a mesh if you like).
2. Select `PowerConsumer`. In **Details** scroll to **Events** and click **+** next to **On Power State Changed**. The event graph gets an event node.
3. Build the graph:

<figure markdown class="vwv-graph">
  ![Blueprint graph: On Power State Changed of the PowerConsumer, New State equal to Powered into a Branch, which prints Door opens or Door closes](../assets/img/blueprints/power-door.png)
  <figcaption>The event gives the consumer, the new and the old state. Compare New State with the enum value Powered and branch on it.</figcaption>
</figure>

Replace the two **Print String** nodes with your own door animation (a Timeline or a Set Actor Location). The event runs on the server **and** on every client, so the animation plays everywhere.

!!! info "What are the states?"
    A consumer is `Off` (not requesting power), `Unpowered` (requesting and receiving nothing), `Underpowered` (a brownout) or `Powered`. See [Sharing power](../concepts/sharing-power.md).

## Step 5: try it

* In the generator Blueprint add **Event BeginPlay → Delay (5 s) → Set Running (false)** with the *PowerSource* as target. Five seconds after the start the generator stops and the door closes.

<figure markdown class="vwv-graph">
  ![Event Begin Play into Delay 5 seconds into Set Running with the Power Source as target and New Running off](../assets/img/blueprints/generator-timer.png)
  <figcaption>Set Running is a server function: in a multiplayer game this graph runs on the server.</figcaption>
</figure>

* Open the console with the tilde key and enter `Voltweave.Debug.Draw 1` to see the network drawn in the world.

## What you learned

* Any Actor joins the grid by adding a node component.
* Connect with a cable Actor or *Initial Connections*.
* Bind **On Power State Changed** for visuals and gameplay, never poll.

Next: [A switch and a breaker](switch-and-breaker.md).
