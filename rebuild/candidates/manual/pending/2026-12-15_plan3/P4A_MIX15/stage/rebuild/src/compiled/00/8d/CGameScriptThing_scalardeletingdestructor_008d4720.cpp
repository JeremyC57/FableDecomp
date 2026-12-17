// CGameScriptThing::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CGameScriptThing's vftable 0x012852CC
// Leaf: ??_GCGameScriptThing@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D4720: call ~CGameScriptThing 0x008D4740, the flag test, operator delete, `ret 4`.
// Identity: retail RTTI places 0x008D4720 in slot 0 of CGameScriptThing's vftable 0x012852CC (rebuild/manifest/rtti-vtables-full.tsv,
//   .?AVCGameScriptThing@@); the body is scalar, so the kind is ??_G (GOTCHAS NF424); the destructor it calls is 0x008D4740
//   ??1CGameScriptThing@@UAE@XZ (Ego_r.pdb 0x0090B420 / FableWin.pdb 0x02AFE830).
// Option S thin row (owner ruling 2026-11-24; EXTRA_RULES 2026-12-15, K02): the landed unit 0x008D4740 defines CGameScriptThing's private
//   ctor to emit the vftable, and with it this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here; it is
//   included below with no code of its own, and compiled with that unit's catalog flags (none).
// PLAN5 agent A (2026-12-17, E1): was ?CGameScriptThing_scalar_deleting_destructor@@YIPAXPAVCGameScriptThing@@HI@Z, a stand-in fastcall
//   model calling the stand-in ?CGameScriptThing_dtor@@YIXPAVCGameScriptThing@@@Z at 0x008D4740; the row-local model is gone with it.
#include "../src/compiled/00/8d/CGameScriptThing_CGameScriptThing_008d4740.cpp"
