// CGameScriptInterface::BeginLoadingMesh(const CCharString&) -- begin loading the graphic mesh selected from an object or creature definition
// Leaf: ?BeginLoadingMesh@CGameScriptInterface@@UBEXABVCCharString@@@Z
// Retail00894AA0 232bytes. Native object Graphic70 vs donor74; creature Graphic100 vs donor108.
// CGameDefinitionManager quarantined header is sizeof1/vptr4 inconsistent; singleton returns actual CDefinitionManager.
//44C6B0 definition manager singleton,8ABF80/8ABFF0 GetDef (propagated template names wrong),
//A24260 CMeshDataBank entry accessor (shared shape; not inventory ability), A23E40 IsLoaded,A256F0 BeginLoading.
// NF79 (round 7, q10974): the mesh is reached through the shared headers' const accessors: CMeshDataBank::PeekMeshInfo 0x00A24260
//   (?PeekMeshInfo@CMeshDataBank@@QBEPBVC3DMeshInfo@@K@Z, the landed self row; engine/CMeshDataBank.h PEEKINFO), then C3DMeshInfo::IsLoaded
//   0x00A23E40 / BeginLoading 0x00A256F0 (Ego_r.pdb + FableWin.pdb, both const; engine/C3DMeshInfo.h ISLOADED on the retail
//   CMeshDataBankEntry branch); was the stand-ins C3DMeshInfoMethods / CMeshDataBankMethods::GetMesh. The bank pointer is read before the
//   index (retail `mov edx,[ebx+4]` first). Other stand-ins (CDefinitionManagerMethods, the local CDefPointer, CGameScriptInterfaceMethods)
//   pre-existing.
// Header port (HP6, 2026-11-29; RHP5-7 package 3 self_madeup, gen_madeup.py): defined on the real class of
//   engine/CGameScriptInterface.h (declaration line 593, virtual, opt-in FABLE_RETAIL_NSCRIPT), the Ego_r.pdb / FableWin.pdb spelling.
//   Was ?BeginLoadingMesh@CGameScriptInterfaceMethods@@QBEXABVCCharString@@@Z (the local stand-in `struct CGameScriptInterfaceMethods:CGameScriptInterface {voi...`).
//   Body unchanged.
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x008ABF80 and 0x008ABFF0 are called under the home row's own name.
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
