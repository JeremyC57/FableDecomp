// CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>&) -- initialize the occlusion manager, shader, unit-box counted pointer and silhouette threshold; retail 00B90270, 274 bytes. Native RTTI COL/CHD for VT 012A3E14 proves the zero-offset chain OcclusionBase -> CEnginePrimitiveManager -> CEnginePrimitiveRenderUtil -> CBaseClassNonCopyable -> CBaseClass. PDB names the constructor and fields VertexShader +0x0c, UnitBox +0x14, SilhouetteTreshold +0x1c. The donor CEngineResourceManager header is retained under an alias; retail reads its shader resource at +0x29c8, while the donor layout differs. CMeshDataBank's donor MeshInfoBuffer is +0x404, but retail helper 00A24280 reads the native array at +0x380; the helper call view below records only that observed ABI. 00A5D5F0 returns CVertexShader by hidden result; 009CCDC0 is CBankFile::FindIndexBySymbol (confirmed exact-address source and PDB identity); 00A25E70 is C3DMeshInfo::GetMesh (PDB signature). The two CCharString values are retail literals.
// Leaf: ??0CEnginePrimitiveManagerOcclusionBase@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_CMESHDATABANK_PEEKSTATICANIMATED
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CEnginePrimitiveManagerOcclusionBase.h"

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)1)->GetVertexShader("VSHADER_STATIC_UNLIT");
    const CMeshDataBank* bank = NEngineInternal::GPResourceManager->PeekMeshBank((EMeshBankNo)2);
    if (bank) {
        unsigned long index = bank->FindIndexBySymbol("MESH_ENGINE_UNIT_BOX");
        if (index)
            bank->PeekStaticMesh(index)->GetMesh(UnitBox, 0, 1);
    }
    SilhouetteTreshold = 0.1f;
}
