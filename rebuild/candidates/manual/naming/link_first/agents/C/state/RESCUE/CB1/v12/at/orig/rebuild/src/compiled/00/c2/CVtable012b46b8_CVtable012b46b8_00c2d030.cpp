// CEventContainer::~CEventContainer() -- own vtable 0x012B46B8, the PKCTRRedblackTree member (+0x8) out of line, then the list base
// Leaf: ??1CEventContainer@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D030.
// Identity (agentNFB12 2026-12-08, run pkdtor, for acctB_b12b16): unwind funclet 0x012139EB (state 2) calls it; vtable 0x012B46B8 (??_7CEventContainer@@6B@) slot 4 is the deleting dtor 0x00C2D080 calling it. libpk: no PDB set covers it (checked Ego_r, FableWin,
//   Ego_d); the names follow the shared libpk/CEventScript.h classes and the bound vtables. Was (no Leaf line; self ??1CVtable_012b46b8@@QAE@XZ).
// TU: a pick-any COMDAT of the translation unit of 0x00C2CBD0 CEventScript::CEventScript, included below with no code of its own
//   (the nf251 0x00B2AB10 / 0x00BBBBA0 thin-row pattern).
#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"
