#ifndef FABLE_ENGINE_CTCGIFT_H
#define FABLE_ENGINE_CTCGIFT_H
#ifdef FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#include "engine/CTCBase.h"
#ifdef FABLE_RETAIL_CTCGIFT_HASGIFTTYPE
#include "engine/CGiftDef.h"   // EGiftType
#endif
// Original RTTI and both PDBs identify CTCBase and the three const predicates.
class CTCGift : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_GIFT; }
    bool IsFriendly() const;
    bool IsRomantic() const;
    bool IsOffensive() const;
#ifdef FABLE_RETAIL_CTCGIFT_HASGIFTTYPE
    // Opt-in (LF1 link-first, 2026-12-19, rows 0x008FA280 / 0x008FA2E0 / 0x008FA2F0 / 0x008FA300): Ego_r.pdb + FableWin.pdb
    // ?HasGiftType@CTCGift@@ABE_NW4EGiftType@@@Z (private const), out of line at 0x008FA280; its only callers are the three predicates
    // above (IsFriendly pushes 0, IsRomantic 1, IsOffensive 2). Declaration only.
private:
    bool HasGiftType(EGiftType type) const;                                     // 0x008FA280
#endif
};
#endif
#endif
