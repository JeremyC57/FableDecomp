// NCameraModes::CScriptModuleOpenChest::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CScriptModuleOpenChest expanded (~CBaseIntelligentPointer on PChest +0x5C and PCreature +0x54, then the out-of-line ~CScriptModuleSelfTerminateBase 0x00854310), then operator delete when bit 0 of the flags is set
// Leaf: ??_GCScriptModuleOpenChest@NCameraModes@@UAEPAXI@Z
// Retail: Fable.exe @ 0x00854500. Identity: slot 0 of vtable 0x01275ABC, RTTI .?AVCScriptModuleOpenChest@NCameraModes@@ : CScriptModuleSelfTerminateBase :
//   CScriptModuleBase (ghidra_out/rtti_bases.tsv; the catalog name agrees).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (Ego_r.pdb / FableWin.pdb ??1CBaseIntelligentPointer@@UAE@XZ),
//   NCameraModes::CScriptModuleSelfTerminateBase::~CScriptModuleSelfTerminateBase 0x00854310 (bound by the landed rows), operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb NCameraModes::CScriptModuleBase (76 bytes: PCamPoint +4, PThingOrigin +0xC, CoordOrigin +0x14, CoordAxis +0x20,
//   POwner +0x38, PCameraManager +0x3C, SelfTerminate +0x40, ShortenOnCollision +0x41, CutOutOverride +0x44, FOVOverride +0x48),
//   CScriptModuleSelfTerminateBase (WFDuration +0x4C, EndFrame +0x50) and CScriptModuleOpenChest (PCreature +0x54, PChest +0x5C, ...; 160 bytes); no
//   STL members, so retail keeps the Ego_r offsets (the deleting destructor's +0x54 / +0x5C agree). No engine header models these
//   classes, so they are declared here over the shared engine/CIntelligentPointer.h, engine/C3DVector.h and engine/CRightHandedSet.h.
//   CScriptModuleBase::POwner's pointee class (Ego_r `CBase *`) is kept as void*. The derived class declares no destructor.
// TU: thin row of 0x008530B0, whose object makes this function. No code of its own.
#include "../src/compiled/00/85/NCameraModesCScriptModuleOpenChest_CScriptModuleOpenChest_008530b0.cpp"
