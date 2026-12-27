// CDisplayEngine::~CDisplayEngine() -- releases the 3D engine and takes it out of the engine manager; the view manager is released with its pointer
// Leaf: ??1CDisplayEngine@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004354C0, 105 bytes, thiscall; stores the class table 0x01231574. Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (public, virtual).
// Callees: CIEngine::Release (slot 3), CTBaseSingleton<CEngineManager>::Get 0x00436FB0, CEngineManager::RemoveEngine 0x006404B0,
// operator delete 0x00BFE9BC, ~CBaseClassNonCopyable 0x0099A300. The release of CCountedPointer<CDisplayViewManager> is expanded.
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

CDisplayEngine::~CDisplayEngine()
{
    Engine3D->Release();
    CEngineManager::Get().RemoveEngine(*Engine3D);
}
