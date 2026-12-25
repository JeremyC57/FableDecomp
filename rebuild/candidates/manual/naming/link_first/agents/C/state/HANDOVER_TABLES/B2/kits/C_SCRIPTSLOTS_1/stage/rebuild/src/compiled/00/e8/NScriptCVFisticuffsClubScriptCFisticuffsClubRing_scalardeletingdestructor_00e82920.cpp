// NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CFisticuffsClubRing (no members with destructors), i.e. ~CEntityScriptBase, then free the entity when bit 0 is set
// Leaf: ??_GCFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E82920, 30 bytes: push esi; mov esi,ecx; call ~CEntityScriptBase 0x00F35B40; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family esb): slot 0 of vtable 0x012EB02C (no RTTI: NScript TU), the vtable the landed Alloc 0x00E82870 stores
//   (?Alloc@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_GCFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012eb02c).
// TU: VC7.1 writes the function beside the class table 0x012EB02C. The file of Alloc 0x00E82870 makes the entity and stores the table; it is included with no code of its own.
#include "../src/compiled/00/e8/NScriptCVFisticuffsClubScriptCFisticuffsClubRing_Alloc_00e82870.cpp"
