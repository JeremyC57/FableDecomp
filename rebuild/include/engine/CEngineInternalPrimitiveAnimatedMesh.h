// Opt-in (rows 0x00BD92E0, 0x00BD94E0, 0x00BD9710, 0x00BD9830, 0x00BD9940 and the factories 0x00BD6B90, 0x00BD6DF0): the class with all its members, their
// constructors expanded as in retail, for the units that construct an animated mesh; off by default.
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTORS
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
#endif
#ifndef FABLE_RETAIL_CENGINERENDERINFOANIMATEDMESH_CTOR
#define FABLE_RETAIL_CENGINERENDERINFOANIMATEDMESH_CTOR
#endif
#ifndef FABLE_RETAIL_C3DANIMATIONINTERPOLATOR_IMPLICIT
#define FABLE_RETAIL_C3DANIMATIONINTERPOLATOR_IMPLICIT
#endif
#ifndef FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#endif
#ifndef FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#endif
#ifndef FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#endif
#ifndef FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#endif
#ifndef FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#endif
#ifndef FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#endif
#ifndef FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#endif
#endif
// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEANIMATEDMESH_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEANIMATEDMESH_H
// Retail opt-in (Codex pass18): all original fields preserved with native complete sizes.
#include "engine/CEngineInternalPrimitiveMeshBase.h"
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTORS
#include "fable_compiler.h"
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
#ifndef FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#endif
#include "engine/C3DPositionInterpolator.h"
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#include "engine/C3DAnimationInterpolator.h"
#include "engine/C3DOrientationInterpolator.h"
#include "engine/CEngineRenderInfoAnimatedMesh.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ANIM
#include "engine/C3DAnimationInterpolator.h"
#endif
class C3DMesh2;
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
class C3DBoundingBox;
class C3DMesh2;
class C3DMeshInfo;
class C3DVector;
class CEngineCamera;
class CEnginePrimitive;
class CEnginePrimitiveAnimation;
class CEngineRenderInfoMeshBase;
class CMatrix3x4;
#endif
class CEngineInternalPrimitiveAnimatedMesh:public CEngineInternalPrimitiveMeshBase {
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);                                                             // slot 5 0x00BD2920
    virtual bool GetWorldPosition(C3DVector&);                                                                               // slot 15 0x00BCEB40
    virtual bool GetBoundingBoxTransform(CMatrix3x4&);                                                                       // slot 16 0x00BCEBE0
    virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox&);                                                                  // slot 17 0x00BCEE20
    virtual bool IsInsideFrustum(const CEngineCamera&, bool);                                                                // slot 20 0x00BCF040
    virtual void SetAnimation(const CEnginePrimitiveAnimation&);                                                             // slot 23 0x00BCFC50
    virtual const CEngineRenderInfoMeshBase* PeekRenderInfoMeshBase() const;                                                 // slot 29 0x00BD93C0
    virtual bool GetTransformFrameStart(CMatrix3x4&) const;                                                                  // slot 30 0x00BCE9F0
    virtual bool GetTransformFrameEnd(CMatrix3x4&) const;                                                                    // slot 31 0x00BCEA10
private:
#endif
public:

#ifdef FABLE_RETAIL_PASS22_ANIMATED_MESH_RENDER
#if defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE) && defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ACCESSORS)
 // Opt-in (chunk 4010 scout, row 0x00BD3070): FableWin.pdb inline accessors listed around RenderMeshPrimitive (debug sizes: PeekRenderInfo
 // 9i/19b, PeekMesh 10i/22b, PeekLights 10i/21b, GetLOD 10i/22b) and the out-of-line
 // ?GetBoneTransformations@CEngineInternalPrimitiveAnimatedMesh@@QAEPBVCMatrix4x4@@XZ (retail 0x00BD2D90, bound in reloc_bindings; call 0x00BD56D5).
 // RenderInfo (retail +0xE0): Lights +0xE0 (0x00BD3B14), Mesh +0xE4 (0x00BD318D), ObjectTransform +0xEC (0x00BD3257..), Distance +0x11C
 // (0x00BD5792). Bodies FITTED (check with fwsize).
 const CEngineRenderInfoAnimatedMesh* PeekRenderInfo()const{return &RenderInfo;}
 const C3DMesh2& PeekMesh()const{return *PeekRenderInfo()->Mesh;}
 const CEngineLocalLightArray& PeekLights()const{return *PeekRenderInfo()->Lights;}
 unsigned long GetLOD()const{return PeekRenderInfo()->LOD;}
 const CMatrix4x4* GetBoneTransformations();                            // 0x00BD2D90
