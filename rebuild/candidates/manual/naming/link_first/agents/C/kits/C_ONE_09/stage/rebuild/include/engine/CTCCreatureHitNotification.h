#ifdef FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#ifndef FABLE_ENGINE_CTCCREATUREHITNOTIFICATION_H
#define FABLE_ENGINE_CTCCREATUREHITNOTIFICATION_H
#include "engine/CTCBase.h"
#include "engine/CEnginePrimitiveWeaponTrail.h"
#ifdef FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
namespace NCreatureHitNotification {
class CFlash {
public:
#ifdef FABLE_RETAIL_CREATURE_HIT_FLASH_COPY
    CFlash() {}
    CFlash(const CFlash& other);
#endif
    std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> FlashGeometry;
    long CreationFrame;
};
}
class CTCCreatureHitNotification : public CTCBase {
public:
#ifdef FABLE_RETAIL_CREATURE_HIT_LIFETIME
    // Retail 004E7F9F builds the concrete class. Its two CTCBase overrides
    // occupy slots 21 and 22 in the 28-entry table at 012436CC.
    CTCCreatureHitNotification(CThing& thing);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
#endif
#ifdef FABLE_RETAIL_CREATURE_HIT_DRAW
    void DrawHitNotification(const class CEnginePrimitivePrepareInfo& info) const;
#endif
    void SetHitNotification(const CThing& attacker);
#ifdef FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_UPDATE_ONE
    // Opt-in (row 0x008650E0): declaration only.
    void UpdateHitNotification();
#endif
#ifdef FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_STATGETINTERFACETYPE
    // Opt-in (row 0x00859EF0, the key of CThing::GetTC): ?StatGetInterfaceType@CTCCreatureHitNotification@@SI?AW4ETCInterfaceType@@XZ. No layout change.
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_CREATURE_HIT_NOTIFICATION; }
#endif
private:
    std::vector<NCreatureHitNotification::CFlash> Flashes;
};
FABLE_STATIC_ASSERT_AT(34, sizeof(NCreatureHitNotification::CFlash)==8);
FABLE_STATIC_ASSERT_AT(35, sizeof(CTCCreatureHitNotification)==24);
#endif
#endif
#endif
