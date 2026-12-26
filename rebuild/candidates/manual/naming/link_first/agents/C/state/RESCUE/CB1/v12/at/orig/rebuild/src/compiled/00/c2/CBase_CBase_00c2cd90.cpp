// PKCTRList<CEvent>::~PKCTRList() -- the event list base's destructor: stores the list root vtable 0x012B1AB0 only
// Leaf: ??1?$PKCTRList@UCEvent@@@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CD90.
// Identity (agentNFB12 2026-12-08, run pkdtor, for acctB_b12b16): unwind funclet 0x012139E3 (state 1, the event container's base) calls it; WEAKER: the body is byte-identical to ~CTypedListBase, so the name rests on that caller (B's note). libpk: no PDB set covers it (checked Ego_r, FableWin,
//   Ego_d); the names follow the shared libpk/CEventScript.h classes and the bound vtables. Was ??1T@@QAE@XZ.
// TU: a pick-any COMDAT of the translation unit of 0x00C2CBD0 CEventScript::CEventScript, included below with no code of its own
//   (the nf251 0x00B2AB10 / 0x00BBBBA0 thin-row pattern).
#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"
