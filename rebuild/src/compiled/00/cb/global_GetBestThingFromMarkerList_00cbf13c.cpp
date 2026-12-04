#define FABLE_RETAIL_C3DVECTOR_SCRIPT_MARKER_CTOR_SIZE
// Leaf: ?GetBestThingFromMarkerList@@YI?AVCScriptThing@@ABV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@ABV1@1_N@Z
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif

CScriptThing FABLE_FASTCALL GetBestThingFromMarkerList(
    const std::vector<CScriptThing>& marker_list, const CScriptThing& hero,
    const CScriptThing& job, bool best)
{
    if (!hero.IsAlive() || !job.IsAlive())
        return CScriptThing();

    C3DVector line = hero.GetPos() - job.GetPos();
    line.Z = 0.0f;
    if (line.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
        line.AccurateNormalise();

    float best_cos_ang = -2.0f;
    CScriptThing best_thing;
    for (std::vector<CScriptThing>::const_iterator it = marker_list.begin(); it != marker_list.end(); ++it) {
        const CScriptThing& marker = *it;
        C3DVector test_line = marker.GetPos() - job.GetPos();
        test_line.Z = 0.0f;
        if (test_line.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
            test_line.AccurateNormalise();

        float cos_ang = test_line.Dot(line);
        if (best) {
            if (cos_ang > best_cos_ang) {
                best_cos_ang = cos_ang;
                best_thing = marker;
            }
        } else {
            if (cos_ang < best_cos_ang) {
                best_cos_ang = cos_ang;
                best_thing = marker;
            }
        }
    }
    return best_thing;
}