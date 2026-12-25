// NCameraModes::CScriptModuleGoToLookInDirection::`scalar deleting destructor'(unsigned int flags) -- run ~CScriptModuleBase inline (clear the owner and camera-manager pointers, destroy the two intelligent pointers) and free the module when bit 0 of the flags is set
// Leaf: ??_GCScriptModuleGoToLookInDirection@NCameraModes@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005ed3e0, 55 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): vtable 0x01255F9C slot 0 (RTTI .?AVCScriptModuleGoToLookInDirection@NCameraModes@@, rebuild/manifest/rtti-vtables.tsv); the body stores
//   the CScriptModuleBase vtable 0x01255F74 (the derived implicit destructors inline the base one without their own store).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (PThingOrigin +0x0C, then PCamPoint +0x04), operator
//   delete 0x00BFE9BC.
// Shape (family L019): Ego_r.pdb CScriptModuleBase members (bases from Fable.exe RTTI: every module derives directly from
//   CScriptModuleBase); `new` emits the vtable and the ??_G, the explicit `p->X::~X()` keeps VC7.1 from calling an
//   out-of-line ??1 from the ??_G (GOTCHAS, family pass 2).
// TU: thin row of 0x005ED190, whose object makes this function. No code of its own.
#include "../src/compiled/00/5e/NCameraModesCScriptModuleGoToLookInDirection_CScriptModuleGoToLookInDirection_005ed190.cpp"
