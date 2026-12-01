#define FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29
#define FABLE_RETAIL_CGRAPHICINFO_DEFAULT_CTOR
// 00ba4c10 CEnginePrimitiveManagerStaticMeshesBase::PreloadPrimitive
// Leaf: ?PreloadPrimitive@CEnginePrimitiveManagerStaticMeshesBase@@UAE_NAAVCEngineInternalPrimitiveBase@@ABVC3DVector@@K@Z
// Flags: /Gr /d2inlT400
// Inline-budget: the mesh-detail lookup, level selection and mipmap computation all expand in the retail preloader.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_MESH_PRELOAD_CALLS_PASS30
#define FABLE_RETAIL_C3DMESHMATERIAL_MAPBANKINDICES
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_ORIGINAL_ACCESSORS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_APPROPRIATELOD
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_GETAPPROPRIATEMIPMAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_MESHRENDER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_C3DMESHINFO_LODERROR
#define FABLE_RETAIL_C3DMESH2_PRIMITIVES
#define FABLE_RETAIL_C3DPRIMITIVE2_RENDER
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT
#define FABLE_RETAIL_CGRAPHICINFO_GETWIDTH
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_MESHPRIMITIVE
#define FABLE_RETAIL_CMATRIX3X4
#include "engine/CEngineInternalPrimitiveMorphedStaticMesh.h"
#include "engine/CEnginePrimitiveManagerStaticMeshesBase.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/CGraphicInfo.h"
#include "engine/GFFloatToLongFloor.h"
#include "fable_assert.h"
#include "engine/CEnginePrimitiveManagerMeshBasePreload.inl"

bool CEnginePrimitiveManagerStaticMeshesBase::PreloadPrimitive(CEngineInternalPrimitiveBase& primitive_base, const C3DVector& cam_pos, unsigned long flags)
{
    CEngineInternalPrimitiveStaticMesh& primitive = static_cast<CEngineInternalPrimitiveStaticMesh&>(primitive_base);
    const CGraphicDataBank* graphic_bank = primitive.MeshInfo->PeekTextureBank();
    CEngineInternalPrimitiveMorphInfo* morph_info = primitive.GetMorphInfo();
    C3DVector center = primitive.MeshInfo->GetBoundingSphere().GetCenter();
    primitive.ObjectTransform.TransformPoint(center);
    float distance = (center - cam_pos).GetMagnitude();
    const C3DMeshInfo* mesh_info = primitive.MeshInfo;
    if ((flags & 4) && primitive.ShadowMeshInfo) {
        mesh_info = primitive.ShadowMeshInfo;
    }
    float radius = mesh_info->GetBoundingSphere().GetRadius() * primitive.Scale;
    unsigned long lod = GetAppropriateLOD(mesh_info, distance, radius, CEnginePrimitiveRenderUtil::GetLODErrorTolerance());
    CCountedPointer<const C3DMesh2> mesh;
    if (mesh_info->GetMesh(mesh, lod, 0)) {
        bool failed = false;
        if ((flags & 1) && lod < mesh_info->GetBestCurrentDetailLevel()) failed = true;
        unsigned long no_primitives = mesh->GetPrimitiveCount();
        for (unsigned long c_prim = 0; c_prim < no_primitives; ++c_prim) {
            C3DPrimitive2* mesh_prim = mesh->GetPrimitive(c_prim);
            for (unsigned long c_block = 0; c_block < mesh_prim->GetStaticBlockCount(); ++c_block) {
                long material_index = mesh_prim->GetStaticBlock(c_block)->GetMaterialIndex();
                const C3DMeshMaterial* material = mesh->GetMaterial(material_index);
                if (material->IsDegenerateTriangles()) continue;
                if (!material->GetDiffuseMapBankIndex()) continue;
                unsigned long mipmap = GetAppropriateMipmap(cam_pos, primitive.ObjectTransform, *mesh_prim, primitive.Scale, material, graphic_bank);
                if (material->GetDiffuseMapBankIndex())
                    PreloadDiffuseTexture(material, morph_info, mipmap, failed, graphic_bank);
                if (material->GetBumpMapBankIndex())
                    PreloadBumpTexture(material, morph_info, mipmap, failed, graphic_bank);
                if (material->GetReflectionMapBankIndex())
                    PreloadReflectionTexture(material, mipmap, failed, graphic_bank);
            }
        }
        return failed;
    }
    return true;
}

