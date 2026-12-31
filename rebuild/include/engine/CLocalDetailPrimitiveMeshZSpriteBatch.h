#ifdef FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#ifndef FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_H
#define FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_H
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CMovableResource.h"
#include "engine/C3DBoundingBox.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CMatrix3x4.h"
class C3DMeshInfo;
class CLocalDetailCacheMap;
class CEngineCamera;
class CDataInputStream;
namespace NEnginePrimitiveManagerRepeatedZSprites { struct CObjectEntry; }
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_LOAD
// Ego_r.pdb / FableWin.pdb type record: 16 bytes, one entry per object.
struct NEnginePrimitiveManagerRepeatedZSprites::CObjectEntry {
    C3DVector WorldPos;
    float WorldSphereRadius;
};
#endif
enum LOCAL_DETAIL_PRIMITIVE_TYPE;
class CLocalDetailObjectCollectionType : public CBaseClassNonCopyable {
public:
    const C3DMeshInfo* PeekMesh() const { return Mesh; }
    const C3DMeshInfo* PeekShadowMesh() const { return ShadowMesh; }
    float PeekFadeStartBeforeVideoOptionModifier() const { return PlainDataBlock.FadeStart; }
    float PeekFadeEndBeforeVideoOptionModifier() const { return PlainDataBlock.FadeEnd; }
    long PeekAlphaRef() const { return PlainDataBlock.AlphaRef; }
    float PeekAlphaMipBias() const { return PlainDataBlock.AlphaMipBias; }
    float PeekZSpriteFadeStart() const { return PlainDataBlock.ZSpriteFadeStart; }
    float PeekZSpriteFadeEnd() const { return PlainDataBlock.ZSpriteFadeEnd; }
    bool PeekAlphaIsBoolean() const { return PlainDataBlock.AlphaIsBoolean; }
#ifdef FABLE_RETAIL_CLOCALDETAILOBJECTCOLLECTIONTYPE_WIND
    // Opt-in (row 0x00BF9BC0, which expands both): class records of Ego_r.pdb and FableWin.pdb.
    bool HasLandscapeNormalLighting() const { return PlainDataBlock.LandscapeNormalLighting; }
    float PeekWindSkewRandomFactor() const { return PlainDataBlock.WindSkewRandomFactor; }
#endif
    float PeekReceivesShadows() const { return PlainDataBlock.ReceivesShadows; }

private:
    const C3DMeshInfo *Mesh, *ZSpriteMesh, *ShadowMesh;
    long MeshPolyCount, MeshBankIndex, ZSpriteMeshBankIndex, ShadowMeshBankIndex;
    struct {
        float FadeStart, FadeEnd;
        long AlphaRef;
        float AlphaMipBias, WindSkewConstantFactor, WindSkewRandomFactor, WindSkewSpeedFactor;
        float ZSpriteFadeStart, ZSpriteFadeEnd;
        LOCAL_DETAIL_PRIMITIVE_TYPE PrimitiveType;
        long CacheGroup;
        bool AlphaIsBoolean, LandscapeNormalLighting, HasWindSkew, CastsShadows, ReceivesShadows;
    } PlainDataBlock;
};
class CLocalDetailPrimitiveBase : public CMovableResource {
public:
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_TABLE
    // Opt-in: the constructor (retail expands it in the constructors of the three primitives) and the overrides of the slots 1 and 2 of CMovableResource.
    CLocalDetailPrimitiveBase(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map) : Next(0), Type(type), Map(map) { }
    virtual void RelocateData(long, void*, void*, long);                 // slot 1  0x00BDF700
    virtual bool CanRelocateData(long) const;                            // slot 2  0x00BF9A80
#endif
    virtual void RenderUpdate(const CEngineCamera&,bool,unsigned long,const CLocalDetailObjectCollectionType*,float);
    virtual void AddObjectsToPrimitiveRenderer() = 0;
    virtual bool NeedsRenderUpdate();
    virtual void OnPostRelocation();
    virtual bool Load(CDataInputStream&) = 0;
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const = 0;
    CLocalDetailPrimitiveBase* Next;
    bool ClipPrimitive(const CLocalDetailObjectCollectionType*,const CEngineCamera&,bool,unsigned long);
protected:
    C3DBoundingBox BoundingBox;
    C3DBoundingSphere BoundingSphere;
    const CLocalDetailObjectCollectionType* Type;
    CLocalDetailCacheMap* Map;
};
class CLocalDetailPrimitiveMeshZSpriteBatch : public CLocalDetailPrimitiveBase {
public:
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_TABLE
    // Opt-in: the other functions of the class table 0x012A82D8 (names: Ego_r.pdb and FableWin.pdb). Declarations only.
    CLocalDetailPrimitiveMeshZSpriteBatch(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map);   // 0x00BFAC70
    virtual ~CLocalDetailPrimitiveMeshZSpriteBatch();                    // slot 0  0x00BFBD80
    virtual void RelocateData(long, void*, void*, long);                 // slot 1  0x00BFA8A0
    virtual void AddObjectsToPrimitiveRenderer();                        // slot 5  0x00BFACC0
    virtual bool NeedsRenderUpdate();                                    // slot 6  0x00BFBBA0
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;                 // slot 9  0x00BFBBB0
    static void __fastcall operator delete(void* block, CMovableResource* owner);
    static void __fastcall operator delete(void* block) { operator delete(block, (CMovableResource*)0); }   // both names: FableWin.pdb; expanded in 0x00BFBD80
#endif
    virtual void RenderUpdate(const CEngineCamera&,bool,unsigned long,const CLocalDetailObjectCollectionType*,float);
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_LOAD
    // Opt-in (row 0x00BFB210): Ego_r.pdb / FableWin.pdb ?Load@CLocalDetailPrimitiveMeshZSpriteBatch@@UAE_NAAVCDataInputStream@@@Z, the override of slot 8.
    virtual bool Load(CDataInputStream&);
#endif
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_ONPOSTRELOCATION
    // Opt-in (account C, 2026-12-24, row 0x00BF9B90): Ego_r.pdb / FableWin.pdb ?OnPostRelocation@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXXZ, slot 7 of
    // the class table 0x012A82D8. Declaration only: an override of the base's function, no new slot.
    virtual void OnPostRelocation();                                    // 0x00BF9B90
#endif
#ifndef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_COBJECT_DTOR_DECL
private:
#endif
    class CObject {
    public:
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_COBJECT_DTOR_DECL
        // NE2 opt-in (row 0x00BFBD20): FableWin.pdb ??1CObject@CLocalDetailPrimitiveMeshZSpriteBatch@@QAE@XZ, out of line in retail at 0x00BFBBF0
        // (landed with that leaf). Declaration only, no layout change; the nested class is left public so that the row can destroy one.
        ~CObject();                                                     // 0x00BFBBF0
#endif
        CMatrix3x4 Matrix;
        float Scale;
        C3DBoundingSphere BoundingSphere;
        CEnginePrimitiveHandle PrimitiveHandle;
    };
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_COBJECT_DTOR_DECL
private:
#endif
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_SETUPPRIMITIVEDESC_ONE
    // Opt-in (row 0x00BFACC0): the private member of Ego_r.pdb and FableWin.pdb, retail 0x00BF9FA0. Declaration only; the row defines the description.
    struct NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc SetupPrimitiveDesc();
#endif
    CObject* Objects;
    NEnginePrimitiveManagerRepeatedZSprites::CObjectEntry* ZSpriteEntries;
    long ObjectCount;
    bool HasMeshPrimitiveHandles;
    CEnginePrimitiveHandle ZSpriteHandle;
};
FABLE_STATIC_ASSERT_AT(85, sizeof(CLocalDetailPrimitiveBase)==0x38);
FABLE_STATIC_ASSERT_AT(86, sizeof(CLocalDetailPrimitiveMeshZSpriteBatch)==0x50);
#endif
#endif
