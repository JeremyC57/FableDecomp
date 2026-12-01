#define FABLE_RETAIL_CENGINE_OVERRIDES
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTOR_PASS30
#define FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29
#define FABLE_RETAIL_CGRAPHICINFO_DEFAULT_CTOR
// 00bd2360 CEnginePrimitiveManagerAnimatedMeshesBase::PreloadPrimitive
// Leaf: ?PreloadPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@UAE_NAAVCEngineInternalPrimitiveBase@@ABVC3DVector@@K@Z
// Flags: /Gr /d2inlT400
// Inline-budget: the mesh-detail lookup, level selection and mipmap computation all expand in the retail preloader.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_ANIMATED_MESH_PRELOAD_PASS30
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_X_THEN_YZ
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
#include "engine/CEnginePrimitiveManagerAnimatedMeshesBase.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/CGraphicInfo.h"
#include "engine/GFFloatToLongFloor.h"
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_ANIMATED_MESH_PRELOAD_PASS30
#include "engine/CEngine.h"
#include "fable_assert.h"
#include "engine/CEnginePrimitiveManagerMeshBasePreload.inl"


bool CEnginePrimitiveManagerAnimatedMeshesBase::PreloadPrimitive(
    CEngineInternalPrimitiveBase& primitive_base, const C3DVector& cam_pos, unsigned long flags)
{
    CEngineInternalPrimitiveAnimatedMesh& primitive = static_cast<CEngineInternalPrimitiveAnimatedMesh&>(primitive_base);
    CMatrix3x4 obj_transform;
    primitive.CalcInterpolatedObjectTransform(obj_transform, 1.0f, true);
    C3DVector center = primitive.MeshInfo->GetBoundingSphere().GetCenter();
    obj_transform.TransformPoint(center);
    float distance = (center - cam_pos).GetMagnitude();
    float radius = primitive.MeshInfo->GetBoundingSphere().GetRadius() * primitive.Scale;
    unsigned long lod = GetAppropriateLOD(primitive.MeshInfo, distance, radius,
                                           CEnginePrimitiveRenderUtil::GetCharacterLODErrorTolerance());
    CCountedPointer<const C3DMesh2> mesh;
    unsigned long get_flags = 0;
    if (lod + 1 < primitive.MeshInfo->GetBestCurrentDetailLevel()) {
        get_flags |= 0x20;
        if ((flags & 2) && distance < NEngineInternal::GPEngine->GetActorRadius())
            NEngineInternal::GPEngine->SetActorsLoading();
    }
    if (primitive.MeshInfo->GetMesh(mesh, lod, get_flags)) {
        bool failed = false;
        if (flags & 1) {
            if (lod < primitive.MeshInfo->GetBestCurrentDetailLevel())
                failed = true;
        }
        unsigned long no_primitives = mesh->GetPrimitiveCount();
        for (unsigned long c_prim = 0; c_prim < no_primitives; ++c_prim) {
            C3DPrimitive2* mesh_prim = mesh->GetPrimitive(c_prim);
            const C3DMeshMaterial* material = mesh->GetMaterial(mesh_prim->GetMaterialIndex());
            const CGraphicDataBank* graphic_bank = primitive.MeshInfo->PeekTextureBank();
            CMatrix3x4 obj_transform;
            primitive.CalcInterpolatedObjectTransform(obj_transform, 1.0f, true);
            unsigned long mipmap = GetAppropriateMipmap(cam_pos, obj_transform, *mesh_prim, primitive.Scale, material, graphic_bank);
            CEngineInternalPrimitiveMorphInfo* morph_info = primitive.GetMorphInfo();
            if (material->GetDiffuseMapBankIndex())
                PreloadDiffuseTexture(material, morph_info, mipmap, failed, graphic_bank);
            if (material->GetBumpMapBankIndex())
                PreloadBumpTexture(material, morph_info, mipmap, failed, graphic_bank);
            if (material->GetReflectionMapBankIndex())
                PreloadReflectionTexture(material, mipmap, failed, graphic_bank);
        }
        return failed;
    }
    return true;
}

