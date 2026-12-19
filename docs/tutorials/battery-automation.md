# 4. A battery and automation

A generator charges a battery. A sensor starts the generator when the battery is low and stops it when the battery is full again. No tick and no script.

**You need:** a level. This tutorial builds the Actor from components. **Time:** about 15 minutes.

![A sensor starts the generator when the battery runs low](../assets/img/brand/08_automation.jpg)

## Step 1: the Actor

1. Create an Actor Blueprint `BP_AutoGenerator` and tick **Replicates**.
2. Add these components and name them as shown:

    | Component | Name | Settings |
    |---|---|---|
    | Voltweave Power Source | `PowerSource` | *Max Output Watts* 3000 |
    | Voltweave Battery | `Battery` | *Initial Charge Fraction* 0.2 |
    | Voltweave Fuel Tank | `FuelTank` | *Source Name* `PowerSource` |
    | Voltweave Threshold Sensor | `RefillSensor` | see step 2 |

    ![The components of the Actor in the Components panel](../assets/img/editor/components-panel.png)

## Step 2: the sensor

Select `RefillSensor` and set:

* *Measure*: **Battery Charge**
* *On Above*: 0.8 and *Off Below*: 0.3
* *Invert Output*: on, so the output means "the battery is low"
* *Targets*: add one entry and set *Component Name* to `PowerSource`

![Details panel of the Threshold Sensor](../assets/img/editor/threshold-sensor-details.png)

## Step 3: connect source and battery

The battery needs a connection to the source. In the Blueprint's **Event BeginPlay**, on the **server** (check **Has Authority**), call **Connect To** on `PowerSource` with `Battery` as the target.

## Step 4: play

* The battery starts at 20 %, so the sensor turns the generator on.
* While the generator runs the battery charges. Above 80 % the sensor turns the generator off.
* The generator stays off until the charge falls below 30 % again, which needs a load. Add a **Voltweave Power Consumer** to the Actor and connect it to the battery to see the whole cycle.

Open the **Voltweave Debugger** tab or select the components while playing: *Stored Watt Seconds* and *Output Watts* change.

!!! warning "The sensor owns the generator"
    A signal owns its targets. If you also start the generator by hand, the sensor takes it over at the next evaluation. For a generator that players control, drive it with an interaction and give the sensor a different target, or use a **Logic Gate** to combine both.

## The same in C++

```cpp title="MyAutoGenerator.h"
--8<-- "MyAutoGenerator.h"
```

```cpp title="MyAutoGenerator.cpp"
--8<-- "MyAutoGenerator.cpp"
```

## Variations

| Goal | Change |
|---|---|
| Shed lamps in a shortage | Measure *Network Surplus Watts*, *On Above* 0, *Off Below* -1, and target the lamps' consumers with *Invert Output* on. |
| A light that blinks | A *Voltweave Timer* in mode *Interval* targeting the consumer. |
| Run only when the door is closed **and** the battery is low | A *Voltweave Logic Gate* (And) with the sensor and a timer as inputs. |

More on the components: [Automation and logic](../systems/automation.md).

Next: [Solar power and the weather](solar-weather.md).
