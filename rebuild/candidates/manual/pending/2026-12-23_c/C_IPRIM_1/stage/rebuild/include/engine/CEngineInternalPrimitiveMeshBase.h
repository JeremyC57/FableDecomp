// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEMESHBASE_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEMESHBASE_H
// Retail opt-in (Codex pass18): original full hierarchy, fields and native sizes, Ego_r/FableWin TPI.
#include "engine/CEngineInternalPrimitiveOcclusionBase.h"
#include "engine/CRGBColour.h"
#include "engine/CEnginePrimitiveThemeChannelDesc.h"
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_RADIUS_INLINE
#include "engine/C3DMeshInfo.h"
#else
class C3DMeshInfo;
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_COLLECTSTATS
#include "stlport/fable_map.h"
#include "rebuild_abi.h"
#endif
class CEngineRenderInfoMeshBase;
class CEngineInternalPrimitiveMorphInfo;
class CEnginePrimitiveSimulationInfo;
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_CALCOBJECTMATRIX
class C3DVector;
class CMatrix3x4;
class CRightHandedSet;
#endif
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
class CEngineFadeDistance;
class CEngineInternalPrimitiveMorphInfo;
class CEngineMeshEffect;
class CEngineRenderInfoMeshBase;
class CMatrix3x4;
#include "engine/EEnginePrimitiveStatIndex.h"
template<class> class CIVCountedPointer;
namespace std { template<class, class, class, class> class map; template<class, class> struct pair; template<class> class allocator; template<class> struct less; }
#endif
class CEngineInternalPrimitiveMeshBase : public CEngineInternalPrimitiveOcclusionBase {
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
public:
    virtual void CollectStats(std::map<unsigned long,unsigned long,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,unsigned long> > >&, EEnginePrimitiveStatIndex, unsigned long) const; // slot 2 0x00BEC8B0
    virtual CEngineFadeDistance GetFadeDistance() const;                                                                     // slot 13 0x00BEB5C0
    virtual bool GetBoundingSphereRadiusWorldSpace(float&);                                                                  // slot 19 0x00BA8010
    virtual void SetMeshEffect(const CIVCountedPointer<CEngineMeshEffect>&);                                                 // slot 25 0x00BA8030
    virtual bool GetMeshEffect(CIVCountedPointer<CEngineMeshEffect>&) const;                                                 // slot 26 0x00BA8070
private:
#endif
public:
#ifdef FABLE_RETAIL_MESH_2D_OBJECT_MATRIX_PASS30
 static void FABLE_FASTCALL Calc2DObjectMatrix(CMatrix3x4& matrix, const C3DVector& offset, const C3DVector& world_pos, const CRightHandedSet& rhset, float scale);
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_CALCOBJECTMATRIX
 // Opt-in (rows 0x00BCEA10, 0x00BCF760, 0x00BCF930): Ego_r.pdb / FableWin.pdb
 // ?CalcObjectMatrix@CEngineInternalPrimitiveMeshBase@@SIXAAVCMatrix3x4@@ABVC3DVector@@ABVCRightHandedSet@@M@Z. A declaration only.
 static void FABLE_FASTCALL CalcObjectMatrix(CMatrix3x4& matrix, const C3DVector& position, const CRightHandedSet& orientation, float scale);   // 0x00BEBAA0
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
 CEngineInternalPrimitiveMeshBase(long type,unsigned long mask):CEngineInternalPrimitiveOcclusionBase(type,mask),MeshInfo(0){}
#endif
 virtual ~CEngineInternalPrimitiveMeshBase();
#ifdef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
// Original Ego_r/FableWin TPI and module916 call sites; private evidence in00ba115c.
 bool IsSimulationRunning(unsigned long)const;
#endif

