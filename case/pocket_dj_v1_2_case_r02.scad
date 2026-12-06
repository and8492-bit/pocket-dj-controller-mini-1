// Pocket DJ mini v1.2 CASE-2 / USB-2. Units mm, origin main PCB front-left, Y toward rear.
// The main PCB and panel CAD are in ../hardware/main/ and ../hardware/panel/.
/* [Display] */
part = "assembly"; // [assembly,base,button,buttons,exploded,insertion,usb_detail,fastener_detail]
// ケースを表示（組立・分解・断面の確認用。印刷用baseには影響しません）
show_case = true;
show_knobs = true;
show_panel = true;
// 保存済みPANEL-4のシルクを表示
show_panel_silk = true;
show_buttons = true;
insertion_progress = 0.6; // [0:0.01:1]
/* [Case] */
wall = 2.5;
pcb_side_clearance = 0.2;
floor_thickness = 2;
under_board_gap = 3;
corner_radius = 2.5;
/* [Fastening] */
counterbore_diameter = 6.6;
counterbore_depth = 3.1;
bottom_screw_length = 6;
top_screw_length = 6;
spacer_length = 8;
/* [USB] */
screen_thickness = 0.6;
screen_opening_width = 9.2;
// USB shell stays 3.2mm high. Add 0.2mm above and below without moving its centre.
screen_opening_height = 3.6;
// Internal connector pocket; separate from the PCB-edge assembly relief below.
usb_pocket_width = 10.2;
usb_pocket_height = 4.4;
// User measured the minimum setback AFTER full insertion, not plug total length.
cable_setback = 1.1;
/* [Measured underside and assembly] */
solder_projection = 2.5;
insertion_angle = 8;
insertion_left_shift = 0.5;
/* [Hidden] */
include <geometry.scad>
include <extension_buttons.scad>
include <assets/panel-silkscreen.scad>
$fn=128;
eps=0.01;
pcb_width=100; pcb_depth=70; pcb_thickness=1.6;
case_margin=wall+pcb_side_clearance;
case_width=pcb_width+2*case_margin; case_depth=pcb_depth+2*case_margin;
pcb_z=floor_thickness+under_board_gap; pcb_top_z=pcb_z+pcb_thickness;
panel_z=pcb_top_z+spacer_length; case_height=panel_z+pcb_thickness;
bottom_screw_engagement=bottom_screw_length-(pcb_top_z-counterbore_depth);
top_screw_engagement=top_screw_length-pcb_thickness;
screw_tip_gap=spacer_length-bottom_screw_engagement-top_screw_engagement;
right_outer=pcb_width+case_margin; right_inner=pcb_width+pcb_side_clearance;
screen_inner=right_outer-screen_thickness;
usb_y=70-36.767; usb_face=cad_usb_bounds[0][1];
usb_shell_width=cad_usb_bounds[1][1]-cad_usb_bounds[1][0];
usb_shell_length=cad_usb_bounds[0][1]-cad_usb_bounds[0][0];
mcu_bottom=pcb_top_z+0.2; mcu_pcb_top=mcu_bottom+1.6;
mcu_top=mcu_bottom+3.2; usb_shell_height=3.2;
// Mid-mount USB front extends to the module underside; neither PCB is moved.
usb_bottom=mcu_top-usb_shell_height; usb_center=(usb_bottom+mcu_top)/2;
usb_z0=usb_center-usb_pocket_height/2; usb_z1=usb_center+usb_pocket_height/2;
board_z0=pcb_top_z-0.4; board_z1=board_z0+2.7;
usb_window_z0=usb_center-screen_opening_height/2; usb_window_z1=usb_center+screen_opening_height/2;
button_bottom=pcb_top_z+button_switch_height-button_socket_depth;
// Keep the outer flange height independent of the blind hole's depth.
button_up_play=panel_z-(button_bottom+button_flange_top);
button_refs=["SW1","SW2","SW3","SW4","SW5","SW6"];
mounts=[for(v=cad_mounts) if(v[0]!="H5") [v[1],v[2]]];
h5=[for(v=cad_mounts) if(v[0]=="H5") [v[1],v[2]]][0];
function pos(ref)=[for(v=cad_components) if(v[0]==ref) [v[1],v[2]]][0];
// Keep the r06 rail section; now span the whole case height as requested.
shoe_height=case_height; shoe_reference_z=shoe_height/2;
shoe_center_x=50; shoe_outer_width=32; shoe_root_width=46;
shoe_root_radius=3; shoe_backing=3; shoe_rear_offset=-3;
shoe_slot_width=19.1; shoe_slot_gap=2.2; shoe_mouth_width=12.4; shoe_lip=2.9;
shoe_entry_chamfer=0.5; shoe_low_z=0; shoe_high_z=shoe_height;
case_back_y=pcb_depth+case_margin; case_inner_back_y=pcb_depth+pcb_side_clearance;
shoe_mount_y=case_back_y+shoe_rear_offset;
shoe_slot_outer_w=shoe_backing+shoe_slot_gap;
shoe_total_thickness=shoe_slot_outer_w+shoe_lip;
shoe_back_y=shoe_mount_y+shoe_total_thickness;
include <shoe_receiver.scad>

