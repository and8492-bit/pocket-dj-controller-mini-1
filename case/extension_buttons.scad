// Common captive plunger for six DTS-63 switches and the frozen PANEL-4 holes.
// Printed orientation: cup opening on bed, flat face upward. All dimensions mm.
button_diameter=7.1;
button_base_diameter=6.8;
button_taper_height=1.2;
button_flange_diameter=9;
button_flange_thickness=0.6;
button_flange_top=button_taper_height+button_flange_thickness;
button_socket_diameter=3.8;
button_socket_depth=1.4;
button_height=5.2;
button_top_chamfer=0.3;
button_stroke_max=0.45; // Cosland 0.25 +0.2/-0.1
button_switch_height=7;
assert(button_flange_diameter>7.4+1 && button_diameter<7.4);
assert(button_socket_diameter>3.5 && min(button_diameter,button_base_diameter)-button_socket_diameter>=2);
assert(button_socket_depth>0 && button_socket_depth<button_flange_top);
assert(button_height>button_flange_top+1.6);
module extension_button_piece(i) {
    if(i==0)
            // Rising taper below the flange avoids an unsupported radial ledge.
            cylinder(d1=button_base_diameter,d2=button_flange_diameter,h=button_taper_height);
    else if(i==1)
            translate([0,0,button_taper_height]) cylinder(d=button_flange_diameter,h=button_flange_thickness);
    else if(i==2)
            translate([0,0,button_flange_top-0.01])
                cylinder(d=button_diameter,h=button_height-button_top_chamfer-button_flange_top+0.01);
    else
            translate([0,0,button_height-button_top_chamfer])
                cylinder(d1=button_diameter,d2=button_diameter-2*button_top_chamfer,h=button_top_chamfer);
}
module extension_button() {
    // One revolved closed profile avoids coincident cylinder/cone export seams.
    rotate_extrude(convexity=10) polygon([
        [button_socket_diameter/2,0], [button_base_diameter/2,0],
        [button_flange_diameter/2,button_taper_height],
        [button_flange_diameter/2,button_flange_top],
        [button_diameter/2,button_flange_top],
        [button_diameter/2,button_height-button_top_chamfer],
        [button_diameter/2-button_top_chamfer,button_height],
        [0,button_height], [0,button_socket_depth],
        [button_socket_diameter/2,button_socket_depth]
    ]);
}
module printable_buttons() { for(i=[0:5]) translate([4.5+(i%3)*14,4.5+floor(i/3)*14,0]) extension_button(); }
