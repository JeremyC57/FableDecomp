// NScript::CQ_HangingTreeGoodScript::CHTG_Audience::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCHTG_Audience@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D728D0, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c672): slot 0 of 0x012D292C; Ego_r+FableWin list this exact symbol.
// Callees: NScript::CQ_HangingTreeGoodScript::CHTG_Audience::~CHTG_Audience 0x00D728F0 (??1CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@UAE@XZ), operator delete 0x00BFE9BC.
// Naming wave 16: landed as the free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor
//   calling CLandscapeBackgroundPatch_dtor_00d728f0; re-authored on the proven compiler-generated ??_G (name-only: bytes unchanged).
// Re-port (agent T1B4, run p0d72160; the BEH68 uCT / uDC 0x00EE9480 thin-row form): was a TU with a local nested-class model and an empty-body strong
//   copy of the PDB ctor ??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z as its emitter (a NEQ
//   copy of 0x00D72160 once that row defines the PDB spelling). Now a thin row: VC7.1 emits ??_G as a pick-any COMDAT beside the vtable in the TU whose
//   code stores the vptr, here the constructor row 0x00D72160 (engine/CQ_HangingTreeGoodScript.h AUDIENCE_INCLASS), included below with no code of its
//   own (Option S, R57-1: one retail compiland).
#include "../src/compiled/00/d7/CHTGAudience_CHTGAudience_00d72160.cpp"
