#ifndef FABLE_ENGINE_C3DMESH2_H
#define FABLE_ENGINE_C3DMESH2_H
#ifdef FABLE_RETAIL_MESH_ANIMATION_TREE_PASS30
#include "engine/C3DBone2.h"
#include "fable_string.h"
#include "fable_assert.h"
#endif
#include "engine/C3DMeshMaterial.h"
#include "engine/C3DPrimitive2.h"
#include <stddef.h>
#ifdef FABLE_RETAIL_C3DMESH2_INITIALISEBONES
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#endif
class C3DBone2;class C3DKeyframe;class CMatrix4x4;
// Complete donor244-byte member range, with native resource prefix8 bytes smaller: full size236.
#ifdef FABLE_RETAIL_C3DMESH2_HELPERPOINTS
// Retail opt-in (wf3, row 0x00A89740 C3DMesh2::GetHelperPointPositionAnimated): the retail base C3DMeshStats (0x7c,
// engine/C3DMeshStats.h; needs FABLE_RETAIL_CMOVABLERESOURCE + FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS) in place of UnmodelledBase
// (same offsets: MemoryHandle +0x7c .. MeshID +0xe8), and the Ego_r.pdb / FableWin.pdb virtual overrides (UBE) of vtable
// 0x0129DEF0: slot 1 RelocateData 0x00A8B4C0, slots 4..9 the animated helper-point / dummy-object queries.
#include "engine/C3DMeshStats.h"
class C3DMesh2 : public C3DMeshStats {
public:
#ifdef FABLE_RETAIL_C3DMESH2_DTOR_PASS23
    // Both original PDBs original user destructor.
    virtual ~C3DMesh2();
#endif
    virtual void RelocateData(long, void*, void*, long);                 // 0x00A8B4C0
    virtual C3DVector GetHelperPointPositionAnimated(const C3DHelperPoint&,const C3DAnimationBlendState&,C3DAnimationManager&)const;   // 0x00A89740
    virtual C3DVector GetHelperPointPositionAnimated(const C3DHelperPoint&,const C3DAnimationBlendState&,const C3DAnimationBlendState&,float,C3DAnimationManager&)const;   // 0x00A898D0
    virtual void GetDummyObjectPositionAnimated(const C3DDummyObject&,C3DDummyObject&,const C3DAnimationBlendState&,C3DAnimationManager&,bool)const;   // 0x00A89A70
    virtual void GetDummyObjectPositionAnimated(const C3DDummyObject&,C3DDummyObject&,const C3DAnimationBlendState&,const C3DAnimationBlendState&,float,C3DAnimationManager&,bool)const;   // 0x00A89E40
    virtual void GetDummyObjectTransformAnimated(const C3DDummyObject&,CMatrix3x4&,const C3DAnimationBlendState&,C3DAnimationManager&,bool)const;   // 0x00A8A220
    virtual void GetDummyObjectTransformAnimated(const C3DDummyObject&,CMatrix3x4&,const C3DAnimationBlendState&,const C3DAnimationBlendState&,float,C3DAnimationManager&,bool)const;   // 0x00A8A5F0
#else
class C3DMesh2 {
public:
#endif
#ifdef FABLE_RETAIL_C3DMESH2_BUILDMESH
    // Retail opt-in (wf22, row 0x00A24520 C3DMeshLODInfo::BuildMesh): Ego_r.pdb ??0C3DMesh2@@QAE@XZ (0x00A89190),
    // ?LoadBinary@C3DMesh2@@QAE_NAAVCMemoryDataInputStream@@PAVCMovableResourceMemoryPool@@PBVCGraphicDataBank@@_N@Z (0x00A8AD40),
    // ?CalculateTextureChangeFlags@C3DMesh2@@QAEXXZ (0x00A89380), ?LockPrimitive@C3DMesh2@@QAEPAVC3DPrimitive2@@K@Z (0x00A89250),
    // ?UnlockPrimitive@C3DMesh2@@QAEXK@Z (0x00A892A0), ?Sizeof@C3DMesh2@@QBEKXZ (0x00A893C0), all out of line. Declarations only.
    C3DMesh2();                                                          // 0x00A89190
    bool LoadBinary(class CMemoryDataInputStream&, class CMovableResourceMemoryPool*, const class CGraphicDataBank*, bool);   // 0x00A8AD40
    void CalculateTextureChangeFlags();                                  // 0x00A89380
    C3DPrimitive2* LockPrimitive(unsigned long);                         // 0x00A89250
    void UnlockPrimitive(unsigned long);                                 // 0x00A892A0
#ifdef FABLE_RETAIL_MESH_STATS_PASS33
    void ConvertToMeshStats();
#endif
    unsigned long Sizeof() const;                                        // 0x00A893C0
#endif
#ifdef FABLE_RETAIL_STATICBLOCKS_ORIGINAL_ACCESSORS
    const C3DMeshMaterial* GetMaterial(unsigned long index) const { return &Materials[index]; }
    C3DMeshMaterial* GetMaterial(unsigned long index) { return &Materials[index]; }
#endif
#ifdef FABLE_RETAIL_C3DANIMATIONINFO_BUILD
// Retail opt-in (Codex pass19): original Ego_r/FableWin types and donor calls; native animation rows 00a24d70/00a26ad0. See NAMING_EVIDENCE.md.
    unsigned long GetMeshID()const{return MeshID;}
#endif
#ifdef FABLE_RETAIL_C3DMESH2_STATS
    // Retail opt-in (chunk 1021, row 0x00BEC680 CEngineInternalPrimitiveMeshBase::CollectStats): FableWin.pdb ?GetMaterialCount@C3DMesh2@@QBEKXZ
    // (inline: MaterialCount +0x88 read in place, 0x00BEC709) and the out-of-line Ego_r.pdb ?GetVertexCount@C3DMesh2@@QBEKXZ /
    // ?GetTriangleCount@C3DMesh2@@QBEKXZ (retail 0x00A89320 / 0x00A89350). No layout change.
    unsigned long GetMaterialCount() const { return MaterialCount; }
    unsigned long GetVertexCount() const;                                // 0x00A89320
    unsigned long GetTriangleCount() const;                              // 0x00A89350
#endif
#ifdef FABLE_RETAIL_C3DMESH2_PRIMITIVES
    // Retail opt-in (chunk 2059, row 0x00BC25F0): the FableWin.pdb inline accessors ?GetPrimitiveCount@C3DMesh2@@QBEKXZ (20b/9i),
    // ?GetPrimitive@C3DMesh2@@QBEPAVC3DPrimitive2@@K@Z (31b/11i) and ?GetMaterial@C3DMesh2@@QBEPBVC3DMeshMaterial@@K@Z (assert build);
    // retail reads PrimitiveCount +0x90, Primitives +0x94 and Materials +0x8C in place (0x00BC2CAE, 0x00BC2CC2, 0x00BC2CE8).
    unsigned long GetPrimitiveCount() const { return PrimitiveCount; }
    C3DPrimitive2* GetPrimitive(unsigned long index) const { return &Primitives[index]; }
#ifndef FABLE_RETAIL_STATICBLOCKS_ORIGINAL_ACCESSORS
    const C3DMeshMaterial* GetMaterial(unsigned long index) const { return &Materials[index]; }
#endif
#endif
#if defined(FABLE_RETAIL_C3DMESH2_BONECOUNT) && !defined(FABLE_RETAIL_C3DMESH2_BONES)
    // Retail opt-in (chunk 2044, rows 0x00AA0090 / 0x00A9F540): Ego_r.pdb / FableWin.pdb ?GetBoneCount@C3DMesh2@@QBEKXZ alone (the same
    // body FABLE_RETAIL_C3DMESH2_BONES carries; inline in retail, BoneCount +0x98 read in place, 0x00AA00A1). No layout change.
    unsigned long GetBoneCount() const { return BoneCount; }
#endif
#ifdef FABLE_RETAIL_C3DMESH2_BONES
    // Retail opt-in (chunk Q32, row 0x00BD2A90 CEngineInternalPrimitiveAnimatedMesh::InitialiseBoneScalings): Ego_r.pdb / FableWin.pdb
    // ?GetBoneCount@C3DMesh2@@QBEKXZ and ?GetBone@C3DMesh2@@QBEPBVC3DBone2@@K@Z, inline (BoneCount +0x98 / Bones +0x9C read in
    // place, 0x00BD2AC3 / 0x00BD2B10; C3DBone2 is 0x3C bytes in Ego_r).
    unsigned long GetBoneCount() const { return BoneCount; }
#ifdef FABLE_RETAIL_MESH_ANIMATION_TREE_PASS30
    // FableWin 0293A320 bounds-checks index before indexing Bones.
    const C3DBone2* GetBone(unsigned long index) const {
        FABLE_RETAIL_ASSERT(index < BoneCount);
        return &Bones[index];
    }
#else
    const C3DBone2* GetBone(unsigned long index) const { return &Bones[index]; }
#endif
#ifdef FABLE_RETAIL_MESH_ANIMATION_TREE_PASS30
    // FableWin 0293AA90 checks the index, then constructs the result from the packed name table.
    CCharString GetBoneName(unsigned long index) const {
        FABLE_RETAIL_ASSERT(index < BoneCount);
        return BoneNameData + BoneNameIndices[index];
    }
#endif
#endif
#ifdef FABLE_RETAIL_C3DMESH2_INITIALISEBONES
    // Retail opt-in (wfE8, row 0x00A8B990 C3DMesh2::InitialiseBones): Ego_r.pdb / FableWin.pdb private ?InitialiseBones@C3DMesh2@@AAE_N
    // ABVC3DMeshFileSubMeshChunk@@@Z and its callees ?GetUsedBones@..@@ABEXAAV?$CArray@_N@@@Z (0x00A8B5F0), ?PackBoneNames@..@@AAE_NABV?$
    // CArray@VCCharString@@@@@Z (0x00A8B6C0), ?RemapBoneIndices@..@@AAEXAAV?$map@KK..@std@@@Z (0x00A8B820), ?CalculateBoneKeyframes@..@@
    // AAEXXZ (0x00A8A9D0), all landed. Declarations only; no layout change.
private:
    void GetUsedBones(CArray<bool>&) const;                                            // 0x00A8B5F0
    bool PackBoneNames(const CArray<CCharString>&);                                    // 0x00A8B6C0
    void RemapBoneIndices(std::map<unsigned long, unsigned long>&);                    // 0x00A8B820
    void CalculateBoneKeyframes();                                                     // 0x00A8A9D0
    bool InitialiseBones(const class C3DMeshFileSubMeshChunk&);
public:
#endif
#ifdef FABLE_RETAIL_C3DMESH2_BONENAMEPOINTERS_DECL
    // Retail opt-in (wfE8 6th agent, row 0x00A8B990): Ego_r.pdb / FableWin.pdb private ?InitialiseBoneNamePointers@C3DMesh2@@AAEXK@Z
    // (landed out of line at 0x00A892E0; expanded inside PackBoneNames 0x00A8B6C0). Declaration only (the row defines the same-TU
    // body above PackBoneNames); no layout change.
private:
    void InitialiseBoneNamePointers(unsigned long);                                    // 0x00A892E0
public:
#endif
#ifndef FABLE_RETAIL_C3DMESH2_HELPERPOINTS
    unsigned char UnmodelledBase[0x7c];
#endif
#ifdef FABLE_RETAIL_C3DMESH2_LOADBINARY
private:
    // Retail opt-in (Codex pass22): both original PDBs AAEXKK / AAEXK, native A896A0/A892E0.
    void InitialisePointers(unsigned long, unsigned long);
    void InitialiseBoneNamePointers(unsigned long);
#endif

#ifdef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
// Original Ego_r/FableWin TPI and module916 call sites; private evidence in00ba115c.
 bool ContainsCloth()const{return ClothFlag;}
#endif
#ifdef FABLE_RETAIL_C3DMESH2_GETBONEKEYFRAME
    // hand3c opt-in (row 0x00A4D770 CalcLocalTransformationsRelative): FableWin.pdb ?GetBoneKeyframe@C3DMesh2@@QBEPBVC3DKeyframe@@K@Z
    // (FableWin 0x03227EE0 / Ego_d.pdb, parameter index: an index < BoneCount assert, then &BoneKeyframes[index]); inline in retail (0x00A4D8DE `mov esi,[ecx+0A0h]`).
    const C3DKeyframe* GetBoneKeyframe(unsigned long index) const { return &BoneKeyframes[index]; }
#endif
    long MemoryHandle,PrimMemoryHandle,BoneNameMemoryHandle;
    unsigned long MaterialCount;C3DMeshMaterial* Materials;unsigned long PrimitiveCount;C3DPrimitive2* Primitives;
    unsigned long BoneCount;C3DBone2* Bones;C3DKeyframe* BoneKeyframes;unsigned short* BoneNameIndices;char* BoneNameData;unsigned long BoneNameDataSize;
#ifdef FABLE_RETAIL_C3DMESH2_INVERSETRANSFORM
    // Retail opt-in (chunk 2011, rows 0x00BF12A0 / 0x00BF18B0): FableWin.pdb ?PeekInverseTransform@C3DMesh2@@QBEABVCMatrix3x4@@XZ
    // (inline: InverseTransform +0xB0 read in place, 0x00BF1398 `fmul [eax+0B4h]`), the member typed as Ego_r.pdb's CMatrix3x4.
    const CMatrix3x4& PeekInverseTransform() const { return InverseTransform; }

