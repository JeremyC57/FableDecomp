// NCameraModes::CScriptModuleTransitionBetweenPoints::SetUpTransitionCamera(const C3DVector&, const C3DVector&, const C3DVector&, const C3DVector&, long, float) -- set up a camera move from start to end over N frames
// Leaf: ?SetUpTransitionCamera@CScriptModuleTransitionBetweenPoints@NCameraModes@@AAEXABVC3DVector@@000JM@Z (Ego_r.pdb and FableWin.pdb: private; parameter names from both)
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail 0x00851ED0, 365 bytes, ret 0x18. Callee: GFGetCurrentFrame 0x0049D870 (__fastcall; catalog label
// "GFGetPreMainMemoryUsed" is propagated). Pool: 1.0f 0x0122DED8.
// Layout: PDB CScriptModuleTransitionBetweenPoints (0x90) matches retail: PThing +0x4C, Increment +0x54,
// LookAtIncrement +0x60, LookAtPos +0x6C, StartPos +0x78, EndFrame +0x84, FOV +0x88, PreventSelfTermination +0x8C.
// The class is engine/NCameraModes_CScriptModuleTransitionBetweenPoints.h.
// Shape: the per-frame increments are `(end - start) / (float)world_frames` through an inline C3DVector::operator/ that
// multiplies by `1.0f / d` (VC CSEs the reciprocal across both calls; a hand-written `scale` local spills early).
// With no frames both increments are zeroed by a chained assignment from a C3DVector(0,0,0) temporary and the
// move is flagged self-terminating; the flag store follows the second increment.
class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};            // 0x0049D870

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/C3DVector.h"
#include "engine/NCameraModes_CScriptModuleTransitionBetweenPoints.h"

void NCameraModes::CScriptModuleTransitionBetweenPoints::SetUpTransitionCamera(const C3DVector& start_look_at, const C3DVector& end_look_at,
                                                                               const C3DVector& start_pos, const C3DVector& end_pos,
                                                                               long world_frames, float fov)
{
    StartPos = start_pos;
    LookAtPos = start_look_at;
    if (world_frames <= 0) {
        Increment = LookAtIncrement = C3DVector(0.0f, 0.0f, 0.0f);
        PreventSelfTermination = true;
    } else {
        Increment = (end_pos - start_pos) / (float)world_frames;
        LookAtIncrement = (end_look_at - start_look_at) / (float)world_frames;
        PreventSelfTermination = false;
    }
    EndFrame = CWorld::GetFrame() + world_frames;
    FOV = fov;
}