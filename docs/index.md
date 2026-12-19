---
title: Voltweave documentation
hide:
  - navigation
  - toc
---

<div class="vwv-hero" markdown>
![Voltweave: wire the power grid](assets/img/brand/01_cover.jpg)
</div>

# Voltweave

**A modular, replicated power grid for Unreal Engine 5.8.** Turn any Actor into a power source, consumer, switch, fuse, breaker or battery by adding a component. Let players pull cables, build devices and repair faults while the game runs.

<div class="vwv-badges" markdown>
<span>13 devices</span><span>37 meshes</span><span>Blueprint and C++</span><span>Server authoritative</span><span>Playable demo</span>
</div>

[Quick start :material-arrow-right:](getting-started/quick-start.md){ .md-button .md-button--primary }
[What is in Voltweave](introduction.md){ .md-button }
[Playable demo guide](demo.md){ .md-button }
[Voltweave on Fab](https://www.fab.com/listings/11af6a8f-5761-485c-a41a-c9e152f08145){ .md-button }

!!! info "Version"
    This documentation describes Voltweave **2.0.0** for Unreal Engine **5.8** on Windows 64-bit. Nothing else is supported in this release: see [Known limitations](known-limitations.md).

## Start here

<div class="grid cards" markdown>

-   :material-flash: **[Quick start](getting-started/quick-start.md)**

    A generator and a lamp in five minutes, then a player who pulls cables.

-   :material-school: **[Tutorials](tutorials/index.md)**

    Six steps from a lamp to automation and multiplayer, in Blueprint and C++.

-   :material-graph: **[Core concepts](concepts/core-concepts.md)**

    Nodes, networks, sockets, wires, signals and authority in one page.

-   :material-cable-data: **[Runtime cables](systems/runtime-cables.md)**

    Carry a cable, bend it around obstacles, plug it in. Validated by the server.

-   :material-view-grid: **[Included devices](content/devices.md)**

    Thirteen ready-made devices with sockets, switches, screens and sounds.

-   :material-code-braces: **[Blueprint](integration/blueprint.md) and [C++](guides/cpp.md)**

    Step by step Blueprint graphs, and C++ examples that are compiled against the real API.

-   :material-lan: **[Multiplayer](multiplayer.md)**

    Who may change what, what is replicated and how to check it.

-   :material-gamepad-variant: **[Playable demo guide](demo.md)**

    Controls, the ten objectives and how the demo uses the API.

-   :material-wrench: **[Troubleshooting](troubleshooting.md)**

    Setup checks, debug tools and the most common mistakes.

</div>

## What the documentation covers

| Area | Pages |
|---|---|
| Learn | [Introduction](introduction.md), [Installation](getting-started/installation.md), [Quick start](getting-started/quick-start.md), [Tutorials](tutorials/index.md), [Core concepts](concepts/core-concepts.md), [Architecture](concepts/architecture.md) |
| Systems | [Cables](systems/runtime-cables.md), [Generation](systems/generation.md), [Fuel](systems/fuel.md), [Storage](systems/storage.md), [Renewables](systems/renewables.md), [Distribution](systems/distribution-protection.md), [Faults](systems/faults-repair.md), [Building](systems/building.md), [Automation](systems/automation.md), [Save and load](systems/save-load.md) |
| Integrate | [Multiplayer](multiplayer.md), [Blueprint](integration/blueprint.md), [C++](guides/cpp.md), [API reference](api/index.md) |
| Content | [Devices](content/devices.md), [Meshes and materials](content/meshes-materials.md), [Custom devices](customization/custom-devices.md), [Custom meshes](customization/custom-meshes.md) |
| Help | [Performance](performance.md), [Troubleshooting](troubleshooting.md), [Known limitations](known-limitations.md), [FAQ](faq.md), [Migration](migration.md), [Changelog](release-notes.md) |

## Get Voltweave

The plugin is on [Fab](https://www.fab.com/listings/11af6a8f-5761-485c-a41a-c9e152f08145). Watch the [official trailer](https://youtu.be/0jVh7yb34Qw). The free demo is a [standalone Windows build](https://drive.google.com/file/d/1iwvdYXilPqLP3FGbXUt3eZOXDHBUnMrt/view?usp=sharing) (no plugin needed) and a [UE 5.8 demo project](https://drive.google.com/file/d/1K-_FyTvHPDUar2qfor3jI9-isW3uTnGt/view?usp=sharing) that requires the Voltweave plugin from Fab. Both are described in the [Playable demo guide](demo.md).

!!! note "Created with AI"
    Voltweave was developed with the help of generative AI tools (code, documentation and the content generation scripts) and is covered by automated tests and verification steps. Please report anything that does not behave as documented through the [support channel](support.md).
