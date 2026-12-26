// CFlagOverride::~CFlagOverride() -- the implicit virtual destructor: stores the base vtable 0x012B2828
// Leaf: ??1CFlagOverride@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C147D0.
// Identity (agentNFB12 2026-12-08, run pkdtor, for acctB_b12b16): unwind funclet 0x012139F6 (state 3, m_flags) calls it; vtable 0x012B4630 (??_7CFlagOverride@@6B@) slot 2 is the deleting dtor 0x00C2C6E0 calling it; WEAKER: byte-identical to ~CFlagOverrideBase (B's note). libpk: no PDB set covers it (checked Ego_r, FableWin,
//   Ego_d); the names follow the shared libpk/CEventScript.h classes and the bound vtables. Was ??1T@@QAE@XZ.
// TU: a pick-any COMDAT of the translation unit of 0x00C2CBD0 CEventScript::CEventScript, included below with no code of its own
//   (the nf251 0x00B2AB10 / 0x00BBBBA0 thin-row pattern).
#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"
