# CAD

Printed parts for the Lumirion head and base.

![CAD view from the head-bottom side](../docs/images/cad-scanner-rear.png)

## Parts

| Part | Files | Size (mm) | Volume | What it does |
| --- | --- | --- | --- | --- |
| Head bottom | `head-bottom_revA` | 130 × 80 × 215 | 302 cm³ | Main half of the head. The lidar, motor and electronics bolt into it. |
| Head top | `head-top_revA` | 130 × 64 × 215 | 146 cm³ | Closes the head and leaves the lidar's window open. |
| Base | `base_revA` | Ø166 × 11 | 128 cm³ | Fixed plate. Seats the thrust bearing, bolts to the motor's rotor, mounts to a tripod plate. |

"Top" and "bottom" follow the lidar: the head bottom is the half the Pandar 40P's own base bolts
to. With the scanner standing on its base, the two halves sit side by side.

## Layout

| Folder | What goes in it |
| --- | --- |
| [step/](step/) | Neutral `.step` exports, one per part. Anyone can open these. |
| [stl/](stl/) | Meshes for slicing, in the same orientation as the CAD model. Orient them in your slicer. |
| [source/](source/) | Editable native files. Empty for now — the master is the Fusion assembly `Pandar40P_Rotate`. |
| [drawings/](drawings/) | Dimensioned PDFs for anything machined, drilled, or cut to length. |
| [vendor/](vendor/) | Third-party models used for fit checks (lidar, Pi, Teensy, motor). Keep original licenses. |

## Naming

Use `part-name_revA.ext`, lowercase with hyphens, rev letter bumped on any dimensional change.
Keep the same base name across `step/` and `stl/` so the copies of a part are obviously the same
part.

## Print settings

| Part | Material | Infill |
| --- | --- | --- |
| Head bottom | PETG | 15% |
| Head top | PETG | 15% |
| Base | PETG | 15% |

The longest part is 215 mm. Check it against your bed before slicing.

## Hardware interfaces

Measured from the CAD model. Check them against the parts you buy.

- **Lidar seat:** three 6.3 mm clearance holes with 10.5 mm counterbores in the head bottom (M6
  socket head screws).
- **Base to tripod plate:** four 6.3 mm clearance holes with 10.5 mm counterbores on a 115 mm
  bolt circle (M6).
- **Motor:** the stator bolts to the head bottom through 2.2 mm holes at 9.5 mm and 14 mm radius;
  the rotor bolts to the centre of the base through four short 2.5 mm slots.
- **Thrust bearing:** locates on the 90 mm register in the base.
- **Power switch:** 20 mm round hole in the side of the head bottom.
