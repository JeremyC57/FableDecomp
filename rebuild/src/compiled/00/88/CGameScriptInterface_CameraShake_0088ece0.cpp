// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   outer at +0x4
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0088ece0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CameraShake@CGameScriptInterface@@UBEXMM@Z
// Flags: /O2 /Oy /W3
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

#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::CameraShake(float magnitude, float duration) const
{
    CGameCameraManager* manager;
    if (World->GetGameCamera()->GetCameraManager(&manager))
        manager->SetEarthquakeAt(manager->GetCamera().PeekWorldPos(), magnitude, duration, false);
}
