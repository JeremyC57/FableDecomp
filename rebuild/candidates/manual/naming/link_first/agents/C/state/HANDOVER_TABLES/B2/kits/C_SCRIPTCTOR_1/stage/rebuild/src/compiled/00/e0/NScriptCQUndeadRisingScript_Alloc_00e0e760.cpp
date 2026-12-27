// NScript::CQ_UndeadRisingScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script factory: `new CQ_UndeadRisingScript(data, game)` with the constructor inlined (registered at 0x00CD79B0 as "S_QUR" / "Q_UndeadRising")
// Leaf: ?Alloc@CQ_UndeadRisingScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E0E760, 77 bytes, static __fastcall (data in ecx, game in edx). PDB:
//   ?Alloc@CQ_UndeadRisingScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z.
// Callees: operator new 0x00BFEA1A (0x78 bytes), CScriptBase::CScriptBase 0x00CB8110. Vtable 0x012DFD3C.
// Inline constructor: the two empty CScriptThing vectors (+0x60, +0x6C, six zero words from one zeroed register).
// Layout: PDB (Ego_r) offsets minus 0x14 (the retail script base is 0x14 bytes smaller), STLport vectors 12 bytes (PDB 16).
// Model: the landed quest-script Alloc (NScript::CQ_HeroSoulsArenaScript::Alloc 0x00D80BA0): CLevelScriptBase<T> is the
//   `__declspec(novtable)` argument-carrying base (Game +0x40, MasterScriptData +0x44, stored before the class's own vtable
//   store), the CGameScriptInterface model is the landed 88-slot one (RegisterTimer = slot 87, +0x15C).
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
// TU: the compiler writes this function in the file of 0x00E0AFE0, which is included with no code of its own.
#include "../src/compiled/00/e0/NScriptCQUndeadRisingScript_CQ_UndeadRisingScript_00e0afe0.cpp"
