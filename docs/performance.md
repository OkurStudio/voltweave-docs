# Performance and optimization

Voltweave is built so that a quiet grid costs almost nothing. This page shows what was measured, what costs something, and how to keep a large grid cheap.

## What was measured

Measured on an Intel i5-14600K with 32 GB of memory, Windows 11, Unreal Engine 5.8.3, a Development editor build without rendering (`-NullRHI`). A frame is one 0.1 s world tick on the server side, averaged over 300 frames. The numbers describe the plugin, not your game: they show the cost of the grid, with no rendering.

### Core grid

510 nodes (10 sources and 500 consumers). *Active* changes the requested power of 20 consumers every frame.

| | 0.2.0-rc3 | 2.0.0 |
|---|---|---|
| Idle, ms per frame | 0.074 | 0.074 |
| Active, ms per frame | 0.434 | 0.430 |

The core solver is the same code in both versions. A separate test solves a network of 2000 nodes in under 25 ms.

### Gameplay layer

200 generator and lamp pairs, 400 sockets, 200 wire Actors, all placed through the wiring component.

| Measurement | Result |
|---|---|
| Idle, ms per frame (200 wires, 510 nodes) | 0.074 |
| Active, ms per frame (20 load changes per frame) | 0.19 |
| Placing one 2.5 m wire, including the visual build, standalone | about 30 ms |

### The packaged demo

On the release machine (Intel i5-14600K, AMD Radeon RX 6600 8 GB) the packaged Shipping demo ran at about **75 frames per second at 1920x1080** (windowed, scripted scenario, 90 s). The level has a sky atmosphere, a sealed roof with skylights and many lit surfaces, so most of that cost is rendering, not the grid. A quality setting for the sky and the skylight shadows is not included.

## What costs something, and how to control it

| Cost | When | What you can do |
|---|---|---|
| Solving the grid | When wiring or state changes, and at *Solver Frequency Hz* (default 20) while a battery or a breaker is changing | Lower the frequency in the [project settings](components/settings.md) for large worlds with many batteries. Idle grids cost nothing. |
| Building a wire | Once, when a wire is placed. About 10 spline mesh components for a 2.5 m cable. A dedicated server skips the visuals. | The segment count is capped at 64 per wire. Use shorter wire styles in dense scenes. |
| Wires at rest | Nothing: wires have no tick | |
| Network traffic of the grid | Only when something changes. The panel snapshot is sent at most four times a second, rounded to 10 W | A steady grid sends nothing |
| Signals | Evaluated every *Evaluation Interval* (0.2 s) on the server | Raise it for rarely changing signals |
| Environment sources | Twice per second | |
| Blueprint events | One call per change per machine | Use events instead of Tick polling |
| Lights | Each lamp device has a spot light | Use the lamp devices sparingly in large halls, or turn off shadows on far lamps |

## Advice

1. **Do not poll.** Bind events (**On Power State Changed** and the rest) and do the work there.
2. **Keep networks small where it matters.** The solver works per network. Two independent networks cost the same as one network with the sum of the nodes, but a change in one does not touch the other. Use switches and breakers as natural splits.
3. **Turn debug draw off.** `Voltweave.Debug.Draw` draws every node, wire and label.
4. **Keep dedicated servers visual-free.** A server does not build wire meshes or play device sounds.
5. **Measure in a packaged build.** The editor adds a lot of overhead of its own.

## Network traffic

* The snapshot Actor sends only changed network summaries (four checks per second, rounded to 10 W).
* A wire replicates a quantised list of at most 16 points once per change.
* The fuel level and the health replicate in steps, so a running generator does not flood the channel.
* In the release checks, a dedicated server with two clients and a late joiner was also run with 80 ms latency and 2 % packet loss, and with 150 ms and 5 % loss. No state mismatch between server and clients appeared.
