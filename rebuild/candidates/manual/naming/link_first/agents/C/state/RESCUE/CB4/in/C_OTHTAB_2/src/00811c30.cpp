// NEntityEvents::CEventHitBase::`scalar deleting destructor'(unsigned int) -- this class's vtable, the counted pointer at +8 released (destroy and delete its block at zero, both words cleared), the CEventBase vtable, the flag-tested operator delete
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00811C30, length 86 bytes.
// Callees: the count block's destroy (slot +4, the object at +8 in ecx), operator delete @ 0x00BFE9BC (the block, then the object). Vtables 0x01272344 =
// NEntityEvents::CEventHitBase, 0x0124F2C4 = NEntityEvents::CEventBase (rtti-vtables.tsv). Shape: the inlined CCountedPointer destructor with its two clears
// scheduled after the flag test; the base vtable store before the `je`. Both the pointer release and the virtual destructor are `__forceinline`: left to the
// heuristics the release stays out of line and the deleting destructor shrinks to `call ??1 ; delete`. The chunk label "CEventHitBy" names a derived class; the stored vtable is CEventHitBase's.
// Leaf: ??_GCEventHitBase@NEntityEvents@@UAEPAXI@Z
#include "../src/compiled/00/81/NEntityEventsCEventHitBase_CEventHitBase_00811760.cpp"