assert(wall>=1.6 && floor_thickness>=1.6 && under_board_gap>0);
assert(screen_thickness>0 && screen_thickness<wall);
assert(counterbore_depth>2.5 && pcb_z-counterbore_depth>=1.5);
assert(bottom_screw_engagement>0 && top_screw_engagement>0 && screw_tip_gap>0);
echo(body_mm=[case_width,case_depth,case_height],overall_mm=[case_width,shoe_back_y+case_margin,case_height],
     main_z=[pcb_z,pcb_top_z],panel_z=[panel_z,case_height],screen_x=[screen_inner,right_outer],
     usb_window_mm=[screen_opening_width,usb_window_z1-usb_window_z0,0.3],usb_window_z=[usb_window_z0,usb_window_z1],
     usb_pocket_mm=[usb_pocket_width,usb_pocket_height],usb_pocket_z=[usb_z0,usb_z1],
     shoe_height_mm=shoe_height,button_top_z=button_bottom+button_height,button_up_play_mm=button_up_play,
     screen_board_gap_mm=screen_inner-101.81,cable_front_gap_mm=usb_face+cable_setback-right_outer,
     counterbore_roof_mm=pcb_z-counterbore_depth,screw_tip_gap_mm=screw_tip_gap,
     bottom_screw_length_mm=bottom_screw_length,top_screw_length_mm=top_screw_length,
     screw_engagement_mm=[bottom_screw_engagement,top_screw_engagement]);

