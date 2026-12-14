// CGameCameraManager::SetEarthquakeAt. Actual manager/World donor headers;
// native EarthQuakes EC vs donor F8. CQuake48 agrees exactly with PDB.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00699560 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetEarthquakeAt@CGameCameraManager@@QAEXABVC3DVector@@MM_N@Z
// Flags: /O2 /Oy /Gr /W3
#define FABLE_RETAIL_EARTHQUAKE_PASS33
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CCAMERA_FOV
#define FABLE_RETAIL_CCAMERA_UP_DIRECTION
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CGameCameraManager.h"
#include "engine/CWorld.h"

#include "engine/GFFloatRandom.h"
long FABLE_FASTCALL GFROR13(unsigned long);

void CGameCameraManager::SetEarthquakeAt(const C3DVector& position, float amplitude, float duration, bool global)
{
    CQuake quake;
    quake.Position = position;
    quake.Axis = Camera.PeekUpDirection();
    quake.Axis.Rotate(Camera.PeekViewDirection(), GFFloatRandom(1.0f, World.GetWorldSeed()));
    quake.Frame = CWorld::GetFrame();
    unsigned long* seed = World.GetWorldSeed();
    *seed = *seed * 9377u + 9439u;
    *seed = GFROR13(*seed);
    quake.Phase = (0.5f - float(*seed & 1u)) * 2.0f;
    quake.Amplitude = amplitude;
    quake.Duration = duration;
    quake.Frequency = 2.0f;
    quake.Global = global;
    EarthQuakes.push_back(quake);
}
