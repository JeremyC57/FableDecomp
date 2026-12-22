// CStreamBuffer::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C26400, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCStreamBuffer@@QAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C135E0, 30 bytes, thiscall `ret 4`.
// Identity: the callee 0x00C26400 is ~CStreamBuffer. No code calls it and no table holds it: it is the pick-any copy that `delete buffer` emits next to its inlined
//   form, and CSoundEventManager::ReleaseBank 0x00C12140, in the same unit of retail, is such a delete. The function comes from the source of that row.
#include "../src/compiled/00/c1/CSoundEventManager_ReleaseTarget_00c12140.cpp"