    CMatrix3x4 InverseTransform;CMatrix4x4* BoneSpaceTransforms;bool ClothFlag,LockedFromMemoryRelocation;unsigned long MeshID;
#else
    unsigned char InverseTransform[48];CMatrix4x4* BoneSpaceTransforms;bool ClothFlag,LockedFromMemoryRelocation;unsigned long MeshID;
#endif
#if defined(FABLE_RETAIL_C3DMESH2_CANRELOCATEDATA) && defined(FABLE_RETAIL_C3DMESH2_HELPERPOINTS)
    // Opt-in (PLAN5 agent A, E3, row 0x00A8CA00): the override of CMovableResource's slot 2, Ego_r.pdb + FableWin.pdb
    // ?CanRelocateData@C3DMesh2@@UBE_NJ@Z (retail RTTI vftable 0x0129DEF0; !LockedFromMemoryRelocation +0xE5). Declaration only; no new
    // slot. Placed last in the class so no inline FABLE_RETAIL_ASSERT above it changes its __LINE__.
public:
    virtual bool CanRelocateData(long) const;
#endif
};
FABLE_STATIC_ASSERT_AT(92, sizeof(C3DMesh2)==0xec);
#ifndef FABLE_RETAIL_C3DMESH2_LOADBINARY
FABLE_STATIC_ASSERT_AT(93, offsetof(C3DMesh2,Materials)==0x8c);
#endif
#endif