module rounded_rect(w,d,r) { offset(r=r) translate([r,r]) square([w-2*r,d-2*r]); }
module hex_prism(af,h) { rotate([0,0,30]) cylinder(d=af/cos(30),h=h,$fn=6); }
module outer() { translate([-case_margin,-case_margin,0]) linear_extrude(case_height) rounded_rect(case_width,case_depth,corner_radius); }
module wall_profile(w,z0,z1) { translate([usb_y-w/2,z0]) rounded_rect(w,z1-z0,0.3); }
module usb_void() {
    union() {
        // Close-fitting connector pocket; retain clearance for the protruding module PCB.
        translate([right_inner-eps,0,0]) multmatrix([[0,0,1,0],[1,0,0,0],[0,1,0,0],[0,0,0,1]])
            linear_extrude(screen_inner-right_inner+eps)
                union() { wall_profile(usb_pocket_width,usb_z0,usb_z1); wall_profile(18.8,board_z0,board_z1); }
        // One connector-sized external contour; no upper/lower board windows.
        translate([screen_inner-eps,0,0]) multmatrix([[0,0,1,0],[1,0,0,0],[0,1,0,0],[0,0,0,1]])
            linear_extrude(screen_thickness+2*eps) wall_profile(screen_opening_width,usb_window_z0,usb_window_z1);
    }
}
module shell() {
    difference() {
        outer();
        translate([-pcb_side_clearance,-pcb_side_clearance,floor_thickness])
            cube([100+2*pcb_side_clearance,70+2*pcb_side_clearance,case_height]);
        usb_void();
    }
}
module case_base() {
    difference() {
        union() {
            shell(); shoe_receiver();
            for(p=mounts) {
                translate([p[0],p[1],floor_thickness-eps]) cylinder(d=9,h=4.3-floor_thickness+eps);
                translate([p[0],p[1],4.3-eps]) cylinder(d=7,h=pcb_z-4.3+eps);
            }
        }
        for(p=mounts) {
            translate([p[0],p[1],-eps]) cylinder(d=3.4,h=pcb_z+2*eps);
            translate([p[0],p[1],-eps]) cylinder(d=counterbore_diameter,h=counterbore_depth+eps);
        }
    }
}
module collision_case() {
    difference() { case_base();
        // Exclude only intentional PCB seating contact, including sweep sagitta padding.
        for(p=mounts) translate([p[0],p[1],pcb_z-0.01]) cylinder(d=7.04,h=0.02);
    }
}
module board(index=0,trim=0) {
    difference() {
        linear_extrude(1.6-2*trim) polygon(cad_outlines[index]);
        for(h=cad_holes[index]) translate([0,0,-eps]) linear_extrude(1.6+2*eps) polygon(h);
    }
}
module main_board(trim=0) { translate([0,0,pcb_z+trim]) board(0,trim); }
module panel(trim=0) { translate([0,0,panel_z+trim]) board(1,trim); }
// Thin raised black reference avoids z-fighting. Not used by manufacturing exports.
module panel_silkscreen() {translate([0,0,case_height+.005])linear_extrude(.02,convexity=10)saved_panel_silk_2d();}
module display_panel() {color([.96,.95,.91])panel();if(show_panel_silk)color([.04,.04,.04])panel_silkscreen();}
module mcu_board(solid=true) { difference(){
    translate([68.79,usb_y-8.89,mcu_bottom]) cube([33.02,17.78,1.6]);
    // Display only: remove the simplified PCB box from the connector mouth.
    if(!solid) translate([usb_face-2.01,usb_y-(usb_shell_width-.9)/2,usb_center-.8])cube([2.11,usb_shell_width-.9,1.6]);
} }
module usb_shell(solid=true) { difference() {
    translate([cad_usb_bounds[0][0],usb_y-usb_shell_width/2,usb_bottom]) cube([usb_shell_length,usb_shell_width,usb_shell_height]);
    if(!solid) translate([usb_face-2,usb_y-(usb_shell_width-.9)/2,usb_center-.8]) cube([2.1,usb_shell_width-.9,1.6]);
} }
// Display-only dark interior, fully inside the conservative connector envelope.
module usb_insulator() {translate([usb_face-1.99,usb_y-4,usb_center-.65])cube([.02,8,1.3]);}
module mcu_chips() {
    translate([82.8,usb_y-2.5,mcu_pcb_top]) cube([5,5,0.9]);
    translate([71.3,usb_y-2,mcu_pcb_top]) cube([4,4,1.4]);
}
module underside() {
    for(p=cad_leads) translate([p[2],p[3],pcb_z-solder_projection]) cylinder(d=p[4],h=solder_projection);
    p=pos("R1"); translate([p[0]-3.2,p[1]-1.6,pcb_z-0.8]) cube([6.4,3.2,0.8]);
}
module h5_hardware() {
    translate([h5[0],h5[1],pcb_z-2.5]) difference() { cylinder(d=3.2,h=2.5); cylinder(d=1.7,h=2.5); }
    translate([h5[0],h5[1],pcb_z-1.2]) cylinder(d=1.6,h=mcu_pcb_top-pcb_z+1.2);
    translate([h5[0],h5[1],pcb_top_z]) difference() { cylinder(d=3.2,h=0.2); cylinder(d=1.7,h=0.2); }
    translate([h5[0],h5[1],mcu_pcb_top]) cylinder(d=3.2,h=1.3);
}
module spacers() { for(p=mounts) translate([p[0],p[1],pcb_top_z]) difference() {
    hex_prism(5.5,spacer_length); translate([0,0,-eps]) cylinder(d=3,h=spacer_length+2*eps); } }
