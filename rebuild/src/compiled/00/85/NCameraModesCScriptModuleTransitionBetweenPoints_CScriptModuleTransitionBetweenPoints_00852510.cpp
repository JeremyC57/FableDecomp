// NCameraModes::CScriptModuleTransitionBetweenPoints::CScriptModuleTransitionBetweenPoints(const C3DVector& start_look_at, const C3DVector& end_look_at, const C3DVector& start_pos, const C3DVector& end_pos, long world_frames, float fov) -- constructor: SetUpTransitionCamera with all six arguments
// Leaf: ??0CScriptModuleTransitionBetweenPoints@NCameraModes@@QAE@ABVC3DVector@@000JM@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00852510, length 75 bytes.
// Callees: CScriptModuleBase::CScriptModuleBase() @ 0x005ED070, CBaseIntelligentPointer::CBaseIntelligentPointer()
// @ 0x00A01B10, CScriptModuleTransitionBetweenPoints::SetUpTransitionCamera @ 0x00851ED0.
// Vtables: 0x012759F4 (NCameraModes::CScriptModuleTransitionBetweenPoints), 0x01237F1C (CIntelligentPointer<const CThing>).
// Shape: as the five-argument overload 0x008524C0, the six arguments forwarded in order (loaded three at
// a time through eax/ecx/edx, pushed right to left). `ret 18h`.
// Layout: see 0x008524C0. Parameter names: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#include "engine/NCameraModes_CScriptModuleTransitionBetweenPoints.h"

NCameraModes::CScriptModuleTransitionBetweenPoints::CScriptModuleTransitionBetweenPoints(const C3DVector& start_look_at, const C3DVector& end_look_at,
                                                                                         const C3DVector& start_pos,
                                                                                         const C3DVector& end_pos, long world_frames, float fov)
{
    SetUpTransitionCamera(start_look_at, end_look_at, start_pos, end_pos, world_frames, fov);
}
