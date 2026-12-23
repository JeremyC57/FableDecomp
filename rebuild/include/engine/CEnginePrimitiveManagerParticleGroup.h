// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERPARTICLEGROUP
#ifndef FABLE_RETAIL_PASS22_RENDERUTIL_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_RENDERUTIL_COMPLETE_ORIGINAL_DECLARATION
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_H
#define FABLE_ENGINE_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_H
// New header (chunk 2045, row 0x00BB8EF0): CEnginePrimitiveManagerParticleGroup : CEnginePrimitiveManager (Fable.exe RTTI
// .?AVCEnginePrimitiveManagerParticleGroup@@, vtable 0x012A5BB8; pdb_class_keys V), Ego_r.pdb sizeof 0x28 (= retail: the base is 0xC in
// both). Own members at their Ego_r.pdb offsets: PointLightsSet +0x0C, PointLightCount (signed char) +0x0D, CurrentWorldPos +0x0E (byte
// packed: the landed SetUpPointLights 0x00BBC0B0 / RenderSubPrimitive 0x00BBC460 store dwords at +0x0E / +0x12 / +0x16), CurrentBSRadius
// +0x1C, ClipEffectToWeatherMask +0x20, ReadZBuffer +0x21, WriteZBuffer +0x22, DisplayBoundingBox +0x23, DisplayBoundingSphere +0x24.
// Member functions: Ego_r.pdb / FableWin.pdb spellings (?SetUpPointLights@CEnginePrimitiveManagerParticleGroup@@QAEJXZ, landed 0x00BBC0B0;
// ?SetupPixelShader@..@@QAEXKABVCPixelShader@@0@Z 0x00BBCC70). Declarations only (the landed rows keep their local models).
#include "rebuild_abi.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/C3DVector.h"
class CPixelShader;
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERPARTICLEGROUP
class CEngineInternalPrimitiveBase;
class CEnginePrimitiveTypeList;
class CEngineSubPrimitiveBase;
class CEngineSubPrimitiveChain;
#include "engine/EEnginePrimitiveType.h"
enum EEngineRenderLayer;
enum ERenderPassType;
enum ERendered;
#endif
#pragma pack(push, 1)
class CEnginePrimitiveManagerParticleGroup : public CEnginePrimitiveManager {
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERPARTICLEGROUP
public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType);                                     // slot 1 0x00BBCEB0
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList&) const;                                                         // slot 2 0x00BBCF30
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType);                                              // slot 5 0x00BBC460
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&);         // slot 7 0x00BBBF70
private:
#endif
public:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_CTOR
    // Retail opt-in (wfE7, row 0x00B33B50): ??0CEnginePrimitiveManagerParticleGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z (retail 0x00BBBF40,
    // `new` of 0x28) and the three CEnginePrimitiveManager pure-virtual overrides (Ego_r.pdb names). Declarations only.
    CEnginePrimitiveManagerParticleGroup(CArray<CEngineScene*>& scenes);   // 0x00BBBF40
#ifndef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERPARTICLEGROUP
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
#endif
#ifndef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERPARTICLEGROUP
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;
#endif
#ifndef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERPARTICLEGROUP
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& prim, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);
#endif
#endif
    long SetUpPointLights();                                             // 0x00BBC0B0
    void SetupPixelShader(unsigned long index, const CPixelShader& stipple, const CPixelShader& normal);   // 0x00BBCC70
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_GETREADZBUFFER
    // Opt-in (chunk 2059, row 0x00BC25F0): FableWin.pdb ?GetReadZBuffer@CEnginePrimitiveManagerParticleGroup@@QAE_NXZ (17b/9i, listed right
    // after CEnginePrimitiveManagerParticleMeshGroup::RenderSubPrimitive: first user), inline in retail (0x00BC2681 reads +0x21 in place).
    bool GetReadZBuffer() { return ReadZBuffer; }
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_RENDER
    // Opt-in (wfA4, row 0x00BE0EB0 CEnginePrimitiveManager2DParticleGroup::RenderSubPrimitive): Ego_r.pdb / FableWin.pdb
    // ?RenderSubPrimitive@CEnginePrimitiveManagerParticleGroup@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z (slot 5, 0x00BBC460) and
    // the protected ?RenderSubPrimGroups@CEnginePrimitiveManagerParticleGroup@@IAEXAAVCEngineInternalPrimitiveBase@@W4ERenderPassType@@ABVCMatrix3x4@@@Z
    // (0x00BBC130); the data protected for the derived 2D manager (0x00BE0EB0 writes PointLightsSet .. WriteZBuffer in place).
#ifndef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERPARTICLEGROUP
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& sub, ERenderPassType pass);           // 0x00BBC460
#endif
protected:
    void RenderSubPrimGroups(CEngineInternalPrimitiveBase& primitive, ERenderPassType pass, const class CMatrix3x4& transform);   // 0x00BBC130
#else
private:
#endif
    bool          PointLightsSet;                                        // +0x0c
    signed char   PointLightCount;                                       // +0x0d
    C3DVector     CurrentWorldPos;                                       // +0x0e
    unsigned char _pad_0x1a[2];                                          // +0x1a
    float         CurrentBSRadius;                                       // +0x1c
    bool          ClipEffectToWeatherMask;                               // +0x20
    bool          ReadZBuffer;                                           // +0x21
    bool          WriteZBuffer;                                          // +0x22
    bool          DisplayBoundingBox;                                    // +0x23
    bool          DisplayBoundingSphere;                                 // +0x24
    unsigned char _pad_0x25[3];                                          // +0x25
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(38, sizeof(CEnginePrimitiveManagerParticleGroup) == 0x28);
#endif // FABLE_ENGINE_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_H
