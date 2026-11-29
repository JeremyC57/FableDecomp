#ifndef FABLE_ENGINE_CTCCREATURETINTEFFECT_H
#define FABLE_ENGINE_CTCCREATURETINTEFFECT_H
#ifdef FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
// Ego_r and FableWin class layouts, with the native STLport container sizes.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesCreatureTintDef;
class CTCCreatureTintEffect : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_CREATURE_TINT_EFFECT; }
private:
    CDefPointer<const CSpecialAbilitiesCreatureTintDef> PDef;
    long CurTime, FadeInTime;
    bool StartFadeOut;
    long FadeOutTimeStart, FadeOutTime;
    std::vector<CIntelligentPointer<CThing> > TintList;
    long Color[4];
};
FABLE_STATIC_ASSERT(sizeof(CTCCreatureTintEffect) == 0x40);
#endif
#endif
