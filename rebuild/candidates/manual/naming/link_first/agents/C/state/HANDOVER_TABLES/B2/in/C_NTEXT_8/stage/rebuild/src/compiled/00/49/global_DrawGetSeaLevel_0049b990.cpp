// CFrameRateSmoother::GetSmoothedTime() const -- the smoothed frame time (double, +0x28)
// Leaf: ?GetSmoothedTime@CFrameRateSmoother@@QBENXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049B990, `fld qword ptr [ecx+28h] ; ret`.
#define FABLE_RETAIL_CFRAMERATESMOOTHER_GETSMOOTHEDTIME_DECL
#include "engine/CFrameRateSmoother.h"

double CFrameRateSmoother::GetSmoothedTime() const
{
    return SmoothedTime;
}
