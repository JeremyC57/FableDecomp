// NCameraModes::CScriptModuleSpline::IsFinished() -- true when the camera point is gone or dead, else whether the spline really finished
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- two separate early `return true` statements (null cam point, dead cam point) instead of one `||`: VC7.1 places the shared `mov al,1` exit right after the dead-bit test as retail
// Leaf: ?IsFinished@CScriptModuleSpline@NCameraModes@@UBE_NXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00853260, length 38 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 once (PCamPoint, +0x04).
// Shape: one fetch into eax, null test, dead bit (+0x91 bit 0), then `mov al,[esi+58h] ; test al,al ;
// setne al` = an unsigned char result of `ReallyFinished != 0` (reproduced). Tried: `if (!p || dead) return
// true; return RF != 0;`, the inverted `if (p && !dead) return RF != 0; return true;`, `return !p || dead
// || RF;` (bool: full-register 0/1, 42 bytes) and the nested `if (p) { if (dead) return true; return
// RF != 0; } return true;` -- every form leaves the `return true` tail after the setne tail.
// Layout: PDB NCameraModes::CScriptModuleSpline (Index +0x4c .. ReallyFinished +0x58, FinishedSpline +0x59).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULESPLINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
#include "engine/CThing.h"
#include "engine/NCameraModes_CScriptModuleBase.h"

bool NCameraModes::CScriptModuleSpline::IsFinished() const
{
    const CThing* camera_point = GetPCameraPoint();
    if (camera_point == 0)
        return true;
    if (camera_point->IsDead())
        return true;
    return ReallyFinished ? true : false;
}
