// Standalone export: single common button or six separate buttons on one bed.
part="single"; // [single,six]
$fn=128;
include <extension_buttons.scad>
if(part=="six") printable_buttons(); else extension_button();
