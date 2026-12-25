#ifndef FABLE_ENGINE_CTCEFFECTONDIE_H
#define FABLE_ENGINE_CTCEFFECTONDIE_H
#include "engine/CTCBase.h"
#include "fable_string.h"

#ifdef FABLE_RETAIL_VT_CTCEFFECTONDIE
class CCharString; enum ETCInterfaceType;
#endif
class CTCEffectOnDie : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCEFFECTONDIE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCEffectOnDie(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCEffectOnDie();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnDie();
#endif
public:
    void SetEffect(long effect) { Effect = effect; }
#ifdef FABLE_RETAIL_GHOST_SWORD_FIXTURE_PASS27
#ifndef FABLE_RETAIL_VT_CTCEFFECTONDIE
    CTCEffectOnDie(CThing&);
#endif
#endif
    void SetTimer(long timer) { Timer = timer; }
    void SetAlphaFadeOutTimer(long fade_out_timer) { FadeOutTimer = fade_out_timer; }
    void SetSoundEffect(const CCharString& sound) { DeathSoundCriteria = sound; }
private:
    bool StartedNonRecoverableFadeout;
    long Effect;
    long Timer;
    long FadeOutTimer;
    CCharString DeathSoundCriteria;
    bool Pausable;
    bool Paused;
};
FABLE_STATIC_ASSERT_AT(21, sizeof(CTCEffectOnDie) == 0x24);
#endif
