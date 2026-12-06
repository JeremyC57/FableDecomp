#ifndef FABLE_ENGINE_CENGINEVIDEOOPTIONSDEF_H
#define FABLE_ENGINE_CENGINEVIDEOOPTIONSDEF_H
// New header (chunk 731, 2026-11-03; one model, no class macro): the def class CEngineVideoOptionsDef : CDefClassBase (Ego_r.pdb / FableWin.pdb
// ??0/??_E/Alloc/Copy/GetSizeofClass spellings). sizeof 0x78: retail ?GetSizeofClass@CEngineVideoOptionsDef@@UAEKXZ 0x00434110 returns it
// (`mov eax,0x78 ; ret`); scalar deleting destructor 0x00434220, Copy 0x00434440. CEngine::Initialise 0x00B26360 holds it through
// CDefPointer<const CEngineVideoOptionsDef> and publishes the raw pointer. Own members are not modelled yet (one opaque block after the packed
// 0x25-byte CDefClassBase; the quarantined generated model engine/_quarantine/CEngineVideoOptionsDef.h lists the Ego_r names).
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS
// Retail opt-in (Codex pass22): native RTTI proves CParentDefClassBase, not CDefClassBase.
// Both PDBs name the fields; native00B32010 reads +48..60 and +73; native size78.
#include "engine/CParentDefClassBase.h"
class CEngineVideoOptionsDef : public CParentDefClassBase {
public:
    long HiresTextureMemory;
    float LODErrorTolerance, CharacterLODErrorTolerance;
    float DrawDistanceMultiplier, DrawDistanceMinimum, DrawDistanceMaximum;
    float RepeatedMeshDrawDistanceFactor;
    float MinimumZSpriteAsMeshDistance, MaximumZSpriteAsMeshDistance;
    float ZSpriteDrawDistanceMultiplier;
    long ShadowBufferSize;
    float ShadowDistanceScale;
    bool Enable2DDisplacement, Enable3DDisplacement, EnableGlow, EnableRadialBlur;
    bool EnableWaterReflection, EnableWeatherEffects, EnableColourFilter, EnableRepeatedMeshes;
    float WeatherDensity;
#ifdef FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PARENT_OVERRIDES
    // Opt-in (DEF11, 2026-12-06, row 0x00434540 CEngineVideoOptionsDef::Alloc; use with _PASS22_FIELDS): the def overrides, declarations
    // only (no layout change). Ego_r.pdb + FableWin.pdb: ?Alloc@CEngineVideoOptionsDef@@SIPAVCDefClassBase@@XZ (public static),
    // Transfer / Copy / GetSizeofClass (public virtual; GetSizeofClass 0x00434110, Copy 0x00434440). Both PDBs' type records mark the
    // default ctor, copy ctor, operator= and the virtual dtor compiler-generated (R1: not declared).
    static class CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(class CPersistContext&);
    virtual void Copy(const class CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#else
#include "engine/CDefClassBase.h"
class CEngineVideoOptionsDef : public CDefClassBase {
#ifdef FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_HIRESTEXTUREMEMORY
    // Retail opt-in (wfE7, row 0x00B3CB30): Ego_r.pdb member HiresTextureMemory (long; Ego_r +0x40, retail +0x3C: the CEngineResourceManager
    // ctor reads PeekVideoOptionsDef(..).HiresTextureMemory at +0x3C, 0x00B3D823, as the landed CEngine::SetVideoOptions 0x00B24690 does).
private:
    unsigned char _pad_0x25[0x3c - 0x25];
public:
    long HiresTextureMemory;                                             // +0x3C
private:
    unsigned char _pad_0x40[0x78 - 0x40];
#else
private:
    unsigned char _pad_0x25[0x53];                                       // +0x25 members not modelled yet
#endif
#ifdef FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CEngineVideoOptionsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
#endif
FABLE_STATIC_ASSERT_AT(14, sizeof(CEngineVideoOptionsDef) == 0x78);
#endif // FABLE_ENGINE_CENGINEVIDEOOPTIONSDEF_H