#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#include "engine/CCompositeSurfaceInfo.h"
#undef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#include "engine/CEngineTextureDecal.h"
#include "engine/CDateAndTime.h"
#include "engine/C3DMeshLODInfo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine/CArray.h"
#include "engine/CEngineFadeDistance.h"
static void check(bool v,int line) { if (!v) {fprintf(stderr,"Preload check %d\n",line);abort();} }
#define CHECK(v) check((v), __LINE__)
namespace NEngineInternal { CEnginePrimitiveRendererSharedData* GPPrimitiveRendererSharedData; }
const float DELTA_NOTIONAL_ZERO=.0001f;
unsigned char GTopBitInByteTable[256];
static unsigned serviceCalls,refDrops,morphCalls,meshRequests;
static const C3DMesh2* suppliedMesh;
static const C3DMeshInfo* selected;
static unsigned requestLOD,references;
static bool loaded;
static CCPPointerInfo* held;
static void FABLE_FASTCALL releaseMesh(void* object) { CHECK(object==suppliedMesh); ++refDrops; }
bool C3DMeshInfo::GetMesh(CCountedPointer<const C3DMesh2>& out, unsigned long level,unsigned long flags) const {
    if (flags==~0UL) {
        C3DMeshInfo* self=const_cast<C3DMeshInfo*>(this);
        if(!MeshData.IsNull()) {
            C3DMeshLODInfo* zero=0;
            for(unsigned i=0;i<4;++i) memcpy(&self->MeshData->LODMeshes[i],&zero,sizeof zero);
            CMeshData* none=0;memcpy(&self->MeshData,&none,sizeof none);
        }
        return false;
    }
    CHECK(out.Get()==0 && !flags); selected=this;requestLOD=level; ++meshRequests;
    CCPPointerInfo* lifetime=references ? new CCPPointerInfo(references-1,releaseMesh,(void*)suppliedMesh):0;
    if(references==2) held=lifetime;
    out.ShareData(loaded ? suppliedMesh : 0,lifetime); return loaded;
}
struct Call { unsigned type;const C3DMeshMaterial* material; unsigned long level;bool failed; };
static Call captured[40]; static unsigned willFail;
static const CGraphicDataBank* expectedBank;
static CEngineInternalPrimitiveMorphInfo* expectedMorph;
static void record(unsigned kind,const C3DMeshMaterial* m,unsigned long level,bool& failed,const CGraphicDataBank* b) {
    CHECK(b==expectedBank && serviceCalls<40);Call& c=captured[serviceCalls++];
    c.type=kind;c.material=m;c.level=level;c.failed=failed;if(willFail==kind)failed=true;
}
void FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(const C3DMeshMaterial* m,CEngineInternalPrimitiveMorphInfo* morph,unsigned long level,bool& failed,const CGraphicDataBank* b) { CHECK(morph==expectedMorph);record(1,m,level,failed,b); }
void FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(const C3DMeshMaterial* m,CEngineInternalPrimitiveMorphInfo* morph,unsigned long level,bool& failed,const CGraphicDataBank* b) { CHECK(morph==expectedMorph);record(2,m,level,failed,b); }
void FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::PreloadReflectionTexture(const C3DMeshMaterial* m,unsigned long level,bool& failed,const CGraphicDataBank* b) { record(3,m,level,failed,b); }
CEngineInternalPrimitiveMorphInfo* CEngineInternalPrimitiveMeshBase::GetMorphInfo(){++morphCalls;return expectedMorph;}
CEnginePrimitiveManagerStaticMeshesBase::CEnginePrimitiveManagerStaticMeshesBase(CArray<CEngineScene*>& scenes): CEnginePrimitiveManagerMeshBase(scenes) {}
CEnginePrimitiveManagerMeshBase::CEnginePrimitiveManagerMeshBase(CArray<CEngineScene*>& scenes): CEnginePrimitiveManagerOcclusionBase(scenes) {}
CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>& scenes):CEnginePrimitiveManager(scenes) {}
CEnginePrimitiveManager::CEnginePrimitiveManager(CArray<CEngineScene*>& scenes):SceneList(&scenes) {}
CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type,unsigned long):CEnginePersistentPrimitiveBase(type) {}
CEnginePersistentPrimitiveBase::CEnginePersistentPrimitiveBase(long) {}
template<class Object, class Field>
static void setField(Object& target, unsigned offset, const Field& value) {
    CHECK(offset+sizeof(value)<=sizeof(target));
    memcpy(reinterpret_cast<unsigned char*>(&target)+offset,&value,sizeof value);
}
static unsigned detailDepth, detailLevels;
static long resident;
static C3DMeshLODInfo residentMesh;
CMeshDataBankEntry::CMeshDataBankEntry(unsigned long index, CMeshDataBank* bank) : Bank(bank),Index(index) {}
C3DMeshInfo::C3DMeshInfo(unsigned long index,unsigned long,CMeshDataBank* bank) : CMeshDataBankEntry(index,bank) {
    BoundingSphere.Center=C3DVector(0,0,0); BoundingSphere.Radius=index?2.f:1.f;
    for(unsigned i=0;i<4;++i) {LODDataSizes[i]=i<detailLevels;LODErrors[i]=i<=detailDepth?0.f:10000.f;}
    if (resident>=0) {
        static CMeshData data;
        // Only nullness is inspected. Borrow the live LOD object and return it before teardown.
        C3DMeshLODInfo* ref=0;
        for(unsigned n=0;n<4;++n) memcpy(&data.LODMeshes[n],&ref,sizeof ref);
        ref=&residentMesh;memcpy(&data.LODMeshes[resident],&ref,sizeof ref);
        CMeshData* state=&data;memcpy(&MeshData,&state,sizeof state);
    }
}
class MeshBankFixture : public CMeshDataBank { unsigned long GetDataFormatVersion() { return 0; } };
static void scenario(unsigned i) {
    static MeshBankFixture meshBank,shadowMeshBank;
    static CGraphicDataBank bank,shadowBank;
    static CEnginePrimitiveRendererSharedData settings;
    static CArray<CEngineScene*> scenes;
    static CEnginePrimitiveManagerStaticMeshesBase manager(scenes);
    static CEngineInternalPrimitiveStaticMesh primitive;
    static C3DMesh2 mesh; static C3DPrimitive2 parts[2]; static C3DMeshMaterial material[5];
    static N3DPrimitive::CStaticBlock blocks[5];
    static CGraphicInfo graphics[2];
    const unsigned long flags=i%8;detailDepth=i%4; detailLevels=1+(i/3)%4;resident=(long)((i/7)%5)-1;
    const float distances[]={0,1,2,4,16,32,256,1024};const float factors[]={.5f,1,8,64,128,2048};
    const float distance=distances[i%8],factor=factors[(i/7)%6];const unsigned profile=i%4;
    loaded=i%9!=0;references=i%3;if(!references&&loaded)references=2;
    CGraphicDataBank* b=&bank;setField(meshBank,0x3d4,b);b=&shadowBank;setField(shadowMeshBank,0x3d4,b);
    C3DMeshInfo info(0,0,&meshBank),shadow(1,0,&shadowMeshBank);
    setField(graphics[1],6,(unsigned short)64);
    CGraphicInfo* start=graphics;CGraphicInfo* finish=graphics+2;setField(bank,0x1e0,start);setField(bank,0x1e4,finish);
    const unsigned long diffuse[]={1,0,~0UL,1,1},bump[]={0,1,1,0,1},reflection[]={0,1,0,1,1};
    for(int j=0;j<5;++j) {
        setField(material[j],16,diffuse[j]);setField(material[j],20,bump[j]);setField(material[j],24,reflection[j]);
        setField(material[j],43,j==4&&profile==2);setField(blocks[j],28,(long)j);
    }
    for(unsigned k=0;k<2;++k) {
        parts[k].BoundingSphere.Center=C3DVector(0,0,0);parts[k].BoundingSphere.Radius=1;parts[k].AverageTextureStretch=1;
        setField(parts[k],64,(unsigned long)(profile==1 ? 0 : k ? 2:3));
        N3DPrimitive::CStaticBlock* block=&blocks[k?3:0];setField(parts[k],68,block);
    }
    C3DPrimitive2* part=parts;C3DMeshMaterial* mat=material;
    setField(mesh,0x8c,mat);setField(mesh,0x90,(unsigned long)(profile?2:0));setField(mesh,0x94,part);
    NEngineInternal::GPPrimitiveRendererSharedData=&settings;
    settings.LODErrorTolerance=1;settings.LODVirtualScreenSizeFOVAdjusted=1;settings.MipmapSizeMultiplier=factor;
    const C3DMeshInfo* src=&info;setField(primitive,0x50,src);src=(i/5)%2 ? &shadow:0;setField(primitive,0x54,src);
    setField(primitive,0x58,1.f);primitive.ObjectTransform.Set(1,0,0,0,1,0,0,0,1,0,0,0);
    static CEngineInternalPrimitiveMorphInfo morph;
    expectedBank=&bank;expectedMorph=&morph;willFail=(i/4)%4;suppliedMesh=&mesh;
    serviceCalls=refDrops=morphCalls=meshRequests=0;held=0;selected=0;
    bool result=manager.PreloadPrimitive(primitive,C3DVector(distance,0,0),flags);
    unsigned long lod=0;while(lod+1<detailLevels && lod<detailDepth) ++lod;
    const bool useShadow=(flags&4)&&src;
    CHECK(meshRequests==1 && morphCalls==1 && selected==(useShadow?&shadow:&info) && requestLOD==lod);
    unsigned long best=resident>=0 && (unsigned long)resident<detailLevels ? (unsigned long)resident:~0UL;
    bool failed=(flags&1)&&lod<best;unsigned pos=0;
    if(loaded&&profile>=2) for(int j=0;j<5;++j) {
        if (!diffuse[j] || (j==4&&profile==2)) continue;
        unsigned mip=0;
        if (diffuse[j]==1 && distance>1) {
            long ratio=(long)floor(64.f*(distance-1)/factor);if(ratio>255)ratio=255;
            while(ratio>1){ratio/=2;++mip;}
        }
        for(unsigned k=1;k<4;++k) {
            if((k==2&&!bump[j])||(k==3&&!reflection[j])) continue;
            CHECK(pos<serviceCalls && captured[pos].type==k && captured[pos].material==material+j);
            CHECK(captured[pos].failed==failed && captured[pos].level==mip);
            if(willFail==k) failed=true;
            ++pos;
        }
    }
    CHECK(pos==serviceCalls && result==(loaded?failed:true)); CHECK(refDrops==(references==1?1u:0u));
    if(references==2) {CHECK(held && held->RefCount==1);delete held;}
    CCountedPointer<const C3DMesh2> empty;info.GetMesh(empty,0,~0UL);shadow.GetMesh(empty,0,~0UL);
    start=0;setField(bank,0x1e0,start);setField(bank,0x1e4,start);
}
int main() {
    for(unsigned n=0;n<256;++n){unsigned k=n,top=0;while(k>1){k>>=1;++top;}GTopBitInByteTable[n]=(unsigned char)top;}
    for(unsigned i=0;i<384;++i)scenario(i);
    puts("00ba4c10_TEST PASS");return 0;
}

