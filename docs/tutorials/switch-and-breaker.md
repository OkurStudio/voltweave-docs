# 2. A switch and a breaker

You add a switch and a breaker to the first network, overload it on purpose and see the breaker protect it.

**You need:** [tutorial 1](generator-and-lamp.md) or the ready-made Actors `BP_VWV_Generator`, `BP_VWV_Lamp`, `BP_VWV_Switch` and `BP_VWV_Breaker`. **Time:** about 10 minutes.

## Step 1: a chain

Place a generator, a breaker, a switch and three lamps. Connect them with cables in this order:

```text
generator — breaker — switch — lamp
                          └──── lamp
                          └──── lamp
```

Each connection is one cable Actor (or an *Initial Connections* entry). Select the breaker's *Breaker* component and set *Rated Watts* to 250. The generator offers 1000 W and each lamp asks for 100 W.

## Step 2: play with the switch

Play. While the game runs, select the switch Actor in the **World Outliner** and its *Switch* component. Untick **Closed**: the three lamps go dark. Tick it again: they come back.

## Step 3: overload it

The three lamps ask for 300 W and the breaker is rated for 250 W. The flow is 1.2 times the rating, so the breaker **heats up**. Watch *Heat* in **Voltweave | Runtime State** of the breaker. Heat rises faster the bigger the overload; at 1 the breaker trips and the lamps go dark.

* With *Time To Trip At Double Load* at 3 seconds, a small overload takes much longer than a large one.
* *Instant Trip Ratio* (default 4) trips immediately when the flow reaches four times the rating, like a short circuit.

## Step 4: reset it

A tripped breaker stays open until it is closed again. In the Blueprint of your choice call **Close Breaker** (server only). Or set *Auto Reset Delay Seconds* to 5 to let it close by itself. A fuse never resets: **Replace Fuse** puts a new one in.

To reset from a key press, use a **Voltweave Interactable** with *Kind* *Reset Protection* on the breaker Actor, and the interactor from [tutorial 3](player-wiring.md).

## Step 5: react to a trip

In the Blueprint of the breaker select the *Breaker* component and add **On Tripped**. Play a spark and a sound there. It fires on the server and on clients.

!!! tip "Which lamps go dark?"
    Everything behind the open breaker is a separate network, with no source. Lamps in front of it (if any) keep their power. Open the **Voltweave Debugger** tab (*Window > Developer Tools*) while playing to see both networks.

## What you learned

* A switch conducts only while closed; a breaker measures the flow through it.
* Overloads heat a breaker on an inverse-time curve.
* Resets are interactions, so the player needs a way to walk there.

Next: [Players pull cables](player-wiring.md).
