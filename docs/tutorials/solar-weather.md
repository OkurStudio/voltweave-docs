# 5. Solar power and the weather

A solar panel that produces power by day, and then follows your own day and night system.

**You need:** [tutorial 1](generator-and-lamp.md) or any Actor with a consumer. **Time:** about 10 minutes.

## Step 1: the built-in day

1. Place a **Voltweave Solar Panel** in the level. It has a 1500 W source and an environment source that follows a built-in day of 600 seconds with clouds.
2. Connect the panel's output socket to a lamp or a battery rack with a cable (see [tutorial 3](player-wiring.md)), or use your own Actor from tutorial 1 with a **Voltweave Power Source** and a **Voltweave Environment Source** (kind *Solar*).
3. Play and select the *Power* component of the panel. Watch **Output Scale** and **Output Watts** rise and fall over the day.

## Step 2: wind

A **Voltweave Wind Turbine** (2500 W) does the same with a wind that varies slowly and gusts. Tune *Average Wind* and *Gustiness* on its environment source.

## Step 3: your own day and night

If your game already has a day and night cycle, tell Voltweave. The environment sources ask the **GameState** (or the WorldSettings) before they use the built-in model.

### In Blueprints

1. Create a Blueprint child of your Game State Base, `BP_MyGameState`.
2. Open **Class Settings**. Under **Interfaces**, click **Add** and choose **Voltweave Environment Provider**.
3. Implement the function **Get Environment Factor**. It gets the `Kind` (*Solar*, *Wind* or *Custom*). Return your sun height as a number from 0 (night) to 1 (noon) for *Solar*, your wind strength for *Wind*, and **-1** for everything else.
4. In your Game Mode set **Game State Class** to the Blueprint.

### In C++

```cpp title="MyWeatherState.h"
--8<-- "MyWeatherState.h"
```

```cpp title="MyWeatherState.cpp"
--8<-- "MyWeatherState.cpp"
```

The solar panel now produces exactly what your day gives: no sun at night means no output, and a battery or generator has to cover the night. Combine it with [tutorial 4](battery-automation.md) for a base that runs on batteries at night and recharges by day.

## What you learned

* Environment sources drive the *Output Scale* of a source.
* A provider on the Game State replaces the built-in day and wind.
* A negative factor means "I do not decide, use the built-in model".

Next: [Checking multiplayer](multiplayer-check.md).
