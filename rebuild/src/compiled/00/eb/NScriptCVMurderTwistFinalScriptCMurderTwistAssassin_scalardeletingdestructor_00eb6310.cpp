// NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CMurderTwistAssassin (its members' destructors, then ~CEntityScriptBase), then free the entity when bit 0 is set
// Leaf: ??_GCMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB6310, 40 bytes, thiscall, `ret 4`; calls 007e74d0=CScriptGameResourceObjectScriptedThingBase::~CScriptGameResourceObjectScriptedThingBase ; 00f35b40=CEntityScriptBase::~CEntityScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Naming wave 33 (family esb): slot 0 of vtable 0x012F00BC (no RTTI: NScript TU), the vtable the landed Alloc 0x00EB3C60 stores
//   (?Alloc@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_GCMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z; Ego_r.pdb ??1CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@UAE@XZ; FableWin.pdb ??1CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012f00bc).
// TU: VC7.1 writes the function beside the class table 0x012F00BC. The file of Alloc 0x00EB3C60 makes the entity and stores the table; it is included with no code of its own.
#include "../src/compiled/00/eb/NScriptCVMurderTwistFinalScriptCMurderTwistAssassin_Alloc_00eb3c60.cpp"