#include "engine/CRGBFloatColour.h"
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
namespace NEngineInternal { CEnginePrimitiveRendererSharedData* GPPrimitiveRendererSharedData; CEngine* GPEngine; }
const float DELTA_NOTIONAL_ZERO=.0001f;
unsigned char GTopBitInByteTable[256];
static unsigned serviceCalls,refDrops,morphCalls,meshRequests;
static const C3DMesh2* suppliedMesh;
static const C3DMeshInfo* selected;
static unsigned requestLOD,requestFlags,references,transformCalls;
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
    CHECK(out.Get()==0); requestFlags=flags; selected=this;requestLOD=level; ++meshRequests;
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
CEnginePrimitiveManagerAnimatedMeshesBase::CEnginePrimitiveManagerAnimatedMeshesBase(CArray<CEngineScene*>& scenes): CEnginePrimitiveManagerMeshBase(scenes) {}
CEnginePrimitiveManagerMeshBase::CEnginePrimitiveManagerMeshBase(CArray<CEngineScene*>& scenes): CEnginePrimitiveManagerOcclusionBase(scenes) {}
CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>& scenes):CEnginePrimitiveManager(scenes) {}
CEnginePrimitiveManager::CEnginePrimitiveManager(CArray<CEngineScene*>& scenes):SceneList(&scenes) {}
CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type,unsigned long):CEnginePersistentPrimitiveBase(type) {}
CEnginePersistentPrimitiveBase::CEnginePersistentPrimitiveBase(long) {}

CEngineInternalPrimitiveAnimatedMesh::CEngineInternalPrimitiveAnimatedMesh():CEngineInternalPrimitiveMeshBase(ENGINE_PRIMITIVE_ANIMATING_MESH,10) {}
void CEngineInternalPrimitiveAnimatedMesh::CalcInterpolatedObjectTransform(CMatrix3x4& matrix,float alpha,bool interpolate) const {
    CHECK(alpha==1.f && interpolate);
    ++transformCalls;
    matrix.Set(1,0,0,0,1,0,0,0,1,0,0,0);
}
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

