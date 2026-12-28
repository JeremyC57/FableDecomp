// NUISystem::CSlider::`vector deleting destructor'(unsigned int) adjustor thunk -- this-0x18 (the CActionParam subobject at +0x18; `sub ecx,18h ; jmp ??_G`)
// Leaf: ??_ECSlider@NUISystem@@WBI@AEPAXI@Z
// Flags: /Gr
// Retail 0x0054C150, 8 bytes: the VC7.1 adjustor thunk in slot 0 of CSlider's CActionParam vtable 0x01248CD8 (+0x18); it moves
// `this` back to the full object and jumps to the deleting destructor ??_G 0x0054C1B0 (slot 0 of the primary vtable 0x01248D04).
// Callees: ??_GCSlider@NUISystem@@UAEPAXI@Z 0x0054C1B0.
// The compiler writes this function in the file of ~CSlider 0x0054B360, which is included here and adds nothing of its own to this row.
#include "../src/compiled/00/54/NUISystemCSlider_CSlider_0054b360.cpp"
