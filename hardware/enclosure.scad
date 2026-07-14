// Automatic Gardening System - Electronics Enclosure
// -----------------------------------------------------
// Parametric weatherproof-ish enclosure for the Arduino + relay module +
// buck converter. Two-part design: a base tray and a snap-fit lid, with
// cable glands for sensor leads (in) and pump wires/tubing (out).
//
// MEASURE YOUR OWN PARTS before printing - the dimensions below are sized
// for a stock Arduino Uno + a generic 4-channel relay module + a small
// buck converter board, but module footprints vary by manufacturer.
//
// Render/export:
//   openscad -o enclosure_base.stl -D 'part="base"' enclosure.scad
//   openscad -o enclosure_lid.stl  -D 'part="lid"'  enclosure.scad
// Or open in the OpenSCAD GUI, use the `part` variable at the top to
// switch between previewing the base and the lid.

part = "base"; // "base" | "lid" | "both" (both = side-by-side preview, not for printing)

// ---------------------------------------------------------------------
// Core dimensions - measure your actual boards and adjust these
// ---------------------------------------------------------------------
wall = 2.4;                 // wall thickness, mm
floor_thickness = 2.4;
lid_thickness = 2.0;

box_w = 130;                // interior-clearance-driven exterior width
box_d = 95;
box_h = 45;

lip_height = 6;             // base wall height that the lid overlaps
lip_clearance = 0.3;        // snap-fit clearance, tune per printer/material

standoff_d = 6;             // mounting standoff diameter
standoff_h = 6;             // stands the Arduino off the floor
screw_hole_d = 2.6;         // for M2.5/#4 self-tapping screws into standoffs

// Arduino Uno mounting hole positions (relative to one corner), standard
// Uno hole pattern in mm
arduino_holes = [
  [14, 2.5],
  [15.5, 50.8],
  [66, 6.35],
  [66, 35.3]
];

// Cable gland holes (sensor leads in, pump wires + tubing out)
gland_d = 8;

// ---------------------------------------------------------------------
// Base tray
// ---------------------------------------------------------------------
module base_tray() {
  difference() {
    union() {
      // outer shell
      cube([box_w, box_d, box_h]);
    }
    // hollow interior, leaving floor + walls
    translate([wall, wall, floor_thickness])
      cube([box_w - 2*wall, box_d - 2*wall, box_h]); // open top
  }

  // Arduino mounting standoffs (positioned near one corner with a margin)
  margin = 10;
  for (p = arduino_holes) {
    translate([margin + p[0], margin + p[1], floor_thickness])
      difference() {
        cylinder(d = standoff_d, h = standoff_h, $fn = 24);
        cylinder(d = screw_hole_d, h = standoff_h + 1, $fn = 24);
      }
  }
}

// Cable gland holes on the side walls (call as a subtraction from base)
module gland_holes() {
  // sensor leads: 3 small holes on the left wall
  for (i = [0:2]) {
    translate([-1, 20 + i*15, box_h/2])
      rotate([0, 90, 0])
        cylinder(d = gland_d, h = wall + 2, $fn = 24);
  }
  // pump wires/tubing: on the right wall
  for (i = [0:2]) {
    translate([box_w - wall - 1, 20 + i*15, box_h/2])
      rotate([0, 90, 0])
        cylinder(d = gland_d, h = wall + 2, $fn = 24);
  }
}

module base_with_glands() {
  difference() {
    base_tray();
    gland_holes();
  }
}

// ---------------------------------------------------------------------
// Lid (snap-fit lip that overlaps the base's top edge)
// ---------------------------------------------------------------------
module lid() {
  difference() {
    union() {
      // flat top panel
      cube([box_w, box_d, lid_thickness]);

      // downward-facing lip that friction-fits inside the base's walls
      translate([wall + lip_clearance, wall + lip_clearance, -lip_height])
        difference() {
          cube([box_w - 2*(wall + lip_clearance), box_d - 2*(wall + lip_clearance), lip_height]);
          translate([wall, wall, -1])
            cube([box_w - 4*(wall + lip_clearance), box_d - 4*(wall + lip_clearance), lip_height + 2]);
        }
    }
  }
}

// ---------------------------------------------------------------------
// Render selection
// ---------------------------------------------------------------------
if (part == "base") {
  base_with_glands();
} else if (part == "lid") {
  lid();
} else if (part == "both") {
  base_with_glands();
  translate([box_w + 20, 0, 0]) lid();
}