class AnimatedFixture : public CEngineInternalPrimitiveAnimatedMesh { const CEngineRenderInfoMeshBase* PeekRenderInfoMeshBase()const { abort(); } };
static void scenario(unsigned n) {
    static MeshBankFixture meshBank;
    static CGraphicDataBank bank;
    static CEngine engine;
    static CEnginePrimitiveRendererSharedData settings;
    static CArray<CEngineScene*> scenes;
    static CEnginePrimitiveManagerAnimatedMeshesBase manager(scenes);
    static AnimatedFixture primitive;
    static C3DMesh2 mesh;
    static C3DPrimitive2 parts[5];
    static C3DMeshMaterial materials[5];
    static CGraphicInfo graphics[2];
    static CEngineInternalPrimitiveMorphInfo morph;
    unsigned long flags=n%4;
    unsigned long partCount=(n/4)%6;
    detailDepth=(n/7)%4; detailLevels=1+(n/11)%4;resident=(long)((n/13)%5)-1;
    const float distances[]={0,1,2,4,16,32,256,1024};
    const float factors[]={.5f,1,8,64,128,2048};
    float distance=distances[(n/3)%8],factor=factors[(n/7)%6];
    loaded=n%9!=0; references=n%3; if(!references && loaded)references=2;
    CGraphicDataBank* b=&bank;setField(meshBank,0x3d4,b);
    C3DMeshInfo info(0,0,&meshBank);
    setField(graphics[1],6,(unsigned short)64);
    CGraphicInfo* start=graphics;CGraphicInfo* finish=graphics+2;
    setField(bank,0x1e0,start);setField(bank,0x1e4,finish);
    const unsigned long diffuse[]={1,0,~0UL,1,1},bump[]={0,1,1,0,1},reflection[]={0,1,0,1,1};
    for(unsigned j=0;j<5;++j) {
        setField(materials[j],16,diffuse[j]);setField(materials[j],20,bump[j]);setField(materials[j],24,reflection[j]);
        parts[j].MaterialIndex=(long)j;parts[j].BoundingSphere.Center=C3DVector(0,0,0);parts[j].BoundingSphere.Radius=1;parts[j].AverageTextureStretch=1;
    }
    C3DPrimitive2* part=parts;C3DMeshMaterial* mat=materials;
    setField(mesh,0x8c,mat);setField(mesh,0x90,partCount);setField(mesh,0x94,part);
    NEngineInternal::GPPrimitiveRendererSharedData=&settings;NEngineInternal::GPEngine=&engine;
    settings.CharacterLODErrorTolerance=1;settings.LODVirtualScreenSizeFOVAdjusted=1;settings.MipmapSizeMultiplier=factor;
    setField(engine,0x34,16.f); bool initial=(n%17==0);setField(engine,0x38,initial);
    const C3DMeshInfo* src=&info;setField(primitive,0x50,src);setField(primitive,0x58,1.f);
    expectedBank=&bank;expectedMorph=&morph;willFail=(n/4)%4;suppliedMesh=&mesh;
    serviceCalls=refDrops=morphCalls=meshRequests=transformCalls=0;held=0;selected=0;
    bool result=manager.PreloadPrimitive(primitive,C3DVector(distance,0,0),flags);
    unsigned long lod=0;while(lod+1<detailLevels && lod<detailDepth) ++lod;
    unsigned long best=resident>=0 && (unsigned long)resident<detailLevels ? (unsigned long)resident:~0UL;
    bool loadBest=lod+1<best;
    CHECK(meshRequests==1 && selected==&info && requestLOD==lod && requestFlags==(loadBest?32u:0u));
    CHECK(transformCalls==1+(loaded?partCount:0) && morphCalls==(loaded?partCount:0));
    bool actual=false;memcpy(&actual,reinterpret_cast<const unsigned char*>(&engine)+0x38,sizeof actual);
    CHECK(actual==(initial || (loadBest && (flags&2) && distance<16)));
    bool failed=(flags&1)&&lod<best;unsigned pos=0;
    if(loaded)for(unsigned j=0;j<partCount;++j) {
        unsigned mip=0;
        if(diffuse[j]==1 && distance>1) {
            long ratio=(long)floor(64.f*(distance-1)/factor);if(ratio>255)ratio=255;
            while(ratio>1){ratio/=2;++mip;}
        }
        for(unsigned k=1;k<4;++k) {
            if((k==1&&!diffuse[j])||(k==2&&!bump[j])||(k==3&&!reflection[j]))continue;
            CHECK(pos<serviceCalls && captured[pos].type==k && captured[pos].material==materials+j);
            CHECK(captured[pos].failed==failed && captured[pos].level==mip);
            if(willFail==k)failed=true;
            ++pos;
        }
    }
    CHECK(pos==serviceCalls && result==(loaded?failed:true)); CHECK(refDrops==(references==1?1u:0u));
    if(references==2){CHECK(held && held->RefCount==1);delete held;}
    CCountedPointer<const C3DMesh2> empty;info.GetMesh(empty,0,~0UL);
    start=0;setField(bank,0x1e0,start);setField(bank,0x1e4,start);
}
int main() {
    for(unsigned n=0;n<256;++n){unsigned k=n,top=0;while(k>1){k>>=1;++top;}GTopBitInByteTable[n]=(unsigned char)top;}
    for(unsigned n=0;n<768;++n)scenario(n);
    puts("00bd2360_TEST PASS");return 0;
}

