// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test exercises a hand-written stand-in, not the candidate)
// CEngineVideoOptionsDef::operator=(const CEngineVideoOptionsDef&) -- def copy with the CDefClassBase/CParentDefClassBase chain inlined, then the video-option fields
// Leaf: ??4CEngineVideoOptionsDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00434450, 240 bytes.
// Callees: CDefClassBase's polymorphic root operator= @ 0x00431F60 (copies +0x04..+0x18; manifest name
//   "CTCPhysicsBase::ConstructFromParams" is propagated) and SubDefInfoMap's 12-byte vector operator= @ 0x00431F90.
// Layout: same def base chain as the landed CFrontEndDef::operator= 0x00432E60 -- the retail CParentDefClassBase is
//   byte-packed (dword at +0x25, vector at +0x29, sorted flag at +0x36 are all unaligned in the retail copy).
//   CEngineVideoOptionsDef fields use the PDB names/types, 4 bytes earlier than the Ego_r layout (base is 0x3c in TLC).
// Base classes from the shared headers (2026-12-28): engine/CResource.h, CDefClassBase.h, CParentDefClassBase.h and CVectorMap.h, with the switches of the landed
//   0x004321F0 of the same unit. The class of the row itself keeps its small declaration, because the shared one leaves operator= to the compiler
//   (it is compiler-generated in the PDBs) and the function would then be inline.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CRESOURCE_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

class CEngineVideoOptionsDef : public CParentDefClassBase { public:
    long  HiresTextureMemory;                           // +0x3c
    float LODErrorTolerance;                            // +0x40
    float CharacterLODErrorTolerance;                   // +0x44
    float DrawDistanceMultiplier;                       // +0x48
    float DrawDistanceMinimum;                          // +0x4c
    float DrawDistanceMaximum;                          // +0x50
    float RepeatedMeshDrawDistanceFactor;               // +0x54
    float MinimumZSpriteAsMeshDistance;                 // +0x58
    float MaximumZSpriteAsMeshDistance;                 // +0x5c
    float ZSpriteDrawDistanceMultiplier;                // +0x60
    long  ShadowBufferSize;                             // +0x64
    float ShadowDistanceScale;                          // +0x68
    bool  Enable2DDisplacement;                         // +0x6c
    bool  Enable3DDisplacement;                         // +0x6d
    bool  EnableGlow;                                   // +0x6e
    bool  EnableRadialBlur;                             // +0x6f
    bool  EnableWaterReflection;                        // +0x70
    bool  EnableWeatherEffects;                         // +0x71
    bool  EnableColourFilter;                           // +0x72
    bool  EnableRepeatedMeshes;                         // +0x73
    float WeatherDensity;                               // +0x74
    CEngineVideoOptionsDef& operator=(const CEngineVideoOptionsDef& other);
};

CEngineVideoOptionsDef& CEngineVideoOptionsDef::operator=(const CEngineVideoOptionsDef& other)
{
    CParentDefClassBase::operator=(other);
    HiresTextureMemory = other.HiresTextureMemory;
    LODErrorTolerance = other.LODErrorTolerance;
    CharacterLODErrorTolerance = other.CharacterLODErrorTolerance;
    DrawDistanceMultiplier = other.DrawDistanceMultiplier;
    DrawDistanceMinimum = other.DrawDistanceMinimum;
    DrawDistanceMaximum = other.DrawDistanceMaximum;
    RepeatedMeshDrawDistanceFactor = other.RepeatedMeshDrawDistanceFactor;
    MinimumZSpriteAsMeshDistance = other.MinimumZSpriteAsMeshDistance;
    MaximumZSpriteAsMeshDistance = other.MaximumZSpriteAsMeshDistance;
    ZSpriteDrawDistanceMultiplier = other.ZSpriteDrawDistanceMultiplier;
    ShadowBufferSize = other.ShadowBufferSize;
    ShadowDistanceScale = other.ShadowDistanceScale;
    Enable2DDisplacement = other.Enable2DDisplacement;
    Enable3DDisplacement = other.Enable3DDisplacement;
    EnableGlow = other.EnableGlow;
    EnableRadialBlur = other.EnableRadialBlur;
    EnableWaterReflection = other.EnableWaterReflection;
    EnableWeatherEffects = other.EnableWeatherEffects;
    EnableColourFilter = other.EnableColourFilter;
    EnableRepeatedMeshes = other.EnableRepeatedMeshes;
    WeatherDensity = other.WeatherDensity;
    return *this;
}
