// NScript::CV_BanditTollScript::CBanditLeader::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CBanditLeader (its members' destructors, then ~CEntityScriptBase), then free the entity when bit 0 is set
// Leaf: ??_GCBanditLeader@CV_BanditTollScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E4A9D0, 40 bytes, thiscall, `ret 4`; calls 00cd4470=CTimer::~CTimer ; 00f35b40=CEntityScriptBase::~CEntityScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Naming wave 33 (family esb): slot 0 of vtable 0x012E4FC4 (no RTTI: NScript TU), the vtable the landed Alloc 0x00E4A890 stores
//   (?Alloc@CBanditLeader@CV_BanditTollScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); Ego_r.pdb ??_ECBanditLeader@CV_BanditTollScript@NScript@@UAEPAXI@Z; FableWin.pdb ??_ECBanditLeader@CV_BanditTollScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CBanditLeader@CV_BanditTollScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012e4fc4).
// TU: VC7.1 writes the function beside the class table 0x012E4FC4. The file of Alloc 0x00E4A890 makes the entity and stores the table; it is included with no code of its own.
#include "../src/compiled/00/e4/NScriptCVBanditTollScriptCBanditLeader_Alloc_00e4a890.cpp"
