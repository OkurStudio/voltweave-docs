# Automation and logic

Signals are on/off outputs that drive devices. A signal closes a switch, starts a generator through its fuel tank, switches a consumer, closes or opens a breaker, enables a node or a socket. You configure signals in the Details panel; there is no scripting.

![A sensor starts the generator when the battery runs low](../assets/img/brand/08_automation.jpg)

## The three signal components

| Component | Behaviour |
|---|---|
| Voltweave Timer (`UVWVTimerComponent`) | *On Delay*: on after *Delay* seconds. *Pulse*: on for *Duration* seconds. *Interval*: toggles every *Period* seconds while it runs. `Trigger()` starts it, `ResetTimer()` resets it, *Start On Begin Play* starts it by itself. |
| Voltweave Threshold Sensor (`UVWVThresholdSensorComponent`) | Turns a reading into a signal with hysteresis. |
| Voltweave Logic Gate (`UVWVLogicGateComponent`) | And, Or, Not or Xor of other signals. |

All three share these properties of the base `UVWVSignalComponent`:

| Property | Default | Meaning |
|---|---|---|
| Targets | empty | The devices this signal drives, each a component reference (an Actor and a component name). Empty means the components of the same Actor. |
| Invert Output | off | Inverts the output before it is applied. |
| Evaluation Interval | 0.2 s | How often the signal is evaluated, on the server. |
| Max Changes Per Second | 4 | The loop guard, see below. |

The output replicates, and **On Output Changed** fires on the server and the clients. `GetOutput()` and `IsSuspended()` read the state.

## The threshold sensor

![Details panel of a Voltweave Threshold Sensor](../assets/img/editor/threshold-sensor-details.png)

| Property | Default | Meaning |
|---|---|---|
| Measure | Battery Charge | What it reads, see the table below. |
| On Above | 0.8 | The output turns on when the reading is **above** this value. |
| Off Below | 0.3 | The output turns off when the reading is **below** this value. |
| Node Name | empty | The node to read for network measures. Empty means the first node of the Actor. |

| Measure | Reading |
|---|---|
| Network Load | Delivered watts relative to the supply of the node's network, 0 to 1. |
| Network Surplus Watts | Supply minus demand of the network in watts. Negative means a shortage. |
| Battery Charge | Charge of the first battery on the sensor's Actor, 0 to 1. |
| Fuel Level | Fill level of the first fuel tank on the sensor's Actor, 0 to 1. |
| Energized | 1 while the node is energized, otherwise 0. |

Between the two thresholds the output keeps its last value. That gap is the **hysteresis**: it stops a signal that hovers around one value from flickering.

## The logic gate

| Gate | Output |
|---|---|
| And | On when all inputs are on. With no inputs it is off. |
| Or | On when at least one input is on. |
| Not | The opposite of the first input. |
| Xor | On when an odd number of inputs is on. |

*Inputs* lists the signals to combine: timers, sensors or other gates.

## Loop protection

A signal that changes more often than *Max Changes Per Second* is **suspended** and a warning names it. A gate that is fed by its own output cannot freeze or flood the game this way. `ResumeSignal()` lets a suspended signal work again.

!!! warning "A signal owns its targets"
    A sensor whose output is off at the start also sets its targets to "off" when the game begins. If you start a generator by hand and a sensor drives that generator, the sensor will switch it off at the next evaluation. Decide which one is in charge of a device.

## Example: a generator that starts when the battery is low

A battery drains until it is below 30 %, the sensor turns the generator on, the battery charges to above 80 %, and the sensor turns the generator off again. *Invert Output* is on, because the sensor's own output means "the battery is full".

### In the editor

Add a *Voltweave Power Source*, a *Voltweave Battery*, a *Voltweave Fuel Tank* and a *Voltweave Threshold Sensor* to an Actor Blueprint. Select the sensor and set *Measure* to *Battery Charge*, *On Above* to 0.8, *Off Below* to 0.3, *Invert Output* to on and add the source to *Targets* with its component name. Connect the source to the battery (a cable, or **Connect To** on the server).

### In C++

```cpp title="MyAutoGenerator.h"
--8<-- "MyAutoGenerator.h"
```

```cpp title="MyAutoGenerator.cpp"
--8<-- "MyAutoGenerator.cpp"
```

## Timers

A timer is the simplest signal. A *Pulse* timer with *Duration* 10 and a door as target holds a door open for ten seconds each time you call **Trigger**. An *Interval* timer with a lamp as target makes the lamp blink with the period you set.

## Multiplayer

Signals run on the server and replicate their output. A target changes on the server, like any other change of the grid; clients see the result.
