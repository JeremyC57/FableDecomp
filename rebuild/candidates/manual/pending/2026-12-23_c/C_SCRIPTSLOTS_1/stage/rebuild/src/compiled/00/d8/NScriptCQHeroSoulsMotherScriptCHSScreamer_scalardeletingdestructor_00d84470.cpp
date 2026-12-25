// NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CHS_Screamer (its members' destructors, then ~CEntityScriptBase), then free the entity when bit 0 is set
// Leaf: ??_GCHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D84470, 40 bytes, thiscall, `ret 4`; calls 004aa840=CScriptThing::~CScriptThing ; 00f35b40=CEntityScriptBase::~CEntityScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Naming wave 33 (family esb): slot 0 of vtable 0x012D477C (no RTTI: NScript TU), the vtable the landed Alloc 0x00D83E60 stores
//   (?Alloc@CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_ECHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@UAEPAXI@Z; Ego_r.pdb ??1CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@UAE@XZ; FableWin.pdb ??1CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012d477c).
// TU: VC7.1 writes the function beside the class table 0x012D477C. The file of Alloc 0x00D83E60 makes the entity and stores the table; it is included with no code of its own.
#include "../src/compiled/00/d8/NScriptCQHeroSoulsMotherScriptCHSScreamer_Alloc_00d83e60.cpp"
