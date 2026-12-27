// CGameScriptThing::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CGameScriptThing's vftable 0x012852CC
// Leaf: ??_GCGameScriptThing@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D4720: call ~CGameScriptThing 0x008D4740, the flag test, operator delete, `ret 4`.
// Identity: retail RTTI places 0x008D4720 in slot 0 of CGameScriptThing's vftable 0x012852CC (rebuild/manifest/rtti-vtables-full.tsv,
//   .?AVCGameScriptThing@@); the body is scalar, so the kind is ??_G (GOTCHAS NF424); the destructor it calls is 0x008D4740
//   ??1CGameScriptThing@@UAE@XZ (Ego_r.pdb 0x0090B420 / FableWin.pdb 0x02AFE830).
// Unit (account C, 2026-12-26): the file of the constructor 0x008CFF60 holds both constructors and emits this function (no code of its own here).
#include "../src/compiled/00/8c/CGameScriptThing_CGameScriptThing_008cff60.cpp"
