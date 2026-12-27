// NScript::CQ_HobbeCaveScript::CHobbeLarder::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CHobbeLarder (no members with destructors), i.e. ~CEntityScriptBase, then free the entity when bit 0 is set
// Leaf: ??_GCHobbeLarder@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D8F6B0, 30 bytes: push esi; mov esi,ecx; call ~CEntityScriptBase 0x00F35B40; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family esb): slot 0 of vtable 0x012D5998 (no RTTI: NScript TU), the vtable the landed Alloc 0x00D8F5E0 stores
//   (?Alloc@CHobbeLarder@CQ_HobbeCaveScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_GCHobbeLarder@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CHobbeLarder@CQ_HobbeCaveScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012d5998).
// TU: VC7.1 writes the function beside the class table 0x012D5998. The file of Alloc 0x00D8F5E0 makes the entity and stores the table; it is included with no code of its own.
#include "../src/compiled/00/d8/NScriptCQHobbeCaveScriptCHobbeLarder_Alloc_00d8f5e0.cpp"
