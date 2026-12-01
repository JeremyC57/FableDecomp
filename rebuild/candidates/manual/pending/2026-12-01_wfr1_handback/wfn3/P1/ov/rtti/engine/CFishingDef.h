#ifndef FABLE_ENGINE_CFISHINGDEF_H
#define FABLE_ENGINE_CFISHINGDEF_H
#ifdef FABLE_RETAIL_CFISHINGDEF_PASS22
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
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
    // Opt-in (wfn3 F-B1-4, row 0x004E0DCF the scalar deleting destructor): declarations only, no layout change. The overrides retail's
    // vftable 0x012418C4 holds in slots 18-20 (rtti-vtables-full.tsv), in the base-class spellings; without them the class is abstract
    // and VC7.1 cannot emit its vftable / deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT(offsetof(CFishingDef,FishingSpotMinDepth)==0x38);
FABLE_STATIC_ASSERT(sizeof(CFishingDef)==0x7c);
#endif
#endif
// Retail opt-in (Codex pass22): full both-PDB CFishingDef,existing retail base and12-byte vector; no new packing.
