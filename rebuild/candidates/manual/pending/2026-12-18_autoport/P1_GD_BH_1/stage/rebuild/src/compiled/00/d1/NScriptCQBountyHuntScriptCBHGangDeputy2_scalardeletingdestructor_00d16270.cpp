// NScript::CQ_BountyHuntScript::CBH_GangDeputy2::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CBH_GangDeputy2 (no members with destructors), i.e. ~CEntityScriptBase, then free the entity when bit 0 is set
// Leaf: ??_GCBH_GangDeputy2@CQ_BountyHuntScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D16270, 30 bytes: push esi; mov esi,ecx; call ~CEntityScriptBase 0x00F35B40; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family esb): slot 0 of vtable 0x012CA58C (no RTTI: NScript TU), the vtable the landed Alloc 0x00D161A0 stores
//   (?Alloc@CBH_GangDeputy2@CQ_BountyHuntScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_GCBH_GangDeputy2@CQ_BountyHuntScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CBH_GangDeputy2@CQ_BountyHuntScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012ca58c).
// TU: VC7.1 emits ??_GCBH_GangDeputy2@CQ_BountyHuntScript@NScript@@UAEPAXI@Z as a pick-any COMDAT beside the vftable, in the TU that constructs the class: the landed row
//   0x00D161A0 (NScriptCQBountyHuntScriptCBHGangDeputy2_Alloc_00d161a0.cpp), included below with no code of its own (the 0x004FB310 / 0x00741370 precedent; coordinator ruling
//   2026-12-18: the home model's user-declared destructor dropped). Option S: one retail compiland.
#include "../src/compiled/00/d1/NScriptCQBountyHuntScriptCBHGangDeputy2_Alloc_00d161a0.cpp"
