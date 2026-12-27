// CDriverGroup::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C1E850, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCDriverGroup@@QAEPAXI@Z
// Naming (NE3, 2026-12-22): was the generated link-only stand-in ScalarDeletingDestructor_00c0ef10.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EF10, 30 bytes, thiscall `ret 4`.
// Identity: the callee 0x00C1E850 is ~CDriverGroup. No code calls it and no table holds it: it is the pick-any copy that `delete group` emits next to its inlined
//   form, and CStreamSoundBank::DeleteGroup 0x00C0EB20, in the same unit of retail, is such a delete. The function comes from the source of that row.
#include "../src/compiled/00/c0/CTCMapwho_OnDie_00c0eb20.cpp"
