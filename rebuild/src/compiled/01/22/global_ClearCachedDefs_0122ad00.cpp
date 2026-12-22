// `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__LightElementLink''() -- the inline ~CDynamicObjectHeap<12, 16> on the static heap 0x01436ED0: its vftable 0x012A20E4,
//   Release() 0x00B48C70, then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AD00, 30 bytes, registered with atexit by the heap's dynamic initializer 0x012246E0.
// Identity: Ego_r.pdb + FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__LightElementLink''. VC7.1 emits it as the compiler-local _$E2 of the
//   initializer's translation unit (its _$E1 is 0x012246E0); the landed stand-in self ?ClearCachedDefs@@YIXXZ and the catalog's
//   "CTCInventoryItem::ClearCachedDefs" label were made up.
// TU: this function is produced by the translation unit of 0x012246E0, included below with no code of its own (the Option S thin-row pattern, as 0x0122AC70).
//   That TU also emits the heap's scalar deleting destructor ??_G (vftable 0x012A20E4 slot 0, through VC7.1's ??_E weak-external alias), whose
//   retail address is 0x00B496B0 (rebuild/oracles/nohome_copies.tsv).
#include "../src/compiled/01/22/StaticInitialization_InitializeLOCALHEAPCEngineLightingManagerLightEl_012246e0.cpp"