module screws(trim=0) { for(p=mounts) {
    translate([p[0],p[1],counterbore_depth-2.5]) cylinder(d=6,h=2.5-trim);
    translate([p[0],p[1],counterbore_depth]) cylinder(d=3,h=bottom_screw_length);
    translate([p[0],p[1],case_height-top_screw_length]) cylinder(d=3,h=top_screw_length);
    translate([p[0],p[1],case_height]) cylinder(d=6,h=2.5);
} }
module controls(switch_stems=true) {
    for(ref=["ENC1","ENC3"]) let(p=pos(ref)) {
        translate([p[0]-7,p[1]-6.6,pcb_top_z]) cube([14,13.2,6.5]);
        translate([p[0],p[1],pcb_top_z+6.5]) cylinder(d=6,h=14.5);
    }
    p=pos("ENC2"); translate([p[0]-6.2,p[1]-6.6,pcb_top_z]) cube([12.4,13.2,7]);
    translate([p[0],p[1],pcb_top_z+7]) cylinder(d=6,h=13.5);
    for(ref=["SW1","SW2","SW3","SW4","SW5","SW6"]) let(p=pos(ref)) {
        translate([p[0]-3.1,p[1]-3.1,pcb_top_z]) cube([6.2,6.2,3.5]);
        if(switch_stems) translate([p[0],p[1],pcb_top_z+3.5]) cylinder(d=3.5,h=3.5);
    }
    q=pos("RV1"); translate([q[0]-22.5,q[1]-3.75,pcb_top_z]) cube([45,7.5,7]);
    translate([q[0]-2.4,q[1]-0.85,pcb_top_z+7]) cube([4.8,1.7,10]);
}
module knobs() { for(ref=["ENC1","ENC3"]) let(p=pos(ref)) translate([p[0],p[1],pcb_top_z+11]) cylinder(d=32,h=12); }
module button_pose(i,press=0) {p=pos(button_refs[i]);translate([p[0],p[1],button_bottom-press])children();}
module placed_button(i,press=0) {button_pose(i,press)extension_button();}
module placed_buttons(press=0) {for(i=[0:5])color(i<2?[.15,.16,.17]:i==2||i==4?[1,.4,.06]:[.13,.65,.35])placed_button(i,press);}
module button_sweep(i) {for(piece=[0:3])hull(){
    button_pose(i,-button_up_play)extension_button_piece(piece);
    button_pose(i,button_stroke_max)extension_button_piece(piece);
}}
module button_static_parts() {case_base();main_board();panel(0.001);controls(false);mcu_board();usb_shell();mcu_chips();spacers();screws();h5_hardware();}
module moving_switch_stems(press=0) {for(ref=button_refs)let(p=pos(ref))translate([p[0],p[1],pcb_top_z+3.5])cylinder(d=3.5,h=3.5-max(0,press)-0.001);}
module check_button_switches() {for(p=[-button_up_play,0,.15,.25,.45])intersection(){placed_buttons(p);moving_switch_stems(p);}}
module cable() {
    translate([usb_face-6.5,usb_y-4.2,usb_center-1.2]) cube([6.5+cable_setback,8.4,2.4]);
    translate([usb_face+cable_setback,usb_y-6,usb_center-3.4]) cube([14,12,6.8]);
}
module references(with_panel=true) {
    color([.12,.42,.34]) main_board();
    color([.82,.88,.79]) mcu_board(false); color([.55,.58,.61]) { usb_shell(false); mcu_chips(); controls(); underside(); }
    color([.08,.10,.12])usb_insulator();
    color([.72,.74,.77]) { spacers(); screws(); h5_hardware(); }
    if(with_panel && show_panel) display_panel();
    if(show_buttons)placed_buttons();
    if(show_knobs) color([.12,.15,.17]) knobs();
}
module fixed_references() { main_board(0.001); panel(0.001); mcu_board(); usb_shell(); mcu_chips(); controls(); underside(); h5_hardware(); spacers(); screws(0.001); }

