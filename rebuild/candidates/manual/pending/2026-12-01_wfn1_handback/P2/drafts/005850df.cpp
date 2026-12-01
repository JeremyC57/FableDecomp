#pragma optimize("s",on)
// Byte-exact reconstruction of CTCInventory::SetHighlightedItemAsQuickAccessItem @ 0x005850df
// Leaf: ?SetHighlightedItemAsQuickAccessItem@CTCInventory@@QAEXJ@Z
// cc=__fastcall ret=void params=CTCInventory*, long
// Modeled as a real C++ member so VC7.1 emits __fastcall (this in ecx, long on stack).
// WN1B (wfn1, 2026-12-01; one-binder closure): the 0x00584157 callee is CTCInventory::SetThingAsQuickAccessItem(long, long, bool)
//   (Ego_r.pdb / FableWin.pdb ?SetThingAsQuickAccessItem@CTCInventory@@QAEXJJ_N@Z, the target's self; engine/CTCInventory.h
//   declares it and the landed 0x0058509F binds it): the highlighted item is the def index (a long), the third argument `false`
//   (`push 0`). Was the stand-in ?AddQuickAccess@CTCInventory@@QAEXPAUCItem@@JH@Z. The GetHighlightedItem stand-in (0x005BCAE3,
//   returning CItem*) is HEAD debt left as is (its target's self is itself a stand-in), so its result is passed as the long index.
// Leaf line added (the HEAD source had none; the tracker self is ?SetHighlightedItemAsQuickAccessItem@CTCInventory@@QAEXJ@Z,
//   Ego_r.pdb / FableWin.pdb).

struct CItem;

class CTCInventory { public:
    CItem* GetHighlightedItem();                       // @ 0x5bcae3
    void SetThingAsQuickAccessItem(long thingIndex, long slot, bool assign);   // @ 0x584157
    void SetHighlightedItemAsQuickAccessItem(long arg);
};

void CTCInventory::SetHighlightedItemAsQuickAccessItem(long arg)
{
    CItem* item = GetHighlightedItem();
    if (item)
    {
        SetThingAsQuickAccessItem((long)item, arg, false);
    }
}
