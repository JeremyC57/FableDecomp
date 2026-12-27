// NPlayerTargeting::CTargetPoint::CTargetPoint() -- no thing, no index, never rejected; the position is not set
// Leaf: ??0CTargetPoint@NPlayerTargeting@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D7A76, 26 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10; the class table 0x01238C6C of CIntelligentPointer<CThing> is stored after it.
// Shape: compiled for size (`or [m],-1`).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/NPlayerTargeting.h"
#pragma optimize("s", on)

NPlayerTargeting::CTargetPoint::CTargetPoint()
    : Index(-1), FrameRejected(-1)
{
}
