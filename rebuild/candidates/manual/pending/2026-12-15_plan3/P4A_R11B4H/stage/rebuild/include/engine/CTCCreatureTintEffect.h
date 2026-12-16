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
#ifdef FABLE_RETAIL_CTCCREATURETINTEFFECT_ONREMOVE
// PLAN4 P4A_R11B4H (ruling F1-H2, an override of the existing CTCBase slot 2; no new slot): Ego_r.pdb + FableWin.pdb declare a public virtual
// OnRemove in CTCCreatureTintEffect; retail vftable 0x0126F13C slot 2 = 0x007CF0A0 (tail call to FinalCleanup 0x007CF040). Declaration only (no layout change).
public:
    virtual void OnRemove();                                         // slot 2, 0x007CF0A0
private:
    void FinalCleanup();                                             // 0x007CF040 ?FinalCleanup@CTCCreatureTintEffect@@AAEXXZ
public:
#endif // FABLE_RETAIL_CTCCREATURETINTEFFECT_ONREMOVE
private:
    CDefPointer<const CSpecialAbilitiesCreatureTintDef> PDef;
    long CurTime, FadeInTime;
    bool StartFadeOut;
    long FadeOutTimeStart, FadeOutTime;
    std::vector<CIntelligentPointer<CThing> > TintList;
    long Color[4];
};
FABLE_STATIC_ASSERT_AT(21, sizeof(CTCCreatureTintEffect) == 0x40);
#endif
#endif
