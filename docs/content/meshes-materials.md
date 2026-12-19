# Included meshes and materials

Voltweave ships a complete industrial art kit, so a scene is playable the moment you install the plugin. Every asset is original, and all of it lives in the plugin's content folder (*Voltweave Content*; enable **Show Plugin Content** in the Content Browser settings).

![The art kit in the demo hall](../assets/img/brand/12_models_37.jpg)

## Contents at a glance

| Kind | Count | Where |
|---|---|---|
| Static meshes | 37 | `Art/Meshes` |
| Material assets | 29 (one master material, `M_VWV_Surface`, and its instances, plus the screen, LED and label materials) | `Art/Materials` |
| Textures | 7 | `Art/Textures` |
| Sounds | 26 | `Audio` |
| Blueprint Actors for the core components | 9 | `Blueprints` |
| Anchor files | one per mesh | `Resources/Anchors` of the plugin |

## Meshes

All sizes are the exported bounds in centimetres. The anchor column lists the sockets, interaction points, moving parts and lights declared in the mesh's anchor file, see [Custom meshes](../customization/custom-meshes.md#3-anchors).

### Devices

| Mesh | Size X × Y × Z (cm) | Anchors |
|---|---|---|
| `SM_VWV_Generator_Diesel` | 272.4 × 111.6 × 224.4 | 3 interactable, 1 part, 2 socket |
| `SM_VWV_Solar_Panel` | 190 × 121.8 × 139.7 | 1 interactable, 1 socket |
| `SM_VWV_Turbine_Tower` | 56 × 68 × 516.5 | 1 interactable, 1 part, 1 socket |
| `SM_VWV_Turbine_Rotor` | 298.2 × 38 × 258.3 | none |
| `SM_VWV_Battery_Rack` | 100.2 × 71.2 × 182.7 | 1 interactable, 2 socket |
| `SM_VWV_Power_Station` | 53 × 30.6 × 42.2 | 1 interactable, 2 socket |
| `SM_VWV_Distribution_Box` | 55.2 × 23.8 × 70.1 | 1 interactable, 4 socket |
| `SM_VWV_Cabinet_Breaker` | 71.8 × 26.6 × 96 | 2 interactable, 2 socket |
| `SM_VWV_Console_Control` | 97.8 × 71.2 × 160.5 | 2 interactable, 3 part, 2 socket |
| `SM_VWV_Light_Work` | 32.8 × 46.8 × 30.8 | 1 interactable, 1 light, 1 socket |
| `SM_VWV_Lamp_Highbay` | 51.4 × 51.4 × 121 | 1 light, 1 socket |
| `SM_VWV_Lamp_Wall` | 22 × 26.5 × 28.4 | 1 light, 1 socket |
| `SM_VWV_Fan_Housing` | 100 × 47.2 × 100 | 1 interactable, 1 part, 1 socket |
| `SM_VWV_Fan_Blades` | 84.6 × 7.2 × 80.5 | none |
| `SM_VWV_Door_Frame_Sliding` | 270 × 38.8 × 282 | 1 interactable, 2 part, 1 socket |
| `SM_VWV_Door_Leaf_Sliding` | 122 × 10.8 × 238 | none |

### Moving parts

| Mesh | Size X × Y × Z (cm) | Anchors |
|---|---|---|
| `SM_VWV_Needle` | 1 × 0.4 × 5.5 | none |
| `SM_VWV_Lever` | 5.6 × 5.6 × 22.8 | none |

### Environment kit

| Mesh | Size X × Y × Z (cm) | Anchors |
|---|---|---|
| `SM_VWV_Wall_Module_400` | 400 × 28.4 × 340 | none |
| `SM_VWV_Floor_Slab_400` | 400 × 400 × 20.5 | none |
| `SM_VWV_Column_Steel` | 34 × 34 × 406 | none |
| `SM_VWV_Truss_900` | 902.2 × 12 × 119.9 | none |
| `SM_VWV_Pipe_Run_300` | 303.6 × 34 × 66.9 | none |
| `SM_VWV_CableTray_300` | 300 × 48 × 61 | none |
| `SM_VWV_Cable_Run_400` | 413 × 74.4 × 10.4 | none |
| `SM_VWV_Door_Steel` | 120.2 × 18.4 × 224 | none |

### Props

