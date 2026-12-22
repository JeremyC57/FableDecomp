// `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight''() -- the inline ~CDynamicObjectHeap<56, 16> on the static heap 0x01437450: its vftable 0x012A20FC,
//   Release() 0x00B48E10, then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AD40, 30 bytes, registered with atexit by the heap's dynamic initializer 0x01224780.
// Identity: Ego_r.pdb + FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight''. VC7.1 emits it as the compiler-local _$E2 of the
//   initializer's translation unit (its _$E1 is 0x01224780); the landed stand-in self ?ClearCachedDefs@@YIXXZ and the catalog's
//   "CTCInventoryItem::ClearCachedDefs" label were made up.
// TU: this function is produced by the translation unit of 0x01224780, included below with no code of its own (the Option S thin-row pattern, as 0x0122AC70).
//   That TU also emits the heap's scalar deleting destructor ??_G (vftable 0x012A20FC slot 0, through VC7.1's ??_E weak-external alias), whose
//   retail address is 0x00B49710 (rebuild/oracles/nohome_copies.tsv).
#include "../src/compiled/01/22/StaticInitialization_InitializeLOCALHEAPCEngineLightingManagerManager_01224780.cpp"
