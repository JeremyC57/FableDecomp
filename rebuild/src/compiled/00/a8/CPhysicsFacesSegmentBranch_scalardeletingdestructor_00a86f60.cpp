// CPhysicsFacesSegmentBranch::`scalar deleting destructor'(unsigned int flags) -- runs the expanded destructor (deletes both children, restores the
//   interface vtable) and frees the object when bit 0 of the flags is set; returns this
// Leaf: ??_GCPhysicsFacesSegmentBranch@@MAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A86F60, 79 bytes, `ret 4`; vftable 0x0129DE88 slot 3. Callee: operator delete 0x00BFE9BC.
// Identity: Ego_r.pdb 0x00C0A140 / FableWin.pdb 0x033E3F50 ??_ECPhysicsFacesSegmentBranch@@MAEPAXI@Z, Ego_d ??_GCPhysicsFacesSegmentBranch@@MAEPAXI@Z
//   (protected, as the protected virtual destructor). Was ??_GCPhysicsFacesSegmentBranch@@UAEPAXI@Z on a row-local model with a `new` factory.
// TU: Option S thin row (pass 34 r01): VC7.1 emits it as a pick-any COMDAT beside the vftable in the unit of owner 0x00A85FF0, whose Branch ctor
//   stores the vptr and whose out-of-line destructor it expands; included below with no code of its own.
#include "../src/compiled/00/a8/CPhysicsFacesSegmentBranch_CPhysicsFacesSegmentBranch_00a85ff0.cpp"
