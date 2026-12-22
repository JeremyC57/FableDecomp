// CThingBaseDef::~CThingBaseDef() -- compiler-generated: the component set at +0x39, then a tail jump to ~CParentDefClassBase
// Leaf: ??1CThingBaseDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00454B4C, 19 bytes, thiscall, size-optimised TU; no vtable store.
// Identity: FableWin.pdb ??1CThingBaseDef@@UAE@XZ; the deleting destructors of eight thing defs reach it (0x004592EC .. 0x0045951B) and ~CThingNoiseDef 0x0045C5F6 jumps to it.
// Callees: ~CThingComponentSet 0x00450BA0, ~CParentDefClassBase 0x00430300 (tail).
// Option S thin row: the landed unit 0x0045C5F6 emits this destructor as a pick-any COMDAT; it is included with no code of its own.
#include "../src/compiled/00/45/CThingNoiseDef_CThingNoiseDef_0045c5f6.cpp"
