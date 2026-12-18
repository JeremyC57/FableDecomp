// NScript::CQ_BountyHuntScript::CBH_GangGruntSpawn::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CBH_GangGruntSpawn (its members' destructors, then ~CEntityScriptBase), then free the entity when bit 0 is set
// Leaf: ??_GCBH_GangGruntSpawn@CQ_BountyHuntScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D154E0, 40 bytes, thiscall, `ret 4`; calls 00cd4470=CTimer::~CTimer ; 00f35b40=CEntityScriptBase::~CEntityScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Naming wave 33 (family esb): slot 0 of vtable 0x012CA4F4 (no RTTI: NScript TU), the vtable the landed Alloc 0x00D153F0 stores
//   (?Alloc@CBH_GangGruntSpawn@CQ_BountyHuntScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_GCBH_GangGruntSpawn@CQ_BountyHuntScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CBH_GangGruntSpawn@CQ_BountyHuntScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012ca4f4).
// TU: VC7.1 emits ??_GCBH_GangGruntSpawn@CQ_BountyHuntScript@NScript@@UAEPAXI@Z as a pick-any COMDAT beside the vftable, in the TU that constructs the class: the landed row
//   0x00D153F0 (NScriptCQBountyHuntScriptCBHGangGruntSpawn_Alloc_00d153f0.cpp), included below with no code of its own (the 0x004FB310 / 0x00741370 precedent; coordinator ruling
//   2026-12-18: the home model's user-declared destructor dropped). Option S: one retail compiland.
#include "../src/compiled/00/d1/NScriptCQBountyHuntScriptCBHGangGruntSpawn_Alloc_00d153f0.cpp"
