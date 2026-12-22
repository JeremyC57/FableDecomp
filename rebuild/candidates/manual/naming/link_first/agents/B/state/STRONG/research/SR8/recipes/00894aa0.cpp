// Leaf: ?BeginLoadingMesh@CGameScriptInterface@@UBEXABVCCharString@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKINFO
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingObjectDef.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CWorld.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"

void CGameScriptInterface::BeginLoadingMesh(const CCharString& name) const
{
    CDefPointer<const CThingObjectDef> object_def;
    CDefPointer<const CThingCreatureDef> creature_def;
    const CEngineGraphic* graphic;
    if (CGameDefinitionManager::Get().GetDef(name, &object_def))
        graphic = &object_def->Graphic;
    else if (CGameDefinitionManager::Get().GetDef(name, &creature_def))
        graphic = &creature_def->Graphic;
    else
        return;
    if (graphic && (graphic->Type == 4 || graphic->Type == 5)) {
        const CMeshDataBank* bank = World->PMainMeshBank_Data;
        const C3DMeshInfo* mesh = bank->PeekMeshInfo(graphic->BankIndex);
        if (!mesh->IsLoaded())
            mesh->BeginLoading((unsigned long)-1, false, false);
    }
}
