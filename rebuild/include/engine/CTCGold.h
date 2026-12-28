#ifndef FABLE_ENGINE_CTCGOLD_H
#define FABLE_ENGINE_CTCGOLD_H
// New header (chunk 2039, row 0x006ACA30 CThingPlayerCreature::OnCollisionWithObject): the gold thing component on the polymorphic
// CTCBase (define FABLE_RETAIL_CTCBASE). Ego_r.pdb CTCGold is 16 bytes, Gold at +0x0C (struct_layouts_egor.tsv). FableWin.pdb
// ?StatGetInterfaceType@CTCGold@@SI?AW4ETCInterfaceType@@XZ = TCI_GOLD 204 (the row's PeekTC key 0CCh); Ego_r.pdb / FableWin.pdb
// ?GetGold@CTCGold@@QBEJXZ, out of line in retail at 0x007CBDC0 (landed under that spelling).
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CTCGold : public CTCBase {
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_GOLD; }
#ifdef FABLE_RETAIL_REWARD_PICKUP_PASS27
    void SetGold(long gold) { Gold=gold; }
#endif
#ifdef FABLE_RETAIL_CTCGOLD_ADDGOLD
    // Opt-in (account C, row 0x0089DC70 CGameScriptInterface::EntityGiveGold): ?AddGold@CTCGold@@QAEXJ@Z is a function symbol of
    // FableWin.pdb and Ego_d.pdb (Ego_r.pdb and Fable.exe have none); expanded at 0x0089DCBD..0x0089DCC6. No layout change.
    void AddGold(long gold) { Gold += gold; }
#endif
    long GetGold() const;                                                // 0x007CBDC0
private:
    long Gold;                                                           // +0x0c
};
#endif
