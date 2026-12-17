// `dynamic atexit destructor for 'LOCAL_HEAP_CDecal'' -- the inline ~CDynamicObjectHeap<116, 529> on the static heap 0x01427E20: its vftable 0x0129F650,
//   Release() 0x00AF8BC0, then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122ACB0, 30 bytes, registered with atexit by the heap's dynamic initializer 0x01224590.
// Identity: Ego_r.pdb + FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CDecal''. VC7.1 emits it as the compiler-local _$E2 of the
//   initializer's translation unit (its _$E1 is 0x01224590); the landed stand-in self ?ClearCachedDefs@@YIXXZ and the catalog's
//   "CTCInventoryItem::ClearCachedDefs" label were made up.
// TU (P5C_HEAP_2): this function is produced by the translation unit of 0x01224590, included below with no code of its own (the Option S
//   thin-row pattern). That TU also emits the heap's scalar deleting destructor ??_G (vftable 0x0129F650 slot 0, referenced through VC7.1's
//   ??_E weak-external alias), booked at its retail address in rebuild/oracles/nohome_copies.tsv.
#include "../src/compiled/01/22/StaticInitialization_E1constructCDynamicObjectHeap116529at01427E20_01224590.cpp"
