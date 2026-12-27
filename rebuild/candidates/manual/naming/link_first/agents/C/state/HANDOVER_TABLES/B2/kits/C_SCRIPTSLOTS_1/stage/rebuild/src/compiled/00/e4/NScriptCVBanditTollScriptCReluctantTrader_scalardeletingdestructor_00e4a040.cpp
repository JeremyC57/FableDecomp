// NScript::CV_BanditTollScript::CReluctantTrader::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CReluctantTrader (no members with destructors), i.e. ~CEntityScriptBase, then free the entity when bit 0 is set
// Leaf: ??_GCReluctantTrader@CV_BanditTollScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E4A040, 30 bytes: push esi; mov esi,ecx; call ~CEntityScriptBase 0x00F35B40; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family esb): slot 0 of vtable 0x012E4EF8 (no RTTI: NScript TU), the vtable the landed Alloc 0x00E49F10 stores
//   (?Alloc@CReluctantTrader@CV_BanditTollScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_ECReluctantTrader@CV_BanditTollScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CReluctantTrader@CV_BanditTollScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
//   Was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in (catalog CVtable_012e4ef8).
// TU: VC7.1 writes the function beside the class table 0x012E4EF8. The file of Alloc 0x00E49F10 makes the entity and stores the table; it is included with no code of its own.
#include "../src/compiled/00/e4/NScriptCVBanditTollScriptCReluctantTrader_Alloc_00e49f10.cpp"
