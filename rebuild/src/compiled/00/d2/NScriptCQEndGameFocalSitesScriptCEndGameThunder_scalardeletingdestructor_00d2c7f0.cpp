// NScript::CQ_EndGameFocalSitesScript::CEndGameThunder::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CEndGameThunder (no members with destructors), i.e. ~CEntityScriptBase, then free the entity when bit 0 is set
// Leaf: ??_GCEndGameThunder@CQ_EndGameFocalSitesScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D2C7F0, 30 bytes: push esi; mov esi,ecx; call ~CEntityScriptBase 0x00F35B40; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family esb): slot 0 of vtable 0x012CC358 (no RTTI: NScript TU), the vtable the landed Alloc 0x00D2C730 stores
//   (?Alloc@CEndGameThunder@CQ_EndGameFocalSitesScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_ECEndGameThunder@CQ_EndGameFocalSitesScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CEndGameThunder@CQ_EndGameFocalSitesScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
// Option S thin row (owner ruling 2026-11-24) of 0x00D2C7D0: the PDB puts the functions of NScript::CQ_EndGameFocalSitesScript::CEndGameThunder (q_endgamefocalsites.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d2/NScriptCQEndGameFocalSitesScriptCEndGameThunder_GetParentScript_00d2c7d0.cpp"
