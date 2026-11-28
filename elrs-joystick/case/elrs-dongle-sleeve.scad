// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 BlindingBright
//
// One-piece slip-over sleeve for the ELRS joystick dongle
// (ESP32-C3 or ESP32-S3 SuperMini with an EP2 receiver on the back).
//
// The sleeve slides on from the USB end. The far end is closed and rounded.
// The PCB rides in a slot along both sides, with small crush ribs for a snug fit,
// and the USB-C connector stays exposed at the open end.
//
// Print standing on the open end (flat face down). No supports needed.
//
// Axes: X = board width, Y = board length (Y=0 is the open/USB end), Z = height.
// Z=0 is the inside of the front wall (the side with the chip and USB-C).

/* [Board] */
board_w      = 18.0;   // SuperMini PCB width
board_l      = 22.6;   // SuperMini PCB length (excluding the USB-C overhang)
pcb_t        = 1.0;    // PCB thickness

/* [Clearances] */
side_clear   = 0.25;   // per side, between PCB edge and slot wall
end_clear    = 0.4;    // between PCB far end and the closed end
slot_extra   = 0.4;    // extra slot height above PCB thickness

/* [Component heights] */
front_h      = 3.6;    // front side: USB-C connector (~3.2 mm) + margin
back_h       = 5.2;    // back side: EP2 in heat shrink + wires (from photos)
front_ledge  = 0.8;    // ledge under each PCB edge on the front side

/* [Shell] */
wall         = 1.2;    // side walls (3 perimeters at 0.4 mm)
front_wall   = 1.0;    // thinner front wall so the LED glows through
back_wall    = 1.2;
end_wall     = 1.2;
corner_r     = 2.2;    // outer corner radius

/* [Grip] */
rib_r        = 0.35;   // crush rib radius
rib_depth    = 0.2;    // how far ribs reach into the slot
rib_len      = 14;     // rib length along the board

/* [Options] */
lanyard      = false;  // hole through the closed end for a lanyard/keyring
lanyard_d    = 2.2;

$fn = 48;

// ---------- derived ----------
slot_w   = board_w + 2 * side_clear;
slot_h   = pcb_t + slot_extra;
in_w     = slot_w;
in_h     = front_h + slot_h + back_h;
in_l     = board_l + end_clear;

out_w    = in_w + 2 * wall;
out_h    = in_h + front_wall + back_wall;
out_l    = in_l + end_wall;

slot_z0  = front_h;               // bottom of PCB slot
slot_z1  = front_h + slot_h;      // top of PCB slot

module rounded_body(w, h, l, r) {
  // Square open end at Y=0, rounded closed end at Y=l
  hull() {
    for (x = [r, w - r], z = [r, h - r]) {
      translate([x, 0, z]) rotate([-90, 0, 0]) cylinder(r = r, h = l - r);
      translate([x, l - r, z]) sphere(r = r);
    }
  }
}

module cavity() {
  // Front cavity (narrower, leaves ledges under the PCB edges)
  translate([front_ledge, -1, 0])
    cube([in_w - 2 * front_ledge, in_l + 1, front_h + 0.01]);
  // PCB slot (full width)
  translate([0, -1, slot_z0])
    cube([in_w, in_l + 1, slot_h]);
  // Back cavity (full width, for EP2 and wires)
  translate([0, -1, slot_z1 - 0.01])
    cube([in_w, in_l + 1, back_h + 0.01]);
  // Lead-in chamfer at the open end
  translate([in_w / 2, 0, in_h / 2])
    rotate([90, 0, 0])
      linear_extrude(height = 1, scale = 1.08, center = true)
        square([in_w, in_h], center = true);
}

module crush_ribs() {
  // Half-round ribs on both slot walls, pressing lightly on the PCB edges
  for (x = [rib_r - rib_depth, in_w - rib_r + rib_depth])
    translate([x, (in_l - rib_len) / 2, slot_z0 + slot_h / 2])
      rotate([-90, 0, 0]) cylinder(r = rib_r, h = rib_len, $fn = 16);
}

module sleeve() {
  difference() {
    rounded_body(out_w, out_h, out_l, corner_r);
    translate([wall, 0, front_wall]) difference() {
      cavity();
      crush_ribs();
    }
    if (lanyard)
      translate([out_w / 2, out_l - corner_r, -1]) cylinder(d = lanyard_d, h = out_h + 2);
  }
}

// Print orientation: open end down
rotate([90, 0, 0]) sleeve();

echo(str("Outer size: ", out_w, " x ", out_h, " x ", out_l, " mm (W x H x L)"));
