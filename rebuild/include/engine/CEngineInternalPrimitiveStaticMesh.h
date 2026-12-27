// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESH
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVESTATICMESH_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVESTATICMESH_H
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#include "engine/CMatrix3x4.h"
#include "engine/CEngineInternalPrimitiveMeshBase.h"
#include "engine/CEngineRenderInfoStaticMesh.h"
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_CTORS
#include "fable_compiler.h"
#endif
// Original full static-mesh owner; both PDBs and native constructor/field accesses.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESH
class C3DBoundingBox;
class C3DBoundingSphere;
class C3DVector;
class CEngineCamera;
class CEnginePrimitive;
class CEnginePrimitivePosition;
class CEngineRenderInfoMeshBase;
class CMatrix3x4;
#endif
class CEngineInternalPrimitiveStaticMesh:public CEngineInternalPrimitiveMeshBase {
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESH
public:
    virtual const CEngineRenderInfoMeshBase* PeekRenderInfoMeshBase() const;                                                 // slot 29 0x00BA80E0
    virtual bool GetTransformFrameStart(CMatrix3x4&) const;                                                                  // slot 30 0x00B9D000
    virtual bool GetTransformFrameEnd(CMatrix3x4&) const;                                                                    // slot 31 0x00B9D020
private:
#endif
public:
 CEngineInternalPrimitiveStaticMesh(const CEngineInternalPrimitiveStaticMesh&);
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_CTORS
 FABLE_FORCEINLINE
#endif
 CEngineInternalPrimitiveStaticMesh():CEngineInternalPrimitiveMeshBase(ENGINE_PRIMITIVE_STATIC_MESH,10){}
 virtual void Update(const CEnginePrimitive&,unsigned long);
 virtual void SetPosition(const CEnginePrimitivePosition&);
 virtual bool GetWorldPosition(C3DVector&);
 virtual bool GetBoundingBoxTransform(CMatrix3x4&);
 virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox&);
 virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);
 virtual bool IsInsideFrustum(const CEngineCamera&,bool);
 virtual bool GetObjectTransform(CMatrix3x4&)const;
 virtual bool SetObjectTransform(const CMatrix3x4&);
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_GETRENDERINFO
 // Opt-in (chunk 2032, row 0x00BA6FF0): FableWin.pdb ?GetRenderInfo@CEngineInternalPrimitiveStaticMesh@@QAEPAVCEngineRenderInfoStaticMesh@@XZ
 // (no Ego_r.pdb or Fable.exe copy): inline, RenderInfo +0xA0 written in place (0x00BA71BD / 0x00BA71FE / 0x00BA7214).
 CEngineRenderInfoStaticMesh* GetRenderInfo(){return &RenderInfo;}
#else
 CEngineRenderInfoStaticMesh* GetRenderInfo();
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_PEEKRENDERINFO
 // Opt-in (bwf2 / agentC16, row 0x00BA2350): FableWin.pdb ?PeekRenderInfo@CEngineInternalPrimitiveStaticMesh@@QBEPBVCEngineRenderInfoStaticMesh@@XZ (19 debug bytes), inline.
 const CEngineRenderInfoStaticMesh* PeekRenderInfo()const{return &RenderInfo;}
#else
 const CEngineRenderInfoStaticMesh* PeekRenderInfo()const;
#endif
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESH
 virtual const CEngineRenderInfoMeshBase* PeekRenderInfoMeshBase()const;
#endif
#if defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_PEEKMESH_RENDERINFO)
 // Retail opt-in (agentC17, rows 0x00BA5260 / 0x00BA50A0; needs _PEEKRENDERINFO): PeekMesh through the inline PeekRenderInfo accessor.
 // FableWin ?PeekMesh@CEngineInternalPrimitiveStaticMesh@@QBEABVC3DMesh2@@XZ is 10i/22b; this text gives 10i/22b at plain /Od (fwsize
 // SAME), the direct `*RenderInfo.Mesh` 9i/20b. Code-identical in release (retail reads RenderInfo.Mesh +0xA4 in place, 0x00BA537D).
 const C3DMesh2& PeekMesh()const{return *PeekRenderInfo()->Mesh;}
#elif defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_PEEKMESH)
 // Opt-in (chunk 2060, row 0x00BA5260): FableWin.pdb ?PeekMesh@CEngineInternalPrimitiveStaticMesh@@QBEABVC3DMesh2@@XZ inline
 // (no Ego_r / retail out-of-line copy; RenderMeshPrimitive reads RenderInfo.Mesh +0xA4 in place, 0x00BA537D).
 const C3DMesh2& PeekMesh()const{return *RenderInfo.Mesh;}