// Test service definitions for the inherited rendering and resource interfaces.
// An unexpected virtual operation fails the fixture immediately.
void CEnginePrimitiveManager::RenderNonsortedPrimitives() { abort(); }
void CEnginePrimitiveManager::Render2DPrimitive(CEngineInternalPrimitiveBase &, CEngineSubPrimitiveChain &, ESubPrimitiveType) { abort(); }
void CEnginePrimitiveManagerOcclusionBase::RenderBoundingVolume(CEngineSubPrimitiveBase &) { abort(); }
void CEnginePrimitiveManager::FrameEnd() { abort(); }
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
CGraphicDataBank::~CGraphicDataBank() {}
void CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo(EEngineOcclusionLayer) { abort(); }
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
ERendered CEnginePrimitiveManagerAnimatedMeshesBase::RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase &) { abort(); }
ERendered CEnginePrimitiveManagerAnimatedMeshesBase::RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &) { abort(); }
void CEnginePrimitiveManagerAnimatedMeshesBase::RenderSubPrimitive(CEngineSubPrimitiveBase &, ERenderPassType) { abort(); }
void CEnginePrimitiveManagerAnimatedMeshesBase::FrameStart() { abort(); }
void CEnginePrimitiveManagerAnimatedMeshesBase::GetSupportedTypes(CEnginePrimitiveTypeList &)const { abort(); }
CEngineInternalPrimitiveBase * CEnginePrimitiveManagerAnimatedMeshesBase::CreateInternalPrimitive(EEnginePrimitiveType) { abort(); }
CEnginePrimitiveManagerAnimatedMeshesBase::~CEnginePrimitiveManagerAnimatedMeshesBase() {}
void CEngineInternalPrimitiveAnimatedMesh::InitialiseSimulation(C3DMeshInfo const *, C3DMesh2 const &) { abort(); }
CEngine::CEngine() {}
CEngine::~CEngine() {}
bool CEngine::OnPostDeviceReset() { abort(); }
void CEngine::OnPreDeviceReset() { abort(); }
void CEngine::Uninitialise() { abort(); }
CRGBFloatColour const CEngine::PeekGlobalAmbientColour()const { abort(); }
CRGBFloatColour const CEngine::PeekGlobalDiffuseColour()const { abort(); }
void CEngine::RenderColorFilteredQuad(float, float, C4DVector const &, float, float, CTexture *) { abort(); }
void CEngine::OverrideSnow(float) { abort(); }
void CEngine::OverrideRain(float) { abort(); }
bool CEngine::Is2DSceneRenderingEnabled() { abort(); }
void CEngine::Enable2DSceneRendering(bool) { abort(); }
bool CEngine::Is3DSceneRenderingEnabled() { abort(); }
void CEngine::Enable3DSceneRendering(bool) { abort(); }
void CEngine::ReallocateShadowBuffer() { abort(); }
bool CEngine::DeallocateShadowBuffer() { abort(); }
CGPUScratchBufferTextureManager * CEngine::GetScratchBufferTextureManager() { abort(); }
CMovableResourceMemoryPool * CEngine::GetAnimationMemoryPool() { abort(); }
CMovableResourceMemoryPool * CEngine::GetLoadingMemoryPool() { abort(); }
void CEngine::FreeTextureFromEngineResourcePools(CTexture *) { abort(); }
CTexture * CEngine::AllocateTextureFromEngineResourcePools(unsigned long, C2DExtentsI const &, long, CPixelFormat const &) { abort(); }
void CEngine::SetRenderTargetTexture(CTexture const *) { abort(); }
void CEngine::Set2DPrimitiveLightingParameters(C3DVector const &, CRGBFloatColour const &, CRGBFloatColour const &, CRGBFloatColour const &) { abort(); }
void CEngine::SetGlobalLightingParameters(C3DVector const &, CRGBFloatColour const &, CRGBFloatColour const &, CRGBFloatColour const &) { abort(); }
void CEngine::EnableDebugOverlay(long, bool, bool) { abort(); }
void CEngine::UpdateDebugOverlay(long, CRGBColour const *, C2DBoxI const &) { abort(); }
void CEngine::SetSeaBodyToRender(CCharString) { abort(); }
void CEngine::SetSpotlightShadowMode(bool) { abort(); }
void CEngine::SetScreenColourFilter(CEngineColourFilterSettings const &) { abort(); }
void CEngine::UpdateTextureMorphCache(CArray<CEngineTextureMorph> const &, bool, float, std::set<long, std::less<long>, std::allocator<long> > const *) { abort(); }
bool CEngine::IsPreloaded()const { abort(); }
void CEngine::ChangeCameraAngle() { abort(); }
void CEngine::CutsceneAddCameraAngle(CCamera const &) { abort(); }
void CEngine::CutscenePreload(bool, bool) { abort(); }
void CEngine::StartNewScene(unsigned long, float) { abort(); }
void CEngine::ReloadLocalDetailDefs() { abort(); }
void CEngine::SetLandscapeDebugTintColour(long, CRGBColour) { abort(); }
void CEngine::SetStaticMapFileForUse(CWideString const &) { abort(); }
bool CIEngine::IsActive()const { abort(); }
void CIEngine::OnDeactivate() { abort(); }
void CEngine::OnActivate() { abort(); }
void CEngine::AreaChanged(C2DBoxI const &) { abort(); }
void CEngine::SetMapVisibility(long, bool) { abort(); }
void CEngine::SetMapVisibilityAllMaps(bool) { abort(); }
void CEngine::SetMapAsUnloaded(long) { abort(); }
void CEngine::SetMapAsLoaded(long) { abort(); }
void CEngine::RemoveMap(long) { abort(); }
void CEngine::AddMap(long, long) { abort(); }
void CEngine::CloseStaticMapFile() { abort(); }
void CEngine::UpdateStaticMap(long, CCharString const &, unsigned long, long) { abort(); }
bool CEngine::IsStaticMapNeedingUpdate(long, CCharString const &, unsigned long)const { abort(); }
void CEngine::StartStaticMapUpdatePass(CWideString const &, long, CStaticMapGenerationVisibiilityInfo const &, CArray<CCharString> const &) { abort(); }
long CEngine::GetStaticMapUpdatePassCount() { abort(); }
unsigned long CEngine::AddCustomMorphTexture(CTexture &, CCharString const &)const { abort(); }
C3DAnimationInfo const * CEngine::GetEditorAnimation(CWideString const &)const { abort(); }
void CEngine::ProcessPrimitiveStats(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > > const &, EEnginePrimitiveStatIndex, unsigned long &, CArray<CCharString> &)const { abort(); }
void CEngine::CollectPrimitiveStatsForArea(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > > &, C2DBoxF const &, EEnginePrimitiveStatIndex, unsigned long)const { abort(); }
void CEngine::SetAttachedPrimitive(CEnginePrimitiveHandle &, CEnginePrimitive const &, CEnginePrimitiveAttachmentInfo const &, CEnginePrimitiveHandle const &, long, unsigned long) { abort(); }
void CEngine::ClearAllChildPrimitives(CEnginePrimitiveHandle &) { abort(); }
void CEngine::ClearChildPrimitive(CEnginePrimitiveHandle &, unsigned long) { abort(); }
void CEngine::GetChildPrimitiveHandle(CEnginePrimitiveHandle &, unsigned long, CEnginePrimitiveHandle &) { abort(); }
void CEngine::SetChildPrimitive(CEnginePrimitiveHandle &, unsigned long, CEnginePrimitive const &, unsigned long) { abort(); }
void CEngine::SetChildPrimitive(CEnginePrimitiveHandle &, unsigned long, CEnginePrimitiveHandle &, CEnginePrimitive const &, unsigned long) { abort(); }
unsigned long CEngine::AddChildPrimitive(CEnginePrimitiveHandle &, CEnginePrimitive const &, unsigned long) { abort(); }
void CEngine::SetPrimitivePosition(CEnginePrimitiveHandle &, CEnginePrimitivePosition const &) { abort(); }
void CEngine::SetPrimitiveAnimation(CEnginePrimitiveHandle &, CEnginePrimitiveAnimation const &) { abort(); }
void CEngine::SetPersistentPrimitive(CEnginePrimitiveHandle &, CEnginePrimitive const &, unsigned long) { abort(); }
bool CEngine::ClipBox(C3DBoundingBox const &)const { abort(); }
bool CEngine::ClipSphere(C3DBoundingSphere const &)const { abort(); }
void CEngine::AddPrimitive(CEnginePrimitive const &) { abort(); }
float CEngine::GetPrimitiveDrawDistanceFactor()const { abort(); }
bool CIEngine::CheckPrimitiveVisibility(unsigned __int64) { abort(); }
void CIEngine::Refresh() { abort(); }
bool CEngine::PostChangeResolution(unsigned long, unsigned long, unsigned long) { abort(); }
bool CEngine::PreChangeResolution() { abort(); }
bool CEngine::SetVideoOptions(CEngineVideoOptions const &) { abort(); }
bool CEngine::ConvertWorldPosToScreenPos(C3DVector const &, C2DVector &)const { abort(); }
bool CEngine::ConvertScreenPosToWorldPosAtViewDistance(float, C2DVector const &, C3DVector &)const { abort(); }
bool CEngine::ConvertScreenPosToWorldPos(C2DVector const &, C3DVector &)const { abort(); }
void CEngine::PausedWorldFrameUpdate() { abort(); }
void CEngine::WorldFrameUpdate(bool) { abort(); }
void CEngine::Render(CEngineInterpolationInfo const &, unsigned long) { abort(); }
void CEngine::SetWorld(CIDrawWorld const *) { abort(); }
void CEngine::SetEnvironmentalEffectsAlwaysUpdate(bool) { abort(); }
void CEngine::SetWindow(C2DBoxF const *) { abort(); }
void CEngine::SetCamera(CCamera const *) { abort(); }
void CEngine::Release() { abort(); }
bool CEngine::Initialise(CEngineInit const &) { abort(); }
void CIEngine::Validate()const { abort(); }
CRGBFloatColour const CIEngine::PeekGlobalAmbientColour()const { abort(); }
CRGBFloatColour const CIEngine::PeekGlobalDiffuseColour()const { abort(); }
void CIEngine::RenderColorFilteredQuad(float, float, C4DVector const &, float, float, CTexture *) { abort(); }
void CIEngine::OverrideSnow(float) { abort(); }
void CIEngine::OverrideRain(float) { abort(); }
bool CIEngine::Is2DSceneRenderingEnabled() { abort(); }
void CIEngine::Enable2DSceneRendering(bool) { abort(); }
bool CIEngine::Is3DSceneRenderingEnabled() { abort(); }
void CIEngine::Enable3DSceneRendering(bool) { abort(); }
void CIEngine::ReallocateShadowBuffer() { abort(); }
bool CIEngine::DeallocateShadowBuffer() { abort(); }
CGPUScratchBufferTextureManager * CIEngine::GetScratchBufferTextureManager() { abort(); }
CMovableResourceMemoryPool * CIEngine::GetAnimationMemoryPool() { abort(); }
CMovableResourceMemoryPool * CIEngine::GetLoadingMemoryPool() { abort(); }
void CIEngine::FreeTextureFromEngineResourcePools(CTexture *) { abort(); }
CTexture * CIEngine::AllocateTextureFromEngineResourcePools(unsigned long, C2DExtentsI const &, long, CPixelFormat const &) { abort(); }
void CIEngine::SetRenderTargetTexture(CTexture const *) { abort(); }
void CIEngine::Set2DPrimitiveLightingParameters(C3DVector const &, CRGBFloatColour const &, CRGBFloatColour const &, CRGBFloatColour const &) { abort(); }
void CIEngine::SetGlobalLightingParameters(C3DVector const &, CRGBFloatColour const &, CRGBFloatColour const &, CRGBFloatColour const &) { abort(); }
void CIEngine::EnableDebugOverlay(long, bool, bool) { abort(); }
void CIEngine::UpdateDebugOverlay(long, CRGBColour const *, C2DBoxI const &) { abort(); }
void CIEngine::SetSeaBodyToRender(CCharString) { abort(); }
void CIEngine::SetSpotlightShadowMode(bool) { abort(); }
void CIEngine::SetScreenColourFilter(CEngineColourFilterSettings const &) { abort(); }
void CIEngine::UpdateTextureMorphCache(CArray<CEngineTextureMorph> const &, bool, float, std::set<long, std::less<long>, std::allocator<long> > const *) { abort(); }
bool CIEngine::IsPreloaded()const { abort(); }
void CIEngine::ChangeCameraAngle() { abort(); }
void CIEngine::CutsceneAddCameraAngle(CCamera const &) { abort(); }
void CIEngine::CutscenePreload(bool, bool) { abort(); }
void CIEngine::StartNewScene(unsigned long, float) { abort(); }
void CIEngine::ReloadLocalDetailDefs() { abort(); }
void CIEngine::SetLandscapeDebugTintColour(long, CRGBColour) { abort(); }
void CIEngine::SetStaticMapFileForUse(CWideString const &) { abort(); }
void CIEngine::OnActivate() { abort(); }
void CIEngine::AreaChanged(C2DBoxI const &) { abort(); }
void CIEngine::SetMapVisibility(long, bool) { abort(); }
void CIEngine::SetMapVisibilityAllMaps(bool) { abort(); }
void CIEngine::SetMapAsUnloaded(long) { abort(); }
void CIEngine::SetMapAsLoaded(long) { abort(); }
void CIEngine::RemoveMap(long) { abort(); }
void CIEngine::AddMap(long, long) { abort(); }
void CIEngine::CloseStaticMapFile() { abort(); }
void CIEngine::UpdateStaticMap(long, CCharString const &, unsigned long, long) { abort(); }
bool CIEngine::IsStaticMapNeedingUpdate(long, CCharString const &, unsigned long)const { abort(); }
void CIEngine::StartStaticMapUpdatePass(CWideString const &, long, CStaticMapGenerationVisibiilityInfo const &, CArray<CCharString> const &) { abort(); }
long CIEngine::GetStaticMapUpdatePassCount() { abort(); }
unsigned long CIEngine::AddCustomMorphTexture(CTexture &, CCharString const &)const { abort(); }
C3DAnimationInfo const * CIEngine::GetEditorAnimation(CWideString const &)const { abort(); }
void CIEngine::ProcessPrimitiveStats(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > > const &, EEnginePrimitiveStatIndex, unsigned long &, CArray<CCharString> &)const { abort(); }
void CIEngine::CollectPrimitiveStatsForArea(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > > &, C2DBoxF const &, EEnginePrimitiveStatIndex, unsigned long)const { abort(); }
void CIEngine::SetAttachedPrimitive(CEnginePrimitiveHandle &, CEnginePrimitive const &, CEnginePrimitiveAttachmentInfo const &, CEnginePrimitiveHandle const &, long, unsigned long) { abort(); }
void CIEngine::ClearAllChildPrimitives(CEnginePrimitiveHandle &) { abort(); }
void CIEngine::ClearChildPrimitive(CEnginePrimitiveHandle &, unsigned long) { abort(); }
void CIEngine::GetChildPrimitiveHandle(CEnginePrimitiveHandle &, unsigned long, CEnginePrimitiveHandle &) { abort(); }
void CIEngine::SetChildPrimitive(CEnginePrimitiveHandle &, unsigned long, CEnginePrimitive const &, unsigned long) { abort(); }
void CIEngine::SetChildPrimitive(CEnginePrimitiveHandle &, unsigned long, CEnginePrimitiveHandle &, CEnginePrimitive const &, unsigned long) { abort(); }
unsigned long CIEngine::AddChildPrimitive(CEnginePrimitiveHandle &, CEnginePrimitive const &, unsigned long) { abort(); }
void CIEngine::SetPrimitivePosition(CEnginePrimitiveHandle &, CEnginePrimitivePosition const &) { abort(); }
void CIEngine::SetPrimitiveAnimation(CEnginePrimitiveHandle &, CEnginePrimitiveAnimation const &) { abort(); }
bool CIEngine::ClipBox(C3DBoundingBox const &)const { abort(); }
bool CIEngine::ClipSphere(C3DBoundingSphere const &)const { abort(); }
void CIEngine::AddPrimitive(CEnginePrimitive const &) { abort(); }
float CIEngine::GetPrimitiveDrawDistanceFactor()const { abort(); }
bool CIEngine::SetVideoOptions(CEngineVideoOptions const &) { abort(); }
void CIEngine::PausedWorldFrameUpdate() { abort(); }
void CIEngine::WorldFrameUpdate(bool) { abort(); }
void CIEngine::SetWorld(CIDrawWorld const *) { abort(); }
void CIEngine::SetEnvironmentalEffectsAlwaysUpdate(bool) { abort(); }
void CIEngine::Release() { abort(); }
bool CIEngine::Initialise(CEngineInit const &) { abort(); }
CInitBaseClass::CInitBaseClass() {}
CIEngine::~CIEngine() {}
CInitBaseClass::~CInitBaseClass() {}
