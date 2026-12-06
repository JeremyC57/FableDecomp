#ifndef FABLE_ENGINE_CFISHINGDEF_H
#define FABLE_ENGINE_CFISHINGDEF_H
#ifdef FABLE_RETAIL_CFISHINGDEF_PASS22
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
class CFishingDef:public CSubDefClassBase {
public:
 std::vector<long> FishTypes;
 float FishingSpotProximity,FishingSpotMinDepth,FishingSpotMinHeightDiff,FishingSpotMaxHeightDiff;
 long PointsPerFishingLevel;
 float SlowFishingSpeed,NormalFishingSpeed,FastFishingSpeed,FastestFishingSpeed;
 float FishWeightRainMult,FishWeightSnowMult,FishWeightMistMult;
 float BaseWaitPeriodSeconds,MaxRandomWaitPeriodSeconds,HookWindowSeconds;
 long BaseHookPresses,MaxRandomHookPresses;
 float StrainIncreasePerPress;
#ifdef FABLE_RETAIL_CFISHINGDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WN3A-1; unit 0x004DE8F5 the implicit constructor + 0x004E0DCF the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x012418C4 holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x007B1F10, Copy 0x004E2C4D, GetSizeofClass 0x004DE912), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CFISHINGDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004E0DB9 CFishingDef::Alloc): the static allocator ?Alloc@CFishingDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(17, offsetof(CFishingDef,FishingSpotMinDepth)==0x38);
FABLE_STATIC_ASSERT_AT(18, sizeof(CFishingDef)==0x7c);
#endif
#endif
// Retail opt-in (Codex pass22): full both-PDB CFishingDef,existing retail base and12-byte vector; no new packing.
