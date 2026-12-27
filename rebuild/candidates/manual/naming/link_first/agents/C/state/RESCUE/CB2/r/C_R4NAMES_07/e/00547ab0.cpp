// NUISystem::CSwappingStateComponent::`scalar deleting destructor'(unsigned int) -- destructor inlined: the three vtables, the SwappingStates vector's storage freed, then the CChangingStateComponent base destructor; frees `this` when bit 0 of the flags is set
// Leaf: ??_GCSwappingStateComponent
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00547AB0, length 71 bytes.
// Callees: free @ 0x00BFEA14 (the vector storage), NUISystem::CChangingStateComponent::~CChangingStateComponent()
//          @ 0x0052CCF0, operator delete @ 0x00BFE9BC.
// Vtables 0x012485AC / 0x01248584 / 0x0124857C = NUISystem::CSwappingStateComponent (rtti-vtables.tsv;
// this body is slot 0 of the primary one). Layout: PDB CSwappingStateComponent members 0x30 lower in
// the shipped build (CChangingStateComponent ends at +0x15c there, see the landed 0x00540DF0):
// SwappingStates (12-byte retail vector<pair<unsigned long,float> >) +0x15c, LastSwapTime +0x168,
// Seed +0x16c.
// Shape: `??_G` with the destructor inlined (`__forceinline virtual ~CSwappingStateComponent`); the
// vtable stores come first, the vector member's inline destructor frees its block under a null test,
// the base destructor runs out of line. The `new` factory (inline constructor) pulls the vtable and
// the deleting destructor into the TU.
#include "../src/compiled/00/54/NUISystemCSwappingStateComponent_CSwappingStateComponent_005474c0.cpp"
