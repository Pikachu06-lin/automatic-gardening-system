# Enclosure CAD

Parametric enclosure for the Arduino + relay module + buck converter,
written in OpenSCAD (free, open-source, scriptable CAD — https://openscad.org).

## Files

- `enclosure.scad` — parametric source. Edit the dimension variables at the
  top (measure your actual boards first) and re-render.
- `enclosure_base.stl` — pre-rendered base tray, ready to slice and print
  at the default dimensions (130 × 95 × 45mm exterior, sized for a stock
  Arduino Uno + generic 4-channel relay module + small buck converter).
- `enclosure_lid.stl` — pre-rendered snap-fit lid for the same default
  dimensions.

Both STLs were rendered and verified as valid manifold (watertight)
geometry with OpenSCAD's CGAL backend before being included here.

## Re-rendering after editing dimensions

```bash
openscad -o enclosure_base.stl -D 'part="base"' enclosure.scad
openscad -o enclosure_lid.stl  -D 'part="lid"'  enclosure.scad
```

Or open `enclosure.scad` directly in the OpenSCAD GUI, change the `part`
variable at the top of the file, and press F6 (Render) then export.

## Design

- **Base tray**: hollow box with 4 internal standoffs positioned to match a
  stock Arduino Uno's mounting-hole pattern, plus two rows of cable-gland
  holes (sensor leads on the left wall, pump wiring/tubing on the right).
- **Lid**: flat panel with a downward lip sized to friction-fit inside the
  base's top edge (`lip_clearance` controls fit tightness — increase it if
  your printer runs a bit oversized, decrease for a tighter snap).

## Before you print

Measure your actual relay module and buck converter board footprints —
`box_w`/`box_d`/`box_h` and the standoff positions are sized for a stock
Arduino Uno only; the relay/buck converter just float inside the remaining
volume in this version (no dedicated standoffs for them). If you want
mounting posts for those boards too, measure their hole spacing and add
another standoff loop in `base_tray()` following the same pattern used for
`arduino_holes`.

## Gland holes

The 8mm gland holes are sized for basic rubber grommets or hot-glue
strain relief, not threaded cable glands (which typically need 10-13mm and
a bit of extra wall thickness to thread into). If you want threaded glands
for a more weatherproof seal, look up your specific gland's required hole
diameter and thread pitch and adjust `gland_d` and `wall` accordingly.
