// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?IsCameraPosOnScreen@CGameScriptInterface@@UBE_NABVC3DVector@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"

bool CGameScriptInterface::IsCameraPosOnScreen(const C3DVector& pos) const
{
    const CGameCameraManager* camera_manager;
    if (World->GetGameCamera()->GetCameraManager(&camera_manager)) {
        if (camera_manager->IsPosInViewingFrustrum(pos))
            return true;
    }
    return false;
}