#else
 const C3DMesh2& PeekMesh()const;
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_PEEKLIGHTS
 // Opt-in (bwf2 / agentC16, row 0x00BA2350): FableWin.pdb ?PeekLights@CEngineInternalPrimitiveStaticMesh@@QBEABVCEngineLocalLightArray@@XZ (10 debug instructions), inline.
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_PEEKRENDERINFO
 const CEngineLocalLightArray& PeekLights()const{return *PeekRenderInfo()->Lights;}
#else
 const CEngineLocalLightArray& PeekLights()const{return *RenderInfo.Lights;}
#endif
#else
 const CEngineLocalLightArray& PeekLights()const;
#endif
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESH
 virtual bool GetTransformFrameStart(CMatrix3x4&)const;
#endif
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESH
 virtual bool GetTransformFrameEnd(CMatrix3x4&)const;
#endif
 void InitialiseSimulation(const C3DMeshInfo*,const C3DMesh2&);
 CMatrix3x4 ObjectTransform;
#if !defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_CTORS) && !defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_IMPLICIT_DTOR)   // _IMPLICIT_DTOR: row 0x00BA0FC0, off by default
 virtual ~CEngineInternalPrimitiveStaticMesh();
#endif
 CEngineInternalPrimitiveStaticMesh& operator=(const CEngineInternalPrimitiveStaticMesh&);
protected:
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_CTORS
 // Opt-in (rows 0x00BA7820, 0x00B9E8C0): FableWin.pdb ??0CEngineInternalPrimitiveStaticMesh@@IAE@W4EEnginePrimitiveType@@K@Z (one PDB), expanded in every
 // derived constructor. The destructor is implicit: the deleting destructor 0x00BA80F0 calls ~CEngineInternalPrimitiveMeshBase 0x00BEBC50 with no table store.
 FABLE_FORCEINLINE CEngineInternalPrimitiveStaticMesh(EEnginePrimitiveType type,unsigned long mask):CEngineInternalPrimitiveMeshBase(type,mask){}
#else
 CEngineInternalPrimitiveStaticMesh(EEnginePrimitiveType,unsigned long);
#endif
private:
 CEngineRenderInfoStaticMesh RenderInfo;
};
FABLE_STATIC_ASSERT_AT(43, sizeof(CEngineInternalPrimitiveStaticMesh)==172);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEngineInternalPrimitiveStaticMesh = 0xac.
// Retail evidence: 6 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CEngineInternalPrimitiveStaticMesh {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char _pad_0x10[0x4];                            // +0x10
    unsigned char _pad_0x14[0x4];                            // +0x14
    unsigned char _pad_0x18[0x4];                            // +0x18
    unsigned char _pad_0x1c[0x4];                            // +0x1c
    unsigned char _pad_0x20[0x4];                            // +0x20
    unsigned char _pad_0x24[0x4];                            // +0x24
    unsigned char _pad_0x28[0x4];                            // +0x28
    unsigned char _pad_0x2c[0x4];                            // +0x2c
    unsigned char _pad_0x30[0x4];                            // +0x30
    unsigned char _pad_0x34[0x4];                            // +0x34
    unsigned char _pad_0x38[0x4];                            // +0x38
    unsigned char _pad_0x3c[0x4];                            // +0x3c
    unsigned char _pad_0x40[0x4];                            // +0x40
    unsigned char _pad_0x44[0x4];                            // +0x44
    unsigned char _pad_0x48[0x4];                            // +0x48
    unsigned char _pad_0x4c[0x4];                            // +0x4c
    unsigned char _pad_0x50[0x4];                            // +0x50
    unsigned char _pad_0x54[0x4];                            // +0x54
    long          field58;                                   // +0x58 retail-only long (previous header)
    unsigned char _pad_0x5c[0x4];                            // +0x5c
    unsigned char _pad_0x60[0x4];                            // +0x60
    unsigned char _pad_0x64[0x4];                            // +0x64
    unsigned char _pad_0x68[0x4];                            // +0x68
    unsigned char _pad_0x6c[0x4];                            // +0x6c
    unsigned char ObjectTransform[0x30];                     // +0x70 CMatrix3x4
    unsigned char RenderInfo[0xc];                           // +0xa0 CEngineRenderInfoStaticMesh
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(89, sizeof(CEngineInternalPrimitiveStaticMesh) == 0xac);
FABLE_STATIC_ASSERT_AT(90, offsetof(CEngineInternalPrimitiveStaticMesh, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(91, offsetof(CEngineInternalPrimitiveStaticMesh, field58) == 0x58);
FABLE_STATIC_ASSERT_AT(92, offsetof(CEngineInternalPrimitiveStaticMesh, ObjectTransform) == 0x70);
FABLE_STATIC_ASSERT_AT(93, offsetof(CEngineInternalPrimitiveStaticMesh, RenderInfo) == 0xa0);

#endif
#endif // FABLE_ENGINE_CENGINEINTERNALPRIMITIVESTATICMESH_H
