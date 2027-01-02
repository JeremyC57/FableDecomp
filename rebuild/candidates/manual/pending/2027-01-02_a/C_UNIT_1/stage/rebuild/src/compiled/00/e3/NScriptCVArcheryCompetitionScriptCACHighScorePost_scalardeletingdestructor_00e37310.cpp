// NScript::CV_ArcheryCompetitionScript::CAC_HighScorePost::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CAC_HighScorePost (its members' destructors, then ~CEntityScriptBase), then free the entity when bit 0 is set
// Leaf: ??_GCAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E37310, 40 bytes, thiscall, `ret 4`; calls 004aa840=CScriptThing::~CScriptThing ; 00f35b40=CEntityScriptBase::~CEntityScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Naming wave 33 (family esb): slot 0 of vtable 0x012E30DC (no RTTI: NScript TU), the vtable the landed Alloc 0x00E334C0 stores
//   (?Alloc@CAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_GCAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
// Option S thin row (owner ruling 2026-11-24) of 0x00E33580: the PDB puts the functions of NScript::CV_ArcheryCompetitionScript::CAC_HighScorePost (v_archerycompetition.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/e3/NScriptCVArcheryCompetitionScriptCACHighScorePost_OnPersist_00e33580.cpp"
