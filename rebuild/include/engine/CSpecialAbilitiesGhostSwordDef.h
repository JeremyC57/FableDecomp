#ifndef FABLE_ENGINE_CSPECIALABILITIESGHOSTSWORDDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESGHOSTSWORDDEF_H
// CSpecialAbilitiesGhostSwordDef: base class and members of Ego_r.pdb. The constructor 0x007C5560 reads FadeInTime at +0x4C.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
class CSpecialAbilitiesGhostSwordDef : public CParentDefClassBase {
public:
    float TimeOfSummon[4];      // +0x3c
    float FadeInTime;           // +0x4c
    float FadeOutTime;          // +0x50
    float CreationDistance;     // +0x54
};
#endif
