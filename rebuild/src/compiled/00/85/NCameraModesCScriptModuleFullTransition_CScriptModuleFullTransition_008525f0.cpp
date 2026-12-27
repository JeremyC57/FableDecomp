// NCameraModes::CScriptModuleFullTransition::CScriptModuleFullTransition(const C3DVector& lookAt, const C3DVector& startPos, const C3DVector& endLookAt, const C3DVector& endPos, long frames) -- scripted camera move: remember the start position and look-at, the per-frame increments towards the end pair (over `frames`, 15 when 0) and the end frame
// Leaf: ??0CScriptModuleFullTransition@NCameraModes@@QAE@ABVC3DVector@@000J@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008525F0, length 288 bytes (`ret 14h`).
// Callees: CScriptModuleBase::CScriptModuleBase @ 0x005ED070, CWorld::GetWorldFrame @ 0x0049D870 (static). Vtable 0x01275A44.
// Float pool: 0x0122DED8 = 1.0f.
// Layout: Ego_r.pdb CScriptModuleFullTransition = retail: IncrementForLookAtPoints +0x4c, Increment +0x58, LookAtPos +0x64,
// StartPos +0x70, EndFrame +0x7c (behind the 0x4c-byte CScriptModuleBase of the landed CScriptModuleCameraOnAStick 0x007AB450).
// Shape: LookAtPos / StartPos copied in the init list (three dword moves each), then the body: the frame count (default 15)
// lives in the dead `lookAt` slot for the `fild`, each increment is `(end - start) / (float)count` through C3DVector value
// operators (operator/ multiplies by the reciprocal, which VC computes once for both) (frame temporaries, the result copied with integer moves by the implicit operator=),
// Increment first; EndFrame adds the ORIGINAL frames argument to the world frame.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/NCameraModes_CScriptModuleFullTransition.h"

NCameraModes::CScriptModuleFullTransition::CScriptModuleFullTransition(const C3DVector& start_look_at, const C3DVector& start_pos,
                                                                       const C3DVector& end_look_at, const C3DVector& end_pos, long frames)
    : LookAtPos(start_look_at), StartPos(start_pos)
{
    long count = frames ? frames : 15;
    Increment = (end_pos - start_pos) / (float)count;
    IncrementForLookAtPoints = (end_look_at - start_look_at) / (float)count;
    EndFrame = CWorld::GetFrame() + frames;
}
