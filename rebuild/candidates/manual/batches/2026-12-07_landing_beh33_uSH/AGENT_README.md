# runs/uSH (agent BEH33, 2026-12-07): the shop PerformAction ports 0x00849700 / 0x00849380 -- 0x004C7A70's last made-up binders -- READY (HEAD alone)

| address | change | grade |
|---|---|---|
| 0x00849700 | `?PerformAction@CCreatureAction_StealThingFromShop@@UAEXXZ` (self unchanged) full port: the row class is declared on engine/CCreatureActionBase.h (retail 0xa8 view; Ego_r member PThingToSteal +0xa8), every other local model (CCharString, CThing + the GetCheckedTC / GetTC / GetInterface / CreateThingAt helpers, CThingObject, CThingCreatureBase, CMainGameComponent, CTCInventoryItem, NInventory::CTCInventoryBase, CSubtitleRenderer, CPlayerGui, CMessageEventManager, CWorld, CTCOwnedEntity) replaced by the engine headers | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test); 224 / 224 instructions |
| 0x00849380 | `?PerformAction@CCreatureAction_BuyThingFromShop@@UAEXXZ` (self unchanged) full port, the same set plus CTCHeroStats.h / CTCStockItem.h / CTCShop.h / CTCEntityEvents.h; the row class (Ego_r PThingForSale +0xa8) and NEntityEvents::CEventSoldItem (no engine header; Ego_r ThingBuyingItem +0x08 / ItemSold +0x10 / KillSoldItem +0x18, sizeof 0x1c = retail `push 1Ch`; the CEventReceivedItem twin) declared on their shared bases | RELOCATION_MATCH PASS strict (HEAD test); 279 / 279 instructions |

Callee rebinds (PDB spellings): 0x004C7A70 `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ` (Ego_r + FableWin; CThing.h retail; already bound
w 0x00728000) in both rows; 0x005D9050 `?GetMaxNumberOfItems@CTCInventoryItem@@QBEJXZ` (Ego_r 0x00559FA0 + FableWin 0x01E00D80) in 0x00849380 (was the
made-up GetMaxNumberItems); 0x0084AF30 `??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z` (Ego_r 0x005261A0 + FableWin 0x01DDDA50; was the pointer spelling, in no PDB set).
The font through `CMainGameComponent::PeekCutSceneMainFont()` (Ego_r, `_TEXTBANK`), the renderer through `CPlayerGui::GetSubtitleRenderer()`
(FableWin, inline), the owner through `CTCOwnedEntity::GetPOwner()` (FableWin, inline), the price through the new `CTCStockItem::GetPrice()` (FableWin
only: one PDB set, inline in retail).

Headers (add-only, declarations / one inline accessor, overlay in HEADERS/; neither header is in BRIEF_DEF27's set nor BEH's named set):
- CTCInventoryItem.h `FABLE_RETAIL_CTCINVENTORYITEM_GETMAXNUMBEROFITEMS_MEMBER`: `long GetMaxNumberOfItems() const;` (0x005D9050).
- CTCStockItem.h `FABLE_RETAIL_CTCSTOCKITEM_GETPRICE`: `long GetPrice() const { return Price; }` (FableWin.pdb 0x01DDDB60, one PDB set).
hdrcheck2 (logs/hdrcheck2.txt): both CHANGED, default and all 50 macro checks `=same`. Includer proof (incproof.sh): 183 includers, 183 SAME / 0 DIFF / 0 ERR.
Diffs: logs/*.h.diff.

Checks: pk 0x00849700 EQ=4 NEQ=0, 0x00849380 EQ=5 NEQ=0; GATE2 OK 2/2; relocation symbols (logs/relocs.txt): every `??` symbol is an existing
reloc_bindings line except the CEventSoldItem reference ctor, which TABLE_CHANGES adds (replace). vland WARN RELOC_NAME on 0x005D9050 (catalog label
NInventory::CCategory::GetCategoryIdentifier, propagated; self stand-in) is pre-existing. land_check pre (no-claim copy, overlay HEADERS/): PASS.

Tables (TABLE_CHANGES.tsv, every line witnessed in this run): delete `?PeekComponent@CThing@@QAEPAV...` (w 0x00849700) and
`?GetMainGameComponent@CThing@@QAEPAV...` (w 0x00849380) -> 0x004C7A70; delete `?GetMaxNumberItems@CTCInventoryItem@@QBEJXZ` -> 0x005D9050 (w 0x00849380);
replace the CEventSoldItem pointer ctor spelling with the Ego_r reference one -> 0x0084AF30 (w 0x00849380).
EXPECTED_MOVES (trksim2): 0x004C7A70 split_fixable -> agree_pdb; 0x0084AF30 split_unknown -> split_fixable (its self is still the stand-in `...@PAX0_N@Z`).
The two rows are one unit for the 0x004C7A70 move (either alone leaves one made-up binder).
