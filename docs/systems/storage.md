# Battery and energy storage

A **Voltweave Battery** node stores energy. It charges from surplus power and discharges to cover a shortage, and never does both at once. The component page [Battery](../components/battery.md) lists every property. This page shows how batteries behave in a game.

![A battery rack that is charging](../assets/img/demo/p11_rack_charging.jpg)

## Behaviour

* Sources first: a battery only discharges when the sources of its network cannot cover the demand.
* Charging uses surplus only: with no surplus the battery stays as it is.
* Charge efficiency (default 0.9) means that a battery stores 90 % of the energy it draws.
* States: `Idle`, `Charging`, `Discharging`, `Empty` and `Full`. **On Battery State Changed** fires on the server and the clients.
* Energy is in watt seconds. 3,600,000 Ws are one kilowatt hour.

## Batteries among the devices

| Device | Energy | Charge | Discharge | Sockets |
|---|---|---|---|---|
| Voltweave Battery Rack | 3,600,000 Ws (1 kWh) | up to 2000 W | up to 3000 W | *TerminalA* and *TerminalB* |
| Voltweave Portable Power Station | 360,000 Ws (100 Wh) | up to 400 W | up to 600 W | *Terminal* and *TerminalB* |

Both show their charge on a screen and can be damaged and repaired. The rack's terminals are bidirectional: a battery is at the same time a consumer (charging) and a source (discharging), so a cable from a generator to a rack charges it and a cable from the rack to a lamp lets the lamp run on stored energy.

## Reading the charge

| From | Use |
|---|---|
| Blueprint | **Get Charge Fraction** (0 to 1), **Get Stored Energy**, **Get Seconds Until Empty**, **Get Power Watts** |
| A screen | The panel component's `BatteryFraction`, see [Panels](distribution-protection.md#panels-and-the-network-snapshot) |
| Automation | A [threshold sensor](automation.md) with *Measure* set to *Battery Charge* |

## Placing a battery at runtime

Players can place a rack with the [builder](building.md) and wire it into the grid like any other device.

![Placing a battery rack in build mode](../assets/img/demo/p08_rack_placed.jpg)

## Saving

The stored energy is part of the [save data](save-load.md), and is applied again after the wiring is restored, so a restored battery keeps its exact saved charge.