#endif
// Original two PDBs, donor02E82300 and native00BD71B0; evidence in00bd71cc.
#ifdef FABLE_RETAIL_DEBUG_BONE_PASS29
 const CEngineRenderInfoAnimatedMesh* PeekRenderInfo() const { return &RenderInfo; }
#endif
 CEngineRenderInfoAnimatedMesh* GetRenderInfo(){return &RenderInfo;}
 bool SetupMesh(float,float);
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTORS
 CEngineInternalPrimitiveAnimatedMesh();                                 // 0x00BD92E0
protected:
 // FableWin.pdb ??0CEngineInternalPrimitiveAnimatedMesh@@IAE@W4EEnginePrimitiveType@@K@Z (one PDB): every derived constructor expands it.
 FABLE_FORCEINLINE CEngineInternalPrimitiveAnimatedMesh(EEnginePrimitiveType type,unsigned long mask):CEngineInternalPrimitiveMeshBase(type,mask){}
public:
#elif defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTOR_PASS30)
 // FableWin names the public default constructor; the native constructor calls the base with type 9 and mask 10.
 CEngineInternalPrimitiveAnimatedMesh();
#endif
#ifdef FABLE_RETAIL_ANIMATED_MESH_WORLD_BOUNDS_PASS32
 // Ego_r 00A83550 and FableWin 02E784F0. Overrides the inherited slot 17.
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
 virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox& bbox);
#endif
#endif
 virtual void CalcInterpolatedObjectTransform(CMatrix3x4&,float,bool)const;
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ISINSIDEFRUSTUM
 // Opt-in (egod e07, row 0x00BCF040): Ego_r.pdb ?IsInsideFrustum@CEngineInternalPrimitiveAnimatedMesh@@UAE_NABVCEngineCamera@@_N@Z, the override
 // of the CEngineInternalPrimitiveBase virtual (same slot). Declaration only; no layout change.
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
 virtual bool IsInsideFrustum(const CEngineCamera& frustum,bool distance_test_only);
#endif
#endif
 virtual void InitialiseSimulation(const C3DMeshInfo*,const C3DMesh2&);
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_SETUPMESH2D
 // Retail opt-in (agentNF77, row 0x00BD1F70 CEnginePrimitiveManager2DAnimatedMeshes::Render2DPrimitive): Ego_r.pdb / FableWin.pdb
 // ?SetupMesh2D@CEngineInternalPrimitiveAnimatedMesh@@QAE_NXZ (public; out of line in retail at 0x00BCF430: `mov ecx,ebp ; call`, 0x00BD2111).
 // Declaration only: no layout change.
 bool SetupMesh2D();                                                     // 0x00BCF430
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_BONESCALINGS
 // Retail opt-in (chunk Q32, row 0x00BD2A90): Ego_r.pdb / FableWin.pdb ?InitialiseBoneScalings@CEngineInternalPrimitiveAnimatedMesh@@QBEXABVC3DMesh2@@@Z
 // (public const; retail 0x00BD2A90, called from 0x00B83798). Being const, it fills the Cache through a mutable member (below).
 void InitialiseBoneScalings(const C3DMesh2&) const;
#endif
#if defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE) || defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ANIM)
 // FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ANIM: retail opt-in (chunk 2011, row 0x00BF18B0): the member typed alone (+0x70;
 // the row passes &Anim.StartState +0x74 / &Anim.EndState +0x7C, 0x00BF1950 / 0x00BF1954). No layout change.
 C3DAnimationInterpolator Anim;
#else
 unsigned char Anim[20]; // Original C3DAnimationInterpolator
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
 // Opt-in (chunk 1020, row 0x00BCF4F0): the member with its Ego_r type (same 28 bytes at +0x84).
 C3DPositionInterpolator WorldPos;
