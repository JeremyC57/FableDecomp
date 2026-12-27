// CDisplayEngine::UninitEngine() -- releases the 3D engine and takes it out of the engine manager
// Leaf: ?UninitEngine@CDisplayEngine@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004354A0, 29 bytes, thiscall; slot 2 of the class table 0x01231574. Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (protected, virtual).
// Callees: CIEngine::Release (slot 3), CTBaseSingleton<CEngineManager>::Get 0x00436FB0, CEngineManager::RemoveEngine 0x006404B0.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CFADEINFADEOUTBASE_FADE
#define FABLE_RETAIL_CDISPLAYENGINE_VTABLE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CENGINEMANAGER_REMOVEENGINE
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/CEngineManager.h"

void CDisplayEngine::UninitEngine()
{
    Engine3D->Release();
    CEngineManager::Get().RemoveEngine(*Engine3D);
}
