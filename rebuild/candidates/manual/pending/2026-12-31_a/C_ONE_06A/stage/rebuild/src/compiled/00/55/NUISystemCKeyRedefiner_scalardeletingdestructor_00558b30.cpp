// NUISystem::CKeyRedefiner::`scalar deleting destructor'(unsigned int flags) -- destroy a key-redefiner control (drop it as the selected redefiner, destroy its list member, then the CClickable base) and free it when bit 0 is set
// Leaf: ??_GCKeyRedefiner@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558B30, length 81 bytes (`ret 4`). Vtable slot 0 of NUISystem::CKeyRedefiner
// (0x0124ADBC, rtti-vtables.tsv); the adjustor thunks 0x00558B10 (vtable 0x0124AD98) and 0x00558B20 (0x0124AD90) jump here.
// Callees: ~_List_base<EGameAction> @ 0x00558AA0 for the member Keys (frees every node, relinks and frees the head), CClickable::~CClickable
// @ 0x0055B760 (stores CClickable's vtables 0x0124BD2C/..08/..00), operator delete @ 0x00BFE9BC.
// Label correction: the manifest calls this a CRedefinerList `vector_deleting_destructor' (propagated); its vtables are
// NUISystem::CKeyRedefiner's. The selected-redefiner global 0x013B8AC8 is the one the landed CKeyRedefiner::CancelSelection
// @ 0x00557BD0 clears.
// Layout: CClickable carries the three vptrs (+0x00, +0x04, +0x18); the list member sits at +0x19c.
// Shape: the derived vtable stores, the body `if (PActiveRedefiner == this) PActiveRedefiner = 0;` (global on the left), the member
// destructor (`lea ecx,[esi+19Ch]`), the base destructor, then the flag-tested delete.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00558540 ??0CKeyRedefiner@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCKeyRedefiner_CKeyRedefiner_00558540.cpp"
