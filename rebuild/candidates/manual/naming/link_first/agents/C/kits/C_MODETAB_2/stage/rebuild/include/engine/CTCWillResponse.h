#ifndef FABLE_ENGINE_CTCWILLRESPONSE_H
#define FABLE_ENGINE_CTCWILLRESPONSE_H
// Original types: Ego_r and FableWin TPI; named donor calls and native field accesses.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
class CWillResponseDef;
class CTCWillResponse:public CTCBase {
public:
#ifdef FABLE_RETAIL_CTCWILLRESPONSE_THINGQUERIES
 // Retail opt-in (row 0x00795300): Ego_r.pdb / FableWin.pdb ?IsThingNotBloodyWillableAtAll@CTCWillResponse@@SI_NPBVCThing@@@Z
 // (0x007E45D0), ?IsThingEpicSpellable@..@@SI_NPBVCThing@@@Z (0x007E46D0), ?IsThingEpicPowerExplodable@..@@SI_NPBVCThing@@@Z (0x007E4680).
 static bool FABLE_FASTCALL IsThingNotBloodyWillableAtAll(const CThing*);   // 0x007E45D0
 static bool FABLE_FASTCALL IsThingEpicSpellable(const CThing*);            // 0x007E46D0
 static bool FABLE_FASTCALL IsThingEpicPowerExplodable(const CThing*);      // 0x007E4680
#endif
#ifdef FABLE_RETAIL_CTCWILLRESPONSE_FORCEPUSHABLE
 // MC2 opt-in (2026-12-19, row 0x007A56B0 CTCForcePushPower::FrameUpdate): Ego_r.pdb + FableWin.pdb
 // ?IsThingForcePushable@CTCWillResponse@@SI_NPBVCThing@@@Z (retail 0x007E4430, landed). Declaration only; no layout change.
 static bool FABLE_FASTCALL IsThingForcePushable(const CThing*);   // 0x007E4430
#endif
 static void FABLE_FASTCALL SetThingIsForcePushable(CThing*,bool);
#ifdef FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET
 // Opt-in (account C, 2026-12-24, row 0x008D6A30): Ego_r.pdb + FableWin.pdb ?SetThingIsEpicSpellable@CTCWillResponse@@SIXPAVCThing@@_N@Z. Declaration only.
 static void FABLE_FASTCALL SetThingIsEpicSpellable(CThing*,bool);   // 0x007E4330
#endif
 static void FABLE_FASTCALL SetThingAsNotBloodyWillableAtAll(CThing*,bool);
private:
 CDefPointer<const CWillResponseDef> PDef;
 bool IsForcePushable:1;bool IsLifeDrainable:1;bool IsLightningable:1;bool IsNotBloodyWillable:1;bool IsAbleToBeLifted:1;bool IsEpicPowerExplodable:1;bool IsEpicSpellable:1;
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CTCWillResponse)==20);
#endif
