#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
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


static unsigned long resources[4096], bank[512], resource[64], info[64], data[64], box[128];
static unsigned step, strings, indexValue;
static bool loaded;
static const char* current;
static CVertexShaderData* shaderData;
namespace NEngineInternal {
    CEngineResourceManager* GPResourceManager=reinterpret_cast<CEngineResourceManager*>(resources);
}
inline CCharString::CCharString(const char* name,long length)
{
    assert(!strings && length==-1);
    current=name;
    ++strings;
}
CCharString::~CCharString() { assert(strings==1); --strings; }
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CEnginePrimitiveRenderUtil::~CEnginePrimitiveRenderUtil() {}
CEnginePrimitiveManager::CEnginePrimitiveManager(CArray<CEngineScene*>& scenes) : SceneList(&scenes), Enable(false)
{
    assert(step++==0);
}
inline CEnginePrimitiveManager::~CEnginePrimitiveManager() {}
void CEnginePrimitiveManager::FrameStart() { assert(false); }
void CEnginePrimitiveManager::FrameEnd() { assert(false); }
void CEnginePrimitiveManager::RenderSubPrimitive(CEngineSubPrimitiveBase&,ERenderPassType) { assert(false); }
inline void CEnginePrimitiveManager::RenderBoundingVolume(CEngineSubPrimitiveBase&) { assert(false); }
ERendered CEnginePrimitiveManager::RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase&) { assert(false); return (ERendered)0; }
bool CEnginePrimitiveManager::PreloadPrimitive(CEngineInternalPrimitiveBase&,const C3DVector&,unsigned long) { assert(false);return false; }
void CEnginePrimitiveManager::Render2DPrimitive(CEngineInternalPrimitiveBase&,CEngineSubPrimitiveChain&,ESubPrimitiveType) { assert(false); }
void CEnginePrimitiveManager::RenderNonsortedPrimitives() { assert(false); }
void CEnginePrimitiveManager::AddStaticShadowData(CEngineInternalPrimitiveBase&,NEngineShadowRenderer::CShadowSceneContext&) { assert(false); }
CEnginePrimitiveManagerOcclusionBase::~CEnginePrimitiveManagerOcclusionBase() {}
void CEnginePrimitiveManagerOcclusionBase::RenderBoundingVolume(CEngineSubPrimitiveBase&) { assert(false); }
CVertexShader::CVertexShader() : Data(0) {}
CVertexShaderData::~CVertexShaderData() { assert(this==shaderData); shaderData=0; }
CCharString CShaderBase::GetDebugName() const { assert(false); return CCharString(""); }
CCharString CVertexShader::GetDebugName() const { assert(false); return CCharString(""); }
unsigned long CVertexShader::CountReferences() { return Data?Data->ReferenceCount:0; }
CVertexShader CShaderResource::GetVertexShader(const CCharString&) const
{
    assert(static_cast<const void*>(this)==resource && step++==1 && strings==1);
    assert(!strcmp(current,"VSHADER_STATIC_UNLIT"));
    CVertexShader result;
    result.Data=shaderData=new CVertexShaderData;
    result.Data->ReferenceCount=1;
    return result;
}
unsigned long CBankFile::FindIndexBySymbol(const CCharString&) const
{
    assert(static_cast<const void*>(this)==bank && step++==2 && strings==1);
    assert(!strcmp(current,"MESH_ENGINE_UNIT_BOX"));
    return indexValue;
}
#ifndef FABLE_TEST_BANK_PEEK
const C3DMeshInfo* CMeshDataBank::PeekStaticMesh(unsigned long index) const
{
    assert(static_cast<const void*>(this)==bank && index && index==indexValue && !strings);
    return reinterpret_cast<const C3DMeshInfo*>(info);
}
#endif
bool C3DMeshInfo::GetMesh(CCountedPointer<const C3DMesh2>& out,unsigned long lod,unsigned long flags) const
{
    assert(static_cast<const void*>(this)==info && step++==3 && !strings);
    assert(!out.Data && !out.Info && !lod && flags==1);
    if (loaded) out.Data=reinterpret_cast<const C3DMesh2*>(box);
    return loaded;
}
struct TestManager : CEnginePrimitiveManagerOcclusionBase {
    TestManager(CArray<CEngineScene*>& scenes) : CEnginePrimitiveManagerOcclusionBase(scenes) {}
    CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType) { assert(false);return 0; }
    void GetSupportedTypes(CEnginePrimitiveTypeList&) const { assert(false); }
    ERendered RenderPrimitive(CEngineInternalPrimitiveBase&,EEngineRenderLayer,CEngineSubPrimitiveChain&) { assert(false);return (ERendered)0; }
};
int main()
{
    resources[0x29c8/4]=reinterpret_cast<unsigned long>(resource);
    bank[0x380/4]=reinterpret_cast<unsigned long>(data);
    CArray<CEngineScene*> scenes;
    for(unsigned i=0;i<4096;++i) {
        const bool exists=(i&1)!=0;
        indexValue=(i>>1)%64;
        data[indexValue]=reinterpret_cast<unsigned long>(info);
        resources[6]=exists?reinterpret_cast<unsigned long>(bank):0;
        loaded=(i&128)!=0;
        step=0;
        {
            TestManager instance(scenes);
            const unsigned long* words=reinterpret_cast<const unsigned long*>(&instance);
            assert(!strings && step==(!exists?2u:indexValue?4u:3u));
            assert(words[1]==reinterpret_cast<unsigned long>(&scenes));
            assert(words[4]==reinterpret_cast<unsigned long>(shaderData) && shaderData->ReferenceCount==1);
            assert(words[5]==(exists && indexValue && loaded?reinterpret_cast<unsigned long>(box):0));
            assert(!words[6] && reinterpret_cast<const float*>(words)[7]==0.1f);
        }
        assert(!shaderData);
        data[indexValue]=0;
    }
    puts("00b90270_TEST PASS 4096 occlusion setups");
    return 0;
}