| Mesh | Size X × Y × Z (cm) | Anchors |
|---|---|---|
| `SM_VWV_Barrel_Steel` | 60 × 60 × 90 | none |
| `SM_VWV_Jerrycan_Fuel` | 34 × 17 × 51.8 | none |
| `SM_VWV_Pallet_Boxes` | 120 × 110 × 52.5 | none |
| `SM_VWV_Crate_Steel` | 104 × 85 × 81 | none |
| `SM_VWV_Shelf_Steel` | 160 × 50 × 200 | none |
| `SM_VWV_Workbench` | 180 × 70 × 113 | none |
| `SM_VWV_Tool_Cart` | 70 × 46.8 × 93 | none |
| `SM_VWV_Cable_Reel` | 109 × 56.2 × 78 | none |
| `SM_VWV_Extinguisher` | 23 × 15.2 × 51.2 | none |
| `SM_VWV_Plug_Industrial` | 74 × 12.8 × 18 | none |
| `SM_VWV_Socket_Industrial` | 14 × 14 × 20.5 | none |

Pivots are at the bottom centre, apart from the hanging and moving parts, see [pivots](../customization/custom-meshes.md#2-pivots). Collision is simple (boxes), UVs are unique per mesh, and the scale is metric.

The meshes are modular and independent: you can use them in your own scenes without any Voltweave component. The decorative ones (environment kit and props) are plain static meshes.

## Materials

The look of the kit is built on one master material.

| Asset | Purpose |
|---|---|
| `M_VWV_Surface` | The master material for all surfaces: curvature-based edge wear and cavity dirt (computed in the material, no baked maps), world-aligned detail normal, scratches and grunge, a label atlas. Parameters for paint colour, wear and grime. |
| `MI_VWV_Paint_Main`, `Paint_Accent`, `Paint_Blue`, `Paint_Green`, `Paint_Grey`, `Paint_Red`, `Paint_Wall`, `Paint_White` | Paint colours |
| `MI_VWV_Metal_Raw`, `Metal_Dark`, `Copper`, `Rubber`, `Plastic_Dark`, `Plastic_Light`, `Concrete`, `Glass`, `Lens`, `Solar` | Materials of parts |
| `M_VWV_LED`, `MI_VWV_LED` | Emissive LED slots driven by State Feedback (`Color`, `Emissive`) |
| `M_VWV_Screen`, `MI_VWV_Screen` | A dark screen |
| `M_VWV_ScreenLive`, `MI_VWV_ScreenLive` | The live instrument screen: three bars and RUN, FAULT, power lamps (`Bar0`, `Bar1`, `Bar2`, `Run`, `Fault`, `Power`) |
| `M_VWV_Label`, `MI_VWV_Label` | The decal and label atlas (`T_VWV_Labels`) |
| `M_VWV_Wire` | The cable material (`Color`, `Emissive`) |
| `M_VWV_Concrete` | Floor and concrete |

Simple materials of the core component Actors (`M_VWV_Basic` and the `MI_VWV_Blue`, `Dark`, `Green`, `Orange`, `Red`, `Steel`, `Yellow` instances) live in `Materials`.

Textures: `T_VWV_Concrete_BC`, `T_VWV_Concrete_N`, `T_VWV_DetailNormal`, `T_VWV_Grunge`, `T_VWV_Labels`, `T_VWV_Scratches` and `T_VWV_ScreenLive_Text`.

### Repaint a device without editing a material

On any device, in the section **Look** of the Details panel: tick *Override Paint*, choose *Paint Color*, and optionally set *Wear Amount* and *Grime Amount* between 0 and 1. *Paint Slots* names the material slots that receive these settings (default `Paint_Main`).

## Sounds

26 original sound assets under `Audio` (`SFX_...` for events, two music beds and one attenuation asset `ATT_VWV_Device`): alarm, battery low, breaker reset and trip, door motor, fan loop, fuse blow, generator loop, start, stop and sputter, plug in and out, power hum and up, relay, repair, spark, switch on and off, UI confirm and reject, wire cut and hook, an ambient facility bed and a trailer track.

Sound assets are normal Sound Waves. Replace them by assigning your own in a Blueprint child of a device.

## Licensing

Everything in the art kit was created for the plugin: the meshes, the textures and the sounds are original and ship with the plugin under its licence. Roboto, the typeface of this documentation site, is licensed under the Apache License 2.0 and is not part of the plugin. See [Legal](../legal.md).
