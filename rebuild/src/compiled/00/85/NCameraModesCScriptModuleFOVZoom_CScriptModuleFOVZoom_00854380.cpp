// NCameraModes::CScriptModuleFOVZoom::~CScriptModuleFOVZoom() -- compiler-generated destructor: runs the inline base ~CScriptModuleBase (no vtable store of its own)
// Leaf: ??1CScriptModuleFOVZoom@NCameraModes@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00854380, 34 bytes, thiscall, tail `jmp` to the second member dtor; byte-identical (bar the call
//   displacements) to ~CScriptModuleBase 0x005ED120 and ~CScriptModuleGoToLookInDirection 0x005ED210.
// Identity (proven): its only caller is the scalar deleting dtor 0x008544C0 of CScriptModuleFOVZoomStayRelative (vtable 0x01275A94 slot 0),
//   which first destroys its own intelligent-pointer member at +0x84 (FOVZoomStayRelative's implicit dtor, inlined) and then calls this
//   body; the RTTI base-class array of 0x01275A94 reads FOVZoomStayRelative -> CScriptModuleFOVZoom -> CScriptModuleBase, so this is the
//   base dtor ~CScriptModuleFOVZoom. FOVZoom's own ??_G 0x00854480 (vtable 0x01275A1C) expands the same body inline. A compiler-generated
//   destructor stores no vtable of its own (GOTCHAS chunk 694), so the only store is the inlined base dtor's CScriptModuleBase vtable
//   0x01255F74. Name: Ego_r.pdb ??1CScriptModuleFOVZoom@NCameraModes@@UAE@XZ (beside ??1CScriptModuleFOVZoomStayRelative). The catalog's
//   "CTCIdleScheduler::Clear" is a propagated label.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (PThingOrigin +0x0C, then PCamPoint +0x04).
// Layout: Ego_r.pdb CScriptModuleFOVZoom (132) = CScriptModuleBase (0x4C) + LookAtPos, EndFrame, WorldFrames, FOVIncrement, FOVFraction,
//   Increment, StartPos, ShortenOnOcclusion, ResetCamera (no dtor members); the FOVZoomStayRelative member at +0x84 (= 132) confirms the size.
// Shape: an implicit destructor (no user ~ in the class); the qualified explicit call emits it out of line (the chunk 694 recipe).
// TU: thin row of 0x00852560, whose object makes this function. No code of its own.
#include "../src/compiled/00/85/NCameraModesCScriptModuleFOVZoom_CScriptModuleFOVZoom_00852560.cpp"