// Conservative boxes for continuous assembly sweeps; knobs and panel are fitted later.
insertion_boxes=concat([
    [0,0,pcb_z,100,70,1.6], [68.79,usb_y-8.89,mcu_bottom,33.02,17.78,1.6],
    [cad_usb_bounds[0][0],usb_y-usb_shell_width/2,usb_bottom,usb_shell_length,usb_shell_width,usb_shell_height],
    [82.8,usb_y-2.5,mcu_pcb_top,5,5,0.9], [71.3,usb_y-2,mcu_pcb_top,4,4,1.4],
    [h5[0]-1.6,h5[1]-1.6,pcb_z-2.5,3.2,3.2,2.5],
    [h5[0]-1.6,h5[1]-1.6,mcu_pcb_top,3.2,3.2,1.3]
], [for(p=cad_leads) [p[2]-p[4]/2,p[3]-p[4]/2,pcb_z-solder_projection,p[4],p[4],solder_projection]],
   [let(p=pos("R1")) [p[0]-3.2,p[1]-1.6,pcb_z-0.8,6.4,3.2,0.8]],
   [for(ref=["ENC1","ENC3"]) let(p=pos(ref)) [p[0]-7,p[1]-6.6,pcb_top_z,14,13.2,6.5]],
   [for(ref=["ENC1","ENC3"]) let(p=pos(ref)) [p[0]-3,p[1]-3,pcb_top_z+6.5,6,6,14.5]],
   [let(p=pos("ENC2")) [p[0]-6.2,p[1]-6.6,pcb_top_z,12.4,13.2,7],
    let(p=pos("ENC2")) [p[0]-3,p[1]-3,pcb_top_z+7,6,6,13.5]],
   [for(ref=["SW1","SW2","SW3","SW4","SW5","SW6"]) let(p=pos(ref)) [p[0]-3.1,p[1]-3.1,pcb_top_z,6.2,6.2,7]],
   [let(p=pos("RV1")) [p[0]-22.5,p[1]-3.75,pcb_top_z,45,7.5,7],
    let(p=pos("RV1")) [p[0]-2.4,p[1]-0.85,pcb_top_z+7,4.8,1.7,10]]);
function pose(s)=s<1/3 ? [insertion_angle,2.5,20*(1-3*s)] :
    s<2/3 ? [insertion_angle,2.5+(insertion_left_shift-2.5)*(3*s-1),0] :
    [insertion_angle*(3-3*s),insertion_left_shift*(3-3*s),0];
module insertion_pose(s) { v=pose(s); translate([100-v[1],0,pcb_z+v[2]]) rotate([0,v[0],0]) translate([-100,0,-pcb_z]) children(); }
module box(b,pad=0) { translate([b[0]-pad,b[1]-pad,b[2]-pad]) cube([b[3]+2*pad,b[4]+2*pad,b[5]+2*pad]); }
module insertion_sweep() {
    n=80; r=140; pad=r*(1-cos(insertion_angle/(2*n)))+0.00001;
    for(b=insertion_boxes) {
        hull() { insertion_pose(0) box(b); insertion_pose(1/3) box(b); }
        hull() { insertion_pose(1/3) box(b); insertion_pose(2/3) box(b); }
        for(i=[0:n-1]) hull() {
            insertion_pose(2/3+i/(3*n)) box(b,pad);
            insertion_pose(2/3+(i+1)/(3*n)) box(b,pad);
        }
    }
    echo(sweep_sub_arcs=n,sweep_sagitta_padding_mm=pad,sweep_boxes=len(insertion_boxes));
}
module shoe_foot(z=0) { translate([50-9.3,case_back_y+0.38,shoe_reference_z-9.3+z]) cube([18.6,1.8,18.6]); }
module shoe_neck(z=0) { translate([50,shoe_mount_y+shoe_slot_outer_w-eps,shoe_reference_z+z]) rotate([-90,0,0]) cylinder(d=6.4,h=8.3); }
module shoe_sweep() { hull(){shoe_foot(-25);shoe_foot(25);} hull(){shoe_neck(-25);shoe_neck(25);} }
module expected_screen() {difference(){
    translate([screen_inner+eps,usb_y-9.3,usb_z0+eps])cube([screen_thickness-2*eps,18.6,usb_z1-usb_z0-2*eps]);
    translate([screen_inner,usb_y-screen_opening_width/2-eps,usb_window_z0-eps])cube([screen_thickness,screen_opening_width+2*eps,usb_window_z1-usb_window_z0+2*eps]);
}}
module usb_crop() { intersection(){children();translate([92,usb_y-12,3])cube([28,24,12]);} }
module fastener_crop() { intersection(){children();translate([0,3.95,0])cube([10,.1,20]);} }

