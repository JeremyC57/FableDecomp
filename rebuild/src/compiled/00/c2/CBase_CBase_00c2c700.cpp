// CScriptRoot::~CScriptRoot() -- the libpk script root interface's destructor: stores the root vtable 0x012B463C only
// Leaf: ??1CScriptRoot@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C700.
// Identity (agentNFB12 2026-12-08, run pkdtor, for acctB_b12b16): B's 0x00C2CBD0 unwind funclet 0x012139DB (state 0) destroys the root through it; the root vtable 0x012B463C (??_7CScriptRoot@@6B@) slot 7 is the deleting dtor 0x00C2C710, so it is virtual. libpk: no PDB set covers it (checked Ego_r, FableWin,
//   Ego_d); the names follow the shared libpk/CEventScript.h classes and the bound vtables. Was ??1T@@QAE@XZ.
// TU: a pick-any COMDAT of the translation unit of 0x00C2CBD0 CEventScript::CEventScript, included below with no code of its own
//   (the nf251 0x00B2AB10 / 0x00BBBBA0 thin-row pattern).
#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"
