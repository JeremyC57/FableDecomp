// CAmbientVolumeVisitor::~CAmbientVolumeVisitor() -- nothing to release: only the store of the base's class table is left
// Leaf: ??1CAmbientVolumeVisitor@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45070, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C45080, slot 1 of the class table 0x012B7BB4, whose slot 0 0x00C44BC0 is CAmbientVolumeVisitor::Visit,
//   and by the unwind code 0x01215345 of CAmbientEmitter::UpdateVolume 0x00C44DC0, which has the visitor as a local. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the store of the own class table is dead before the base destructor, which is expanded, so only the store of the base's table 0x012B4150 is left.
// Thin row of CAmbientEmitter::UpdateVolume 0x00C44DC0, the only user of the class, whose file defines the destructor.
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c4/unattributed_DispatchScaledDamage00c44dc0_00c44dc0.cpp"
