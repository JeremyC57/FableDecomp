// Leaf: ?CameraEarthquakeIntensityAtPos@CGameScriptInterface@@UBEXABVC3DVector@@MM@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Name fix (WN2D, 2026-12-01, wfn2 pool 4): the callee 0x007F1AC0 is Ego_r.pdb / FableWin.pdb
//   ?Create@CTCDRumble@@SIPAVCThing@@ABVC3DVector@@MM_N@Z (public static __fastcall: the position by reference in ecx, the global flag
//   in edx, strength and length on the stack), declared by engine/CTCDRumble.h under FABLE_RETAIL_RUMBLE_CREATE_PASS31; the free
//   CGSI_Rumble_Create(const C3DVector*, unsigned char, float, float) stand-in is gone (same registers and stack slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#include "engine/CTCDRumble.h"

extern const float CGSI_Rumble_Hundred;

void CGameScriptInterface::CameraEarthquakeIntensityAtPos(const class C3DVector& position, float intensity, float radius) const
{
    if (intensity < 0.0f)
    {
        intensity = 0.0f;
    }
    else
    {
        if (intensity > 1.0f)
            intensity = 1.0f;
    }

    if (radius < 0.0f)
    {
        radius = 0.0f;
    }
    else
    {
        if (radius > CGSI_Rumble_Hundred)
            radius = 100.0f;
    }

    CTCDRumble::Create(position, intensity, radius, false);
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_CameraEarthquakeIntensityAtPos -> CGameScriptInterface::CameraEarthquakeIntensityAtPos, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