if(part=="base") case_base();
else if(part=="button") extension_button();
else if(part=="buttons") printable_buttons();
else if(part=="check_fixed") intersection(){collision_case();fixed_references();}
else if(part=="check_cable") intersection(){case_base();cable();}
else if(part=="check_insertion") intersection(){collision_case();insertion_sweep();}
else if(part=="check_shoe") intersection(){case_base();shoe_sweep();}
else if(part=="check_screen_solid") difference(){expected_screen();case_base();}
else if(part=="check_screen_open") intersection(){case_base();translate([screen_inner-eps,usb_y-4.3,usb_window_z0+.2])cube([screen_thickness+2*eps,8.6,usb_window_z1-usb_window_z0-.4]);}
else if(part=="check_buttons_static") intersection(){button_static_parts();union()for(i=[0:5])button_sweep(i);}
else if(part=="check_buttons_switches") check_button_switches();
else if(part=="check_buttons_separation") union()for(i=[0:4])for(j=[i+1:5])intersection(){button_sweep(i);button_sweep(j);}
else if(part=="check_button_retention_positive") intersection(){panel();placed_buttons(-button_up_play-.2);}
else if(part=="check_counterbore") intersection(){case_base();for(p=mounts)translate([p[0],p[1],eps])cylinder(d=6.58,h=counterbore_depth-2*eps);}
else if(part=="check_web") difference(){for(p=mounts)translate([p[0],p[1],counterbore_depth+eps])difference(){cylinder(d=6.5,h=pcb_z-counterbore_depth-2*eps);translate([0,0,-eps])cylinder(d=3.5,h=3);}case_base();}
else if(part=="ref_main") main_board();
else if(part=="ref_panel") panel();
else if(part=="ref_silk") panel_silkscreen();
else if(part=="ref_mcu") mcu_board(false);
else if(part=="ref_metal") {usb_shell(false);mcu_chips();controls();underside();spacers();screws();h5_hardware();}
else if(part=="ref_knobs") knobs();
else if(part=="ref_buttons_load") {placed_button(0);placed_button(1);}
else if(part=="ref_buttons_cue") {placed_button(2);placed_button(4);}
else if(part=="ref_buttons_play") {placed_button(3);placed_button(5);}
else if(part=="ref_usb_case") usb_crop()case_base();
else if(part=="ref_usb_main") usb_crop(){main_board();mcu_board(false);}
else if(part=="ref_usb_metal") usb_crop()usb_shell(false);
else if(part=="ref_usb_dark" || part=="ref_dark") usb_insulator();
else if(part=="usb_detail") { if(show_case)color([.86,.87,.90])usb_crop()case_base();usb_crop()references(false);color([.1,.12,.14])usb_crop()cable(); }
else if(part=="fastener_detail") {if(show_case)color([.86,.87,.90])fastener_crop()case_base();fastener_crop()references();}
else if(part=="insertion") {if(show_case)color([.86,.87,.90])case_base();insertion_pose(insertion_progress){color([.1,.42,.34])main_board();color([.6,.64,.66]){mcu_board();usb_shell();controls();underside();}}}
else if(part=="exploded") {if(show_case)color([.86,.87,.90])case_base();translate([0,0,8])references(false);translate([0,0,30])display_panel();}
else { if(show_case)color([.86,.87,.90])case_base();references(); }
