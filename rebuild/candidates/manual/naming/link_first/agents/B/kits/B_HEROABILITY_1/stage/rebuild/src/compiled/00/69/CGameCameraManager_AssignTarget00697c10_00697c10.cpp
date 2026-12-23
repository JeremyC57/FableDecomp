// CGameCameraManager::SetMainThing(const CThingCreatureBase* thing): the camera watches this creature from now on
// Leaf: ?SetMainThing@CGameCameraManager@@UAEXPBVCThingCreatureBase@@@Z
// Name: Ego_r.pdb and FableWin.pdb; slot 27 of the class table 0x0125C754.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00697C10, 74 bytes.
// Shape: the pointer is assigned through a temporary CIntelligentPointer<const CThingGameObject> (its constructor and the assignment are
//   inline: base constructor 0x00A01B10, class table 0x0125C29C, SetPItem 0x00A01B90, GetPItem 0x00A01B50, destructor 0x00A01C10).
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "engine/CThingCreatureBase.h"
#include "engine/CGameCameraManager.h"

void CGameCameraManager::SetMainThing(const CThingCreatureBase* thing)
{
    PObservedThing = thing;
}
