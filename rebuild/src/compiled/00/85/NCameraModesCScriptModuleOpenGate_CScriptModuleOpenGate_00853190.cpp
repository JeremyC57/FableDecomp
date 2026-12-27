// NCameraModes::CScriptModuleOpenGate::CScriptModuleOpenGate(const CThing* gate, long duration) -- constructor: the self-terminating base for `duration` frames, then PGate pointed at the gate
// Leaf: ??0CScriptModuleOpenGate@NCameraModes@@QAE@ABVCThing@@J@Z
// Naming (NF450 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x005ED070 ??0CScriptModuleBase@NCameraModes@@QAE@XZ (was ??0CScriptModuleBase@@QAE@XZ); the model class is wrapped in namespace NCameraModes (PDB scope) with a using-declaration; the ctor is reached by implicit base initialisation (no call-site edit); r449a
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00853190, length 74 bytes.
// Callees: CScriptModuleBase::CScriptModuleBase() @ 0x005ED070, CWorld::GetFrame @ 0x0049D870,
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Vtables: 0x012759CC (CScriptModuleSelfTerminateBase, stored by the inlined base constructor), 0x01275B0C
// (NCameraModes::CScriptModuleOpenGate), 0x01237F1C (CIntelligentPointer<const CThing>).
// Shape: the CScriptModuleSelfTerminateBase constructor (0x00852490) is inlined whole -- its vtable store
// survives because the frame call between it and the derived store is opaque; then the derived vtable,
// and PGate's converting constructor (base call, vtable, SetPItem(gate)). Pos/DeltaPos (+0x5c/+0x68,
// plain C3DVectors) are not initialised.
// Layout: PDB NCameraModes::CScriptModuleOpenGate (0x74 bytes): PGate +0x54, Pos +0x5c, DeltaPos +0x68.
// TU: thin row of 0x008530B0, whose object makes this function. No code of its own.
#include "../src/compiled/00/85/NCameraModesCScriptModuleOpenChest_CScriptModuleOpenChest_008530b0.cpp"
