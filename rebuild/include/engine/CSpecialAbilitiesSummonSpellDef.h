#ifndef FABLE_ENGINE_CSPECIALABILITIESSUMMONSPELLDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESSUMMONSPELLDEF_H
// CSpecialAbilitiesSummonSpellDef: base class and members of Ego_r.pdb with Fable.exe's 12-byte vector. The constructor 0x0079A6E0 reads
// BaseSummonCreatureName at +0x48 and FadeInTime at +0x4C, GetResetCreatureManaCost 0x0079A610 reads ResetCreatureManaCost at +0x54.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesSummonSpellDef : public CParentDefClassBase {
public:
    std::vector<float> TimeOfSummon;               // +0x3c
    CDefString         BaseSummonCreatureName;     // +0x48
    float              FadeInTime;                 // +0x4c
    float              FadeOutTime;                // +0x50
    long               ResetCreatureManaCost;      // +0x54
    std::vector<long>  SummonTintColour;           // +0x58
    CCharString        EyeLeftDummyPointName;      // +0x64
    CCharString        EyeRightDummyPointName;     // +0x68
};
#endif
