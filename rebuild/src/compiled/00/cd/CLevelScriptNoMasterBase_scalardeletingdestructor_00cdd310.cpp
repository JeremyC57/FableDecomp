// CLevelScriptNoMasterBase::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (~CScriptBase out of line),
// then free this when bit 0 of flags is set; returns this
// Leaf: ??_GCLevelScriptNoMasterBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDD310, 30 bytes, thiscall, `ret 4`.
// Identity: slot 0 of vtable 0x012C2F50, the vtable CLevelScriptNoMasterBase::CLevelScriptNoMasterBase 0x00CDD2F0 stores (FableWin.pdb
//   ??0CLevelScriptNoMasterBase@@QAE@AAVCGameScriptInterfaceBase@@@Z; see engine/CLevelScriptNoMasterBase.h); it calls
//   CScriptBase::~CScriptBase 0x00CBD510 with no vptr store of its own (the implicit destructor). FableWin.pdb spells the debug
//   build's slot ??_E; the retail body tests bit 0 only (scalar form).
// Re-port (agent BEH67, run uDC; BEH66 DEBT): was a strong made-up extern helper NewLevelScriptNoMasterBase (no address, no PDB name) with an
//   out-of-class `inline` constructor of its own. Now a thin row: the pick-any ??_G beside the vtable of the TU whose code stores the vptr, the
//   constructor row 0x00CDD2F0 (engine/CLevelScriptNoMasterBase.h CTOR_INLINE + its NF542 emitter), included below with no code of its own
//   (Option S: one retail compiland).
#include "../src/compiled/00/cd/CLevelScriptNoMasterBase_CLevelScriptNoMasterBase_00cdd2f0.cpp"
