// CThingManager::~CThingManager() -- deletes all things, then destroys the members in reverse order and the class factory
// Leaf: ??1CThingManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00523440, thiscall; stores the class table 0x01245C44 (RTTI: CThingManager : CClassFactory). Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_DTOR_DECL
#define FABLE_RETAIL_CTHINGMANAGER_DELETEALLTHINGS
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CTHINGMANAGER_LOADSINGLE
#define FABLE_RETAIL_CTHINGMANAGER_NPCNAMES
#include "stlport/fable_containers.h"
#include "engine/CThingManager.h"

CThingManager::~CThingManager()
{
    DeleteAllThings();
}