#else
 unsigned char WorldPos[28]; // Original C3DPositionInterpolator
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
 C3DOrientationInterpolator Orientation;
 // Both PDBs: CCache owns only map<unsigned long,CArray<C3DVector> > BoneScalings.
 // Native STLport map12 shrinks Cache+0xd4 to12, placing full RenderInfo72 at0xe0.
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CCACHE_CTOR
 // Retail opt-in (row 0x00BD91C0): the default constructor written out. Both PDBs flag it as compiler-generated. Same code, no layout change.
 class CCache {public:CCache() { } std::map<unsigned long,CArray<C3DVector> > BoneScalings;};
#else
 class CCache {public:std::map<unsigned long,CArray<C3DVector> > BoneScalings;};
#endif
 // (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_BONESCALINGS: the const InitialiseBoneScalings 0x00BD2A90 inserts into it.)
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_BONESCALINGS
 mutable
#endif
 CCache Cache;
#else
 unsigned char Orientation[52]; // Original C3DOrientationInterpolator
 unsigned char Cache[16]; // Original CCache
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_GETBONETRANSFORMATIONS
 // Retail opt-in (agentC40, row 0x00BD2D90): Ego_r.pdb / FableWin.pdb ?GetBoneTransformations@CEngineInternalPrimitiveAnimatedMesh@@QAEPBVCMatrix4x4@@XZ
 // and ?GetBoneScalings@CEngineInternalPrimitiveAnimatedMesh@@QBEPBVC3DVector@@ABVC3DMesh2@@@Z (0x00B83750). Declarations only.
 const CMatrix4x4* GetBoneTransformations();
 const C3DVector* GetBoneScalings(const C3DMesh2&) const;
#endif
#if defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_RENDERINFO) && defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE)
 // Retail opt-in (wfA6b, row 0x00BD5C90 CEnginePrimitiveManagerAnimatedMeshesBase::RenderPrimitiveToShadowBuffer): FableWin.pdb
 // ?SetupMesh@CEngineInternalPrimitiveAnimatedMesh@@QAE_NMM@Z (out of line, landed 0x00BCF2E0) and the inline
 // ?GetRenderInfo@CEngineInternalPrimitiveAnimatedMesh@@QAEPAVCEngineRenderInfoAnimatedMesh@@XZ (&RenderInfo; no retail copy: the row
 // reads +0xE4 Mesh and copies +0xEC ObjectTransform in place, 0x00BD5F22..0x00BD5F37). No layout change.
 bool SetupMesh(float distance, float radius);                        // 0x00BCF2E0
 CEngineRenderInfoAnimatedMesh* GetRenderInfo() { return &RenderInfo; }
#endif
private:
#if defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE)
 CEngineRenderInfoAnimatedMesh RenderInfo;
};
FABLE_STATIC_ASSERT_AT(62, sizeof(CEngineInternalPrimitiveAnimatedMesh)==0x128);
#elif defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_SIZE128)
 // Opt-in (chunk 1020, row 0x00BCF4F0): retail's object is 0x128 bytes, 4 fewer than Ego_r's 300 -- CEngineInternalPrimitive2DAnimatedMesh
 // keeps Initialised at +0x128 and Layer at +0x12C (Update 0x00BD2BC0 `mov [esi+128h],bl` / `mov [esi+12Ch],..`; Initialise 0x00BCF4F6
 // `mov eax,[esi+12Ch]`), and CEngineInternalPrimitiveMorphedAnimatedMesh::Update 0x00BD2B70 addresses its own first member at +0x128.
 // OPEN: which member is 4 bytes shorter in retail is not proven (Anim +0x70 / WorldPos +0x84 / Orientation +0xA0 are proven by the
 // landed 0x00BCF670 / 0x00BCF760 / 0x00BCF930); the shortfall is put in this opaque tail, which no landed row reads.
 unsigned char RenderInfo[68]; // Original CEngineRenderInfoAnimatedMesh (retail size unproven, see above)
};
FABLE_STATIC_ASSERT_AT(71, sizeof(CEngineInternalPrimitiveAnimatedMesh)==0x128);
#else
 unsigned char RenderInfo[72]; // Original CEngineRenderInfoAnimatedMesh
};
FABLE_STATIC_ASSERT_AT(75, sizeof(CEngineInternalPrimitiveAnimatedMesh)==300);
#endif
#endif
