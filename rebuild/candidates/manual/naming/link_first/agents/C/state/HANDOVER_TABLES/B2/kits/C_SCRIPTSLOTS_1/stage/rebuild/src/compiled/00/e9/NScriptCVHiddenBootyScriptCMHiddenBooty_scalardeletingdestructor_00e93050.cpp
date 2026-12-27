// NScript::CV_HiddenBootyScript::CM_HiddenBooty::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CM_HiddenBooty (its members' destructors, then ~CEntityScriptBase), then free the entity when bit 0 is set
// Leaf: ??_GCM_HiddenBooty@CV_HiddenBootyScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E93050, 40 bytes, thiscall, `ret 4`; calls 0099eae0=CCharString::~CCharString ; 00f35b40=CEntityScriptBase::~CEntityScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Naming wave 33 (family esb): slot 0 of vtable 0x012ECAE8 (no RTTI: NScript TU), the vtable the landed Alloc 0x00E92F70 stores
//   (?Alloc@CM_HiddenBooty@CV_HiddenBootyScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); Ego_r.pdb ??_GCM_HiddenBooty@CV_HiddenBootyScript@NScript@@UAEPAXI@Z; FableWin.pdb ??_GCM_HiddenBooty@CV_HiddenBootyScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CM_HiddenBooty@CV_HiddenBootyScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012ecae8).
// TU: VC7.1 writes the function beside the class table 0x012ECAE8. The file of Alloc 0x00E92F70 makes the entity and stores the table; it is included with no code of its own.
#include "../src/compiled/00/e9/NScriptCVHiddenBootyScriptCMHiddenBooty_Alloc_00e92f70.cpp"
