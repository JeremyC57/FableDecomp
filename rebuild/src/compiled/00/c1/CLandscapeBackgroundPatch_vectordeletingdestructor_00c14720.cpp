// CStreamLoadQueue::`scalar deleting destructor' -- calls the destructor 0x00C14700 and frees the queue when bit 0 of the flags is set
// Leaf: ??_GCStreamLoadQueue@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C14720, 30 bytes. Nothing in Fable.exe refers to it: ~CSoundEventManager 0x00C13470 has the delete expanded.
// Identity: it calls 0x00C14700, the destructor of the queue with the class table 0x012B401C, and then operator delete. The class has no virtual destructor.
//   VC7.1 writes the function in every file that deletes such an object.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z, a label of a family of like functions.
// Thin row: the function stands in the file of ~CSoundEventManager 0x00C13470, which deletes the queue; the compiler writes it there.
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CSoundEventManager_CSoundEventManager_00c13470.cpp"
