// Leaf: ??4CEngineLocalDetailObjectDef@@QAEAAV0@ABV0@@Z
// CEngineLocalDetailObjectDef::operator=(CEngineLocalDetailObjectDef&) -- assign the native parent state, rendering values, and the eight PDB-named flags
// Retail: Fable.exe function 0x00477964, 294 bytes.
// Callee: CParentDefClassBase::operator= @ 0x00431ED0.
// The real PDB headers are included below under aliases so their donor evidence and assertions stay visible. Their flattened donor sizes (0x3d parent, 0x8c detail object) conflict with retail: native derived members begin at +0x3c and the native object ends at +0x88. This assignment-only native projection therefore uses an explicit vptr data member and a 0x3c parent extent; no synthetic virtual slot is declared. The PDB lists the packed flags in declaration order as CastShadows, ReceiveShadows, IsRepeatedMesh, IsZSprite, AlphaIsBoolean, HasLandscapeNormalLighting, TiltToSlope, HasWindSkew.
#pragma optimize("s", on)
#include "rebuild_abi.h"
#ifdef _MSC_VER
#undef FABLE_STATIC_ASSERT
#define FABLE_STATIC_ASSERT(expression) typedef char FABLE_JOIN(fable_parent_donor_assert_, __LINE__)[(expression) ? 1 : -1]
#endif
#define CParentDefClassBase CParentDefClassBaseDonor
#include "engine/CParentDefClassBase.h"
#undef CParentDefClassBase
#ifdef _MSC_VER
#undef FABLE_STATIC_ASSERT
#define FABLE_STATIC_ASSERT(expression) typedef char FABLE_JOIN(fable_detail_donor_assert_, __LINE__)[(expression) ? 1 : -1]
#endif
#define CEngineLocalDetailObjectDef CEngineLocalDetailObjectDefDonor
#include "engine/_quarantine/CEngineLocalDetailObjectDef.h"
#undef CEngineLocalDetailObjectDef
#ifdef _MSC_VER
#undef FABLE_STATIC_ASSERT
#define FABLE_STATIC_ASSERT(expression) typedef char FABLE_JOIN(fable_native_projection_assert_, __LINE__)[(expression) ? 1 : -1]
#endif

class CParentDefClassBase { public:
    void* __nativeVftable;
    unsigned char _nativeBaseTail[0x38];
    CParentDefClassBase& operator=(const CParentDefClassBase& other); // 0x00431ED0 ??4CParentDefClassBase@@QAEAAV0@ABV0@@Z (Ego_r / FableWin; engine/CParentDefClassBase.h)
};

class CEngineLocalDetailObjectDef : public CParentDefClassBase { public:
    unsigned long Mesh;
    unsigned long ShadowMesh;
    float Probability;
    float ThemeBlendThreshold;
    float Scale;
    float ScaleRandomElement;
    float FadeStart;
    float FadeEnd;
    unsigned long ZSpriteMesh;
    float ZSpriteFadeStart;
    float ZSpriteFadeEnd;
    float SlopeFadeStart;
    float SlopeFadeEnd;
    unsigned long AlphaRef;
    float AlphaMipBias;
    float WindSkewConstantFactor;
    float WindSkewRandomFactor;
    float WindSkewSpeedFactor;
    unsigned char CastShadows : 1;
    unsigned char ReceiveShadows : 1;
    unsigned char IsRepeatedMesh : 1;
    unsigned char IsZSprite : 1;
    unsigned char AlphaIsBoolean : 1;
    unsigned char HasLandscapeNormalLighting : 1;
    unsigned char TiltToSlope : 1;
    unsigned char HasWindSkew : 1;
    CEngineLocalDetailObjectDef& operator=(CEngineLocalDetailObjectDef const&);
};

#ifdef _MSC_VER
FABLE_STATIC_ASSERT(sizeof(CParentDefClassBase) == 0x3c);
FABLE_STATIC_ASSERT(offsetof(CParentDefClassBase, _nativeBaseTail) == 0x04);
FABLE_STATIC_ASSERT(offsetof(CEngineLocalDetailObjectDef, Mesh) == 0x3c);
FABLE_STATIC_ASSERT(offsetof(CEngineLocalDetailObjectDef, WindSkewSpeedFactor) == 0x80);
FABLE_STATIC_ASSERT(sizeof(CEngineLocalDetailObjectDef) == 0x88);
#endif

CEngineLocalDetailObjectDef& CEngineLocalDetailObjectDef::operator=(CEngineLocalDetailObjectDef const& other)
{
    CParentDefClassBase::operator=(((CEngineLocalDetailObjectDef&)other));
    Mesh = ((CEngineLocalDetailObjectDef&)other).Mesh;
    ShadowMesh = ((CEngineLocalDetailObjectDef&)other).ShadowMesh;
    Probability = ((CEngineLocalDetailObjectDef&)other).Probability;
    ThemeBlendThreshold = ((CEngineLocalDetailObjectDef&)other).ThemeBlendThreshold;
    Scale = ((CEngineLocalDetailObjectDef&)other).Scale;
    ScaleRandomElement = ((CEngineLocalDetailObjectDef&)other).ScaleRandomElement;
    FadeStart = ((CEngineLocalDetailObjectDef&)other).FadeStart;
    FadeEnd = ((CEngineLocalDetailObjectDef&)other).FadeEnd;
    ZSpriteMesh = ((CEngineLocalDetailObjectDef&)other).ZSpriteMesh;
    ZSpriteFadeStart = ((CEngineLocalDetailObjectDef&)other).ZSpriteFadeStart;
    ZSpriteFadeEnd = ((CEngineLocalDetailObjectDef&)other).ZSpriteFadeEnd;
    SlopeFadeStart = ((CEngineLocalDetailObjectDef&)other).SlopeFadeStart;
    SlopeFadeEnd = ((CEngineLocalDetailObjectDef&)other).SlopeFadeEnd;
    AlphaRef = ((CEngineLocalDetailObjectDef&)other).AlphaRef;
    AlphaMipBias = ((CEngineLocalDetailObjectDef&)other).AlphaMipBias;
    WindSkewConstantFactor = ((CEngineLocalDetailObjectDef&)other).WindSkewConstantFactor;
    WindSkewRandomFactor = ((CEngineLocalDetailObjectDef&)other).WindSkewRandomFactor;
    WindSkewSpeedFactor = ((CEngineLocalDetailObjectDef&)other).WindSkewSpeedFactor;
    CastShadows = ((CEngineLocalDetailObjectDef&)other).CastShadows;
    ReceiveShadows = ((CEngineLocalDetailObjectDef&)other).ReceiveShadows;
    IsRepeatedMesh = ((CEngineLocalDetailObjectDef&)other).IsRepeatedMesh;
    IsZSprite = ((CEngineLocalDetailObjectDef&)other).IsZSprite;
    AlphaIsBoolean = ((CEngineLocalDetailObjectDef&)other).AlphaIsBoolean;
    HasLandscapeNormalLighting = ((CEngineLocalDetailObjectDef&)other).HasLandscapeNormalLighting;
    TiltToSlope = ((CEngineLocalDetailObjectDef&)other).TiltToSlope;
    HasWindSkew = ((CEngineLocalDetailObjectDef&)other).HasWindSkew;
    return *(CEngineLocalDetailObjectDef*)((this));
}