 virtual const CEngineRenderInfoMeshBase* PeekRenderInfoMeshBase()const=0;
 virtual bool GetTransformFrameStart(CMatrix3x4&)const;
 virtual bool GetTransformFrameEnd(CMatrix3x4&)const;
 virtual CEngineInternalPrimitiveMorphInfo* GetMorphInfo();
 #ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETMESHEFFECT
 // Opt-in (P4A_MIX1, row 0x00BA8070): the override of CEngineInternalPrimitiveBase's virtual, FableWin.pdb
 // ?GetMeshEffect@CEngineInternalPrimitiveMeshBase@@UBE_NAAV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z. A declaration only: no layout change.
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
 virtual bool GetMeshEffect(CIVCountedPointer<CEngineMeshEffect>&)const;
#endif
 #endif
 #ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_RADIUS_INLINE
 // Opt-in (chunk 2032, row 0x00BA6FF0): FableWin.pdb ?GetBoundingSphereRadiusWorldSpace@CEngineInternalPrimitiveMeshBase@@QBEMXZ
 // (no Ego_r.pdb or Fable.exe copy): the mesh's local bounding-sphere radius (C3DMeshInfo +0x34) times Scale +0x58, read in place
 // (0x00BA7119 `fld [ecx+34h] ; fmul [ebp+58h]`; the virtual bool overload 0x00BA8010 uses SafeBoundingRadius +0x38 instead).
 // Needs C3DMeshInfo.h with FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE.
 float GetBoundingSphereRadiusWorldSpace()const{return MeshInfo->GetBoundingSphere().GetRadius()*Scale;}
#else
 float GetBoundingSphereRadiusWorldSpace()const;
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETBOUNDINGSPHERERADIUSWORLDSPACE
 // Opt-in (PLAN5 agent A, E3, row 0x00BA8010): the virtual bool overload, the override of CEngineInternalPrimitiveBase's slot, Ego_r.pdb +
 // FableWin.pdb ?GetBoundingSphereRadiusWorldSpace@CEngineInternalPrimitiveMeshBase@@UAE_NAAM@Z (SafeBoundingRadius +0x38 times Scale).
 // A declaration only: no new slot, no layout change.
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
 virtual bool GetBoundingSphereRadiusWorldSpace(float&);
#endif
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETMAXDRAWDISTANCE
 // Opt-in (egod e07, row 0x00BCF040): Ego_r.pdb / FableWin.pdb ?GetMaxDrawDistance@CEngineInternalPrimitiveMeshBase@@QBEMXZ (Ego_r 0x00AA38B0),
 // out of line in retail at 0x00BEB660 (reads FadeDistance +0x18 and the mesh flags +0x34; the landed callers bind a descriptive
 // CEnginePrimitive_ComputeFadeDistance). Declaration only.
 float GetMaxDrawDistance()const;                                        // 0x00BEB660
#endif
 const C3DMeshInfo* MeshInfo;
 const C3DMeshInfo* ShadowMeshInfo;
 float Scale;
 CRGBColour TintColour;
 bool BulletTimeAffectsCloth;
 CIVCountedPointer<CEnginePrimitiveSimulationInfo> SimulationInfo;
 CIVCountedPointer<CEngineMeshEffect> MeshEffect;
 CEnginePrimitiveThemeChannelDesc ThemeChannelDesc;
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_COLLECTSTATS
 // Retail opt-in (chunk 1021, row 0x00BEC680): the static Ego_r.pdb overload
 // ?CollectStats@CEngineInternalPrimitiveMeshBase@@SIXABVC3DMeshInfo@@AAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z
 // (0x00AA4A90 = retail 0x00BEC680; the virtual UBEX overload, Ego_r 0x00AA4CB0 = retail 0x00BEC8B0, forwards MeshInfo to it, and
 // CEngineInternalPrimitiveRepeatedStaticMesh::CollectStats 0x00B98DE0 calls it too). A declaration only: no layout change.
 static void FABLE_FASTCALL CollectStats(const C3DMeshInfo& mesh_info,std::map<unsigned long,unsigned long>& stats,EEnginePrimitiveStatIndex stat_index,unsigned long flags);
#endif
};
FABLE_STATIC_ASSERT_AT(54, sizeof(CEngineInternalPrimitiveMeshBase)==112);
#endif
