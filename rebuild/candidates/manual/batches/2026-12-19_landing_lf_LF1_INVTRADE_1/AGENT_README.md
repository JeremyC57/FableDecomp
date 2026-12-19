# LF1_INVTRADE_1: CTCInventoryTrade's six item string getters get their PDB names instead of the shared AddChildPrimitive stand-in

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_INVTRADE_1.tsv`, `logs/edits.patch`). Built at a2e50a6c52. Gated at a2e50a6c52: `KIT_LF1_INVTRADE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x0059B6BC `?GetSellItemIconString@CTCInventoryTrade@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x0059B6C2 `?GetSellItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x0059B6C8 `?GetBuyItemIconString@CTCInventoryTrade@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x0059B6CE `?GetBuyItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x0059B6D4 `?GetWantedItemIconString@CTCInventoryTrade@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x0059B6DA `?GetWantedItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`).

**Headers.** Guarded add-only opt-in `FABLE_RETAIL_CTCINVENTORYTRADE_ITEMSTRINGS` in rebuild/include/engine/CTCInventoryTrade.h: six `static const CCharString& FABLE_FASTCALL Get{Sell,Buy,Wanted}Item{Icon,Description}String();` declarations (static members: no layout change, sizeof unchanged).

**Fidelity.** Each body is `mov eax,<string>; ret`; the string objects are the trade TU's anonymous-namespace globals, which a row cannot name, so the reference keeps HEAD's typed-in address (baked_address, unchanged from HEAD).

**Link items cleared (6).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 0059b6bc split_fixable -> agree_pdb; 0059b6c2 split_fixable -> agree_pdb; 0059b6c8 split_fixable -> agree_pdb; 0059b6ce split_fixable -> agree_pdb; 0059b6d4 split_fixable -> agree_pdb; 0059b6da split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCInventoryTrade's six item string getters get their PDB names instead of the shared AddChildPrimitive stand-in, 6 rows, 6 tracker moves (LF1 kit LF1_INVTRADE_1)`
- Body: `Link-first group 1: 0x0059B6BC..0x0059B6DA defined the shared stand-in ?AddChildPrimitive@@YIHXZ (31 rows); they now define the Ego_r/FableWin static getters CTCInventoryTrade::Get{Sell,Buy,Wanted}Item{Icon,Description}String on the shared class header (guarded add-only opt-in FABLE_RETAIL_CTCINVENTORYTRADE_ITEMSTRINGS). Built at a2e50a6c52: 6 moves expected (split_fixable -> agree_pdb).`
