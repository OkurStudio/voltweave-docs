# 6. Checking multiplayer

Voltweave is built for multiplayer, but your own Blueprints and C++ must follow the same rules. This tutorial shows how to test a session with a server and two clients from the editor.

**You need:** the level from tutorial 3. **Time:** about 10 minutes.

## Step 1: set up the session

1. Click the three dots next to the **Play** button and open **Advanced Settings** (the *Play* section of the Editor Preferences).
2. Set **Number of Players** to 2 and **Net Mode** to **Play As Client**. With *Play As Client* the editor starts a dedicated server in the background and connects both windows to it.
3. Press **Play**.

Both windows are clients of one dedicated server. To test a listen server instead, choose **Play As Listen Server**.

## Step 2: what to try

| Try | Expected |
|---|---|
| Player 1 starts the generator | Player 2 sees the generator running (sound, screen) |
| Player 1 takes a cable at the outlet | Player 2 does not see the carried cable. Only the owner does |
| Player 1 plugs the cable into the lamp | Both see the finished cable and the lamp lit |
| Both aim at the same free inlet and press at the same moment | One wins. The other gets `SocketBusy` from **On Wire Rejected** |
| Player 2 removes a cable | Both see it disappear and the lamp go dark |
| Player 2 closes the window and joins again later | The late joiner sees all cables and the current state |

## Step 3: the checklist when something differs

* Every Actor with a Voltweave node or socket has **Replicates** on.
* The wiring, interactor and builder components are on the **PlayerController**.
* Nothing changes the grid on a client. Calls to server-only functions from client code log a (rate limited) warning and do nothing.
* Your own interaction code asks the server, for example through a **Run on Server** event on the PlayerController, and validates the request there.
* Visual effects hang on the component events (**On Power State Changed**, **On Interacted**), which fire on the server and on every client.

## Step 4: what was tested by us

The plugin's own tests run a dedicated server with two clients and a late joiner and compare the replicated state of server and clients after every step: a race for one socket, carrying and committing a cable, two-point placement, pick-up and rewire, a refused request, a carrier who leaves while holding a cable. The result of the last run was 19 of 19 checks passing with no mismatch. These are automated scenarios; no manual two-person session has been played for this release. See [Multiplayer](../multiplayer.md) and [Known limitations](../known-limitations.md).

## Debugging a session

`Voltweave.Dump` prints the networks of the world where it is run: use it on the server to see the truth. In a client window the **Details** panel shows the replicated values of a selected component during Play In Editor. A difference between the two points to a missing *Replicates* or a change that was made on a client.
