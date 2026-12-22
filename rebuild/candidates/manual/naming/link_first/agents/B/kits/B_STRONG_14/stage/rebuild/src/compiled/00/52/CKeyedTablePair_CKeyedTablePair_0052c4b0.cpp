// NThingManager::CEntityRuntimePersistence::~CEntityRuntimePersistence() -- destroys the map of dead entities, then the two arrays of entity script records
// Leaf: ??1CEntityRuntimePersistence@NThingManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052C4B0. Ego_r.pdb / FableWin.pdb name; callers 0x00523440 and SaveGameState 0x00524290.
// Callees: _Rb_tree::_M_erase 0x00527860, __destroy_aux 0x0052BD70 (twice), free 0x00BFEA14.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_DTOR_DECL
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"

NThingManager::CEntityRuntimePersistence::~CEntityRuntimePersistence()
{
}