// Test service definitions for the inherited rendering and resource interfaces.
// An unexpected virtual operation fails the fixture immediately.
void CEnginePrimitiveManagerStaticMeshesBase::AddStaticShadowData(CEngineInternalPrimitiveBase &, NEngineShadowRenderer::CShadowSceneContext &) { abort(); }
void CEnginePrimitiveManager::RenderNonsortedPrimitives() { abort(); }
void CEnginePrimitiveManager::Render2DPrimitive(CEngineInternalPrimitiveBase &, CEngineSubPrimitiveChain &, ESubPrimitiveType) { abort(); }
ERendered CEnginePrimitiveManagerStaticMeshesBase::RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase &) { abort(); }
ERendered CEnginePrimitiveManagerStaticMeshesBase::RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &) { abort(); }
void CEnginePrimitiveManagerOcclusionBase::RenderBoundingVolume(CEngineSubPrimitiveBase &) { abort(); }
void CEnginePrimitiveManagerStaticMeshesBase::RenderSubPrimitive(CEngineSubPrimitiveBase &, ERenderPassType) { abort(); }
void CEnginePrimitiveManager::FrameEnd() { abort(); }
void CEnginePrimitiveManagerStaticMeshesBase::FrameStart() { abort(); }
void CEnginePrimitiveManagerStaticMeshesBase::GetSupportedTypes(CEnginePrimitiveTypeList &)const { abort(); }
CEngineInternalPrimitiveBase * CEnginePrimitiveManagerStaticMeshesBase::CreateInternalPrimitive(EEnginePrimitiveType) { abort(); }
CPixelShader::CPixelShader() {}
CEnginePrimitiveManagerStaticMeshesBase::~CEnginePrimitiveManagerStaticMeshesBase() {}
void CEnginePrimitiveManager::AddStaticShadowData(CEngineInternalPrimitiveBase &, NEngineShadowRenderer::CShadowSceneContext &) { abort(); }
bool CEnginePrimitiveManager::PreloadPrimitive(CEngineInternalPrimitiveBase &, C3DVector const &, unsigned long) { abort(); }
ERendered CEnginePrimitiveManager::RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase &) { abort(); }
void CEnginePrimitiveManager::RenderSubPrimitive(CEngineSubPrimitiveBase &, ERenderPassType) { abort(); }
void CEnginePrimitiveManager::FrameStart() { abort(); }
CEnginePrimitiveManagerMeshBase::~CEnginePrimitiveManagerMeshBase() {}
CEnginePrimitiveManagerOcclusionBase::~CEnginePrimitiveManagerOcclusionBase() {}
void CEnginePrimitiveManager::RenderBoundingVolume(CEngineSubPrimitiveBase &) { abort(); }
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CEnginePrimitiveRenderUtil::~CEnginePrimitiveRenderUtil() {}
CEnginePrimitiveManager::~CEnginePrimitiveManager() {}
CEngineInternalPrimitiveOcclusionBase * CEngineInternalPrimitiveBase::GetAsOcclusionPrimitive() { abort(); }
bool CEngineInternalPrimitiveBase::GetMeshEffect(CIVCountedPointer<CEngineMeshEffect> &)const { abort(); }
void CEngineInternalPrimitiveBase::SetMeshEffect(CIVCountedPointer<CEngineMeshEffect> const &) { abort(); }
void CEngineInternalPrimitiveBase::SetPosition(CEnginePrimitivePosition const &) { abort(); }
void CEngineInternalPrimitiveBase::SetAnimation(CEnginePrimitiveAnimation const &) { abort(); }
bool CEngineInternalPrimitiveBase::SetObjectTransform(CMatrix3x4 const &) { abort(); }
bool CEngineInternalPrimitiveBase::GetObjectTransform(CMatrix3x4 &)const { abort(); }
bool CEngineInternalPrimitiveBase::IsInsideFrustum(CEngineCamera const &, bool) { abort(); }
bool CEngineInternalPrimitiveBase::GetBoundingSphereRadiusWorldSpace(float &) { abort(); }
bool CEngineInternalPrimitiveBase::GetBoundingSphereWorldSpace(C3DBoundingSphere &) { abort(); }
bool CEngineInternalPrimitiveBase::GetBoundingBoxWorldSpace(C3DBoundingBox &) { abort(); }
bool CEngineInternalPrimitiveBase::GetBoundingBoxTransform(CMatrix3x4 &) { abort(); }
bool CEngineInternalPrimitiveBase::GetWorldPosition(C3DVector &) { abort(); }
void CEngineInternalPrimitiveBase::PostRender() { abort(); }
CEngineFadeDistance CEngineInternalPrimitiveBase::GetFadeDistance()const { abort(); }
CEnginePersistentPrimitiveBase * CEngineInternalPrimitiveBase::GetChildPrimitive(unsigned long) { abort(); }
void CEngineInternalPrimitiveBase::ClearAllChildPrimitives() { abort(); }
void CEngineInternalPrimitiveBase::ClearChildPrimitive(unsigned long) { abort(); }
void CEngineInternalPrimitiveBase::GetChildPrimitiveHandle(unsigned long, CEnginePrimitiveHandle &) { abort(); }
void CEngineInternalPrimitiveBase::SetChildPrimitive(unsigned long, CEnginePrimitiveHandle &, CEnginePrimitive const &, unsigned long) { abort(); }
void CEngineInternalPrimitiveBase::SetChildPrimitive(unsigned long, CEnginePrimitive const &, unsigned long) { abort(); }
unsigned long CEngineInternalPrimitiveBase::AddChildPrimitive(CEnginePrimitive const &, unsigned long) { abort(); }
void CEngineInternalPrimitiveBase::Update(CEnginePrimitive const &, unsigned long) { abort(); }
bool CEngineInternalPrimitiveBase::WasRendered()const { abort(); }
void CEngineInternalPrimitiveBase::NotifyReleased(CEnginePrimitiveHandle const &) { abort(); }
void CEngineInternalPrimitiveBase::CollectStats(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > > &, EEnginePrimitiveStatIndex, unsigned long)const { abort(); }
void CIVCountedPointeeBase::Delete()const { abort(); }
CEngineSceneGridPos::CEngineSceneGridPos() {}
CEngineFadeDistance::CEngineFadeDistance() {}
CEngineInternalPrimitiveBase::~CEngineInternalPrimitiveBase() {}
bool CEnginePersistentPrimitiveBase::WasRendered()const { abort(); }
void CEnginePersistentPrimitiveBase::NotifyReleased(CEnginePrimitiveHandle const &) { abort(); }
CEnginePersistentPrimitiveBase::~CEnginePersistentPrimitiveBase() {}
void CMeshDataBankEntry::FreeDeviceSpecificResources() { abort(); }
CMeshDataBankEntry::~CMeshDataBankEntry() {}
CEngineInternalPrimitiveStaticMesh::~CEngineInternalPrimitiveStaticMesh() {}
CGraphicDataBank::~CGraphicDataBank() {}
bool CEngineInternalPrimitiveStaticMesh::GetTransformFrameEnd(CMatrix3x4 &)const { abort(); }
bool CEngineInternalPrimitiveStaticMesh::GetTransformFrameStart(CMatrix3x4 &)const { abort(); }
CEngineRenderInfoMeshBase const * CEngineInternalPrimitiveStaticMesh::PeekRenderInfoMeshBase()const { abort(); }
void CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo(EEngineOcclusionLayer) { abort(); }
void CEngineInternalPrimitiveStaticMesh::SetPosition(CEnginePrimitivePosition const &) { abort(); }
bool CEngineInternalPrimitiveStaticMesh::SetObjectTransform(CMatrix3x4 const &) { abort(); }
bool CEngineInternalPrimitiveStaticMesh::GetObjectTransform(CMatrix3x4 &)const { abort(); }
bool CEngineInternalPrimitiveStaticMesh::IsInsideFrustum(CEngineCamera const &, bool) { abort(); }
bool CEngineInternalPrimitiveStaticMesh::GetBoundingSphereWorldSpace(C3DBoundingSphere &) { abort(); }
bool CEngineInternalPrimitiveStaticMesh::GetBoundingBoxWorldSpace(C3DBoundingBox &) { abort(); }
bool CEngineInternalPrimitiveStaticMesh::GetBoundingBoxTransform(CMatrix3x4 &) { abort(); }
bool CEngineInternalPrimitiveStaticMesh::GetWorldPosition(C3DVector &) { abort(); }
void CEngineInternalPrimitiveStaticMesh::Update(CEnginePrimitive const &, unsigned long) { abort(); }
bool CEngineInternalPrimitiveMeshBase::GetTransformFrameEnd(CMatrix3x4 &)const { abort(); }
bool CEngineInternalPrimitiveMeshBase::GetTransformFrameStart(CMatrix3x4 &)const { abort(); }
CEngineInternalPrimitiveOcclusionBase::~CEngineInternalPrimitiveOcclusionBase() {}
CEngineInternalPrimitiveMeshBase::~CEngineInternalPrimitiveMeshBase() {}
CCharString CBankFile::GetEnumerationType(unsigned long)const { abort(); }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { abort(); }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { abort(); }
void CBankFile::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { abort(); }
void CBankFile::NotifyPostEntriesLoaded() { abort(); }
void CBankFile::NotifyEntryRemoved(unsigned long) { abort(); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { abort(); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { abort(); }
void CBankFile::NotifyBankOpened() { abort(); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { abort(); }
unsigned long CBankFile::AdjustUpdateEntries() { abort(); }
void CBankFile::Update() { abort(); }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { abort(); }
void CBankFile::Close() { abort(); }
void CBankFile::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { abort(); }
bool CBankFile::OpenFileReadOnly(CWideString const &, unsigned long) { abort(); }
void CBankFile::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { abort(); }
bool CBankFile::OpenReadOnly(CCharString const &, unsigned long) { abort(); }
bool CGraphicDataBank::IsUsingSurfaces()const { abort(); }
unsigned long CGraphicDataBank::GetGraphicMaxHeight(unsigned long)const { abort(); }
unsigned long CGraphicDataBank::GetGraphicMaxWidth(unsigned long)const { abort(); }
unsigned long CGraphicDataBank::GetGraphicFrameHeight(unsigned long, unsigned long)const { abort(); }
unsigned long CGraphicDataBank::GetGraphicFrameWidth(unsigned long, unsigned long)const { abort(); }
unsigned long CGraphicDataBank::GetNoFramesInGraphic(unsigned long)const { abort(); }
void CGraphicDataBank::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { abort(); }
void CGraphicDataBank::NotifyEntryRemoved(unsigned long) { abort(); }
void CGraphicDataBank::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { abort(); }
void CGraphicDataBank::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { abort(); }
void CGraphicDataBank::NotifyBankOpened() { abort(); }
void CGraphicDataBank::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { abort(); }
unsigned long CGraphicDataBank::GetDataFormatVersion() { abort(); }
void CGraphicDataBank::Close() { abort(); }
void CBankFileAsync::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { abort(); }
bool CBankFileAsync::OpenFileReadOnly(CWideString const &, unsigned long) { abort(); }
void CBankFileAsync::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { abort(); }
bool CBankFileAsync::OpenReadOnly(CCharString const &, unsigned long) { abort(); }
CResourceBank::CResourceBank() {}
CCharString::CCharString() {}
CCharString::~CCharString() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBankFile::~CBankFile() {}
void CBankFileAsync::Close() { abort(); }
CBankFileAsync::~CBankFileAsync() {}
unsigned long CPixelShader::CountReferences() { abort(); }
CCharString CPixelShader::GetDebugName()const { abort(); }
CCharString CShaderBase::GetDebugName()const { abort(); }
CBaseClass::CBaseClass() {}
CResourceBank::~CResourceBank() {}
bool CResourceList::HandleFailedAllocation(unsigned long) { abort(); }
CResource::CResource() {}
CResourceList::~CResourceList() {}
CFailedAllocationHandler::~CFailedAllocationHandler() {}
CBaseClass::~CBaseClass() {}
void CResource::ResetDebugMemoryInUse() { abort(); }
unsigned long CResource::GetDebugMemoryInUse()const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
bool CResource::CanAbortResourceLoad(long)const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::IsResourceLoaded()const { abort(); }
unsigned long CResource::GetUnloadableMemory()const { abort(); }
bool CResource::UnloadResource() { abort(); }
CResource::~CResource() {}
