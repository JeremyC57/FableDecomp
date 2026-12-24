// NCreatureMode::CModeSitChairSleeping::CModeSitChairSleeping(CThing& thing) -- Initialise the sitting mode and its two animation groups.
// Leaf: ??0CModeSitChairSleeping@NCreatureMode@@QAE@AAVCThing@@@Z
// Identity: retail RTTI01292398 proves owner; strings and CModeSitBase008d7ca0/SetGroups0073e040 prove construction.
// Layout: CModeSitBase is44bytes; Filter+44 is CAnimFilterOf2Groups20bytes. PDB fields and retail ctor stores agree.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeSitFloor.h (CModeSitBase) and engine/CAnimFilterOf2Groups.h in place of the local copies; the class table 0x01292398 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_FRAMEUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ANIMUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ONACTIVATE
#define FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeSitFloor.h"
#include "engine/CAnimFilterOf2Groups.h"
namespace NCreatureMode {
class CModeSitChairSleeping : public CModeSitBase {
public:
    CModeSitChairSleeping(CThing& thing);                                // 0x009381B0
    virtual unsigned long GetType() const;                               // slot 1, 0x00938230
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00938240
private:
    CAnimFilterOf2Groups Filter;                                         // +0x2c
};
CModeSitChairSleeping::CModeSitChairSleeping(CThing& thing)
    : CModeSitBase(thing), Filter("SIT_CHAIR", "SIT_CHAIR_SLEEPING")
{
}
}
