#ifndef FABLE_ENGINE_CTCDRUMBLE_H
#define FABLE_ENGINE_CTCDRUMBLE_H
#if defined(FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31) || defined(FABLE_RETAIL_RUMBLE_CREATE_PASS31)
// Ego_r and FableWin class layouts, with the native STLport container sizes.
#include "engine/CTCDriverBase.h"
#include "engine/CDefPointer.h"
#include "engine/NCreatureActionEvents.h"
class CRumbleDef;
class CTCDRumble : public CTCDriverBase {
public:
#ifdef FABLE_RETAIL_RUMBLE_ACTIVATION_PASS33
    virtual void OnInitialActivate();
#endif
    static CThing* FABLE_FASTCALL Create(const C3DVector& targetpos, EQuakeStrength strength,
                                         EQuakeLength length, bool global);
#ifdef FABLE_RETAIL_RUMBLE_CREATE_PASS31
    // Ego_r and FableWin agree on this overload. CameraEarthquakeIntensityAtPos calls it.
    static CThing* FABLE_FASTCALL Create(const C3DVector& targetpos, float strength, float length, bool global);
#endif
private:
    CDefPointer<const CRumbleDef> PDef;
    float Strength, Length;
    bool GlobalRumble;
    long LifeTimer;
};
FABLE_STATIC_ASSERT_AT(19, sizeof(CTCDRumble) == 0x20);
#endif
#endif
