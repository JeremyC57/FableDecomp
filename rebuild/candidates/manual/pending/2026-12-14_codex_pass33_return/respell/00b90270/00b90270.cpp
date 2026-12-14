// Leaf: ??0CEnginePrimitiveManagerOcclusionBase@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT_PROTECTED
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_PEEKMESHBANK
#define FABLE_RETAIL_EMESHBANKNO_ENUMERATORS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_COPYCTOR
#define FABLE_RETAIL_CSHADERBASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_FINDINDEX
#define FABLE_RETAIL_CMESHDATABANK_PEEKSTATICANIMATED
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#include "fable_string.h"
#include "engine/CEnginePrimitiveManagerOcclusionBase.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }

CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)1)
        ->GetVertexShader("VSHADER_STATIC_UNLIT");
    const CMeshDataBank* bank = NEngineInternal::GPResourceManager->PeekMeshBank(ENGINE_MESH_BANK_NO);
    if (bank) {
        unsigned long index = bank->FindIndexBySymbol("MESH_ENGINE_UNIT_BOX");
        if (index)
            bank->PeekStaticMesh(index)->GetMesh(UnitBox, 0, 1);
    }
    SilhouetteTreshold = 0.1f;
}
