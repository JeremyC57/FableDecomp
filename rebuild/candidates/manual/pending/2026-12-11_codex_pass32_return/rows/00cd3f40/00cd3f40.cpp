// Leaf: ?Set@CScriptDefinitionManager@@SIXPAV1@@Z
// Flags: /O2 /Oy /W3
// Install c as the current script definition manager. Ego_d names the parameter c.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS
#include "engine/CCountedPointer.h"
#include "engine/CScriptDefinitionManager.h"

void __fastcall CScriptDefinitionManager::Set(CScriptDefinitionManager* c)
{
    PClass.Reset(c);
}
