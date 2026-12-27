// CTCHeroExperience::GetOnHitSound() const -- the sound for the intensity of the hit
// Leaf: ?GetOnHitSound@CTCHeroExperience@@QBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D8BF0, 172 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: GetOnHitSoundIntensity 0x006D86D0, CDefString::operator CCharString.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_ONHITSOUND
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroExperienceDef.h"

CCharString CTCHeroExperience::GetOnHitSound() const
{
    long intensity = GetOnHitSoundIntensity();
    for (std::map<long, CDefString>::const_iterator it = PDef->SoundIntensityThresholds.begin(); it != PDef->SoundIntensityThresholds.end(); ++it) {
        if (intensity <= it->first)
            return CCharString(it->second);
    }
    return CCharString(PDef->SoundIntensityThresholds.begin()->second);
}
