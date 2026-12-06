// Adapted from preserved v1.1 r06: receiver height is parameterized; CASE-2 spans the full case height.
module shoe_frame() {
    multmatrix([[1,0,0,0],[0,0,1,shoe_mount_y],[0,1,0,0],[0,0,0,1]]) children();
}
module shoe_raw_plan() {
    union() {
        polygon([[shoe_center_x-shoe_root_width/2,pcb_depth+pcb_side_clearance],
                 [shoe_center_x+shoe_root_width/2,pcb_depth+pcb_side_clearance],
                 [shoe_center_x+shoe_root_width/2,case_back_y],
                 [shoe_center_x+shoe_outer_width/2,shoe_mount_y+shoe_backing],
                 [shoe_center_x-shoe_outer_width/2,shoe_mount_y+shoe_backing],
                 [shoe_center_x-shoe_root_width/2,case_back_y]]);
        translate([shoe_center_x-shoe_outer_width/2,shoe_mount_y])
            rounded_rect(shoe_outer_width,shoe_total_thickness,2);
    }
}
module shoe_blank_plan() {
    // Negative offsets overlap the existing wall. Trim ALL new material at the old inner face,
    // so the nominal 3mm layout backing never consumes the PCB's 0.2mm side clearance.
    intersection() {
        union() {
            shoe_raw_plan();
            intersection() {
                offset(r=-shoe_root_radius) offset(r=shoe_root_radius) union() {
                    translate([-case_margin,-case_margin]) rounded_rect(case_width,case_depth,corner_radius);
                    shoe_raw_plan();
                }
                translate([-case_margin,case_back_y-eps])
                    square([case_width,shoe_back_y-case_back_y+eps]);
            }
        }
        // Restrict to the actual root neighbourhood. This removes zero-area offset
        // residue on the remote case corners without changing any positive-area root.
        translate([shoe_center_x-shoe_root_width/2-shoe_root_radius-1,case_inner_back_y])
            square([shoe_root_width+2*shoe_root_radius+2,shoe_back_y-case_inner_back_y+eps]);
    }
}
module shoe_passage(width,w,h) {
    // One cutter crosses the bottom and top. Flares widen only X at both entrances.
    translate([shoe_center_x,0,w]) linear_extrude(h,convexity=10)
        polygon([[-width/2-shoe_entry_chamfer-eps,shoe_low_z-eps],
                 [width/2+shoe_entry_chamfer+eps,shoe_low_z-eps],
                 [width/2,shoe_low_z+shoe_entry_chamfer],
                 [width/2,shoe_high_z-shoe_entry_chamfer],
                 [width/2+shoe_entry_chamfer+eps,shoe_high_z+eps],
                 [-width/2-shoe_entry_chamfer-eps,shoe_high_z+eps],
                 [-width/2,shoe_high_z-shoe_entry_chamfer],
                 [-width/2,shoe_low_z+shoe_entry_chamfer]]);
}
module shoe_receiver() {
    difference() {
        linear_extrude(shoe_height,convexity=10) shoe_blank_plan();
        shoe_frame() {
            shoe_passage(shoe_slot_width,shoe_backing,shoe_slot_gap);
            shoe_passage(shoe_mouth_width,shoe_slot_outer_w-eps,shoe_lip+2*eps);
        }
    }
}
