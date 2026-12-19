# LF1_INVSTR_1: the inventory, clothing and weapon string getters get their PDB names instead of the shared AddChildPrimitive stand-in

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_INVSTR_1.tsv`, `logs/edits.patch`). Built at 5d18251691. Gated at 5d18251691: `KIT_LF1_INVSTR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (8).** 0x00581995 `?GetItemNameTableString@CTCInventory@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x0058199B `?GetItemIconString@CTCInventory@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x005819A1 `?GetItemDescriptionString@CTCInventory@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x005B34BB `?GetClothingIconString@CTCInventoryClothing@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x005B34C1 `?GetClothingDescriptionString@CTCInventoryClothing@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x005B34C7 `?GetClothingTitleString@CTCInventoryClothing@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x005C2DE1 `?GetWeaponDescriptionString@CTCInventoryWeapons@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`), 0x005C2DE7 `?GetWeaponTitleString@CTCInventoryWeapons@@SIABVCCharString@@XZ` (was `?AddChildPrimitive@@YIHXZ`).

**Headers.** Guarded add-only opt-ins `FABLE_RETAIL_CTCINVENTORYCLOTHING_STRINGS` in rebuild/include/engine/CTCInventoryClothing.h (a `class CCharString;` forward declaration and three static `GetClothing{Icon,Description,Title}String()` declarations) and `FABLE_RETAIL_CTCINVENTORYWEAPONS_STRINGS` in rebuild/include/engine/CTCInventoryWeapons.h (two static `GetWeapon{Description,Title}String()` declarations). Static members only: sizeof unchanged. The CTCInventory getters are already declared on engine/CTCInventory.h (FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22).

**Fidelity.** Each body is `mov eax,<string>; ret`; the string objects are anonymous-namespace globals of another TU, which a row cannot name, so the reference keeps HEAD's typed-in address (baked_address, unchanged from HEAD).
**Why one kit for two headers.** The three getter families retire the same shared stand-in AddChildPrimitive; one kit keeps their 3b census in one pass (the six LF1_INVTRADE_1 comment fixes are on the tip, 5d18251691).

**Link items cleared (8).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (8).** 00581995 split_fixable -> agree_pdb; 0058199b split_fixable -> agree_pdb; 005819a1 split_fixable -> agree_pdb; 005b34bb split_fixable -> agree_pdb; 005b34c1 split_fixable -> agree_pdb; 005b34c7 split_fixable -> agree_pdb; 005c2de1 split_fixable -> agree_pdb; 005c2de7 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: the inventory, clothing and weapon string getters get their PDB names instead of the shared AddChildPrimitive stand-in, 8 rows, 8 tracker moves (LF1 kit LF1_INVSTR_1)`
- Body: `Link-first group 1: 0x00581995 / 0x0058199B / 0x005819A1, 0x005B34BB..0x005B34C7 and 0x005C2DE1 / 0x005C2DE7 defined the shared stand-in AddChildPrimitive; they now define the Ego_r/FableWin static getters CTCInventory::GetItem{NameTable,Icon,Description}String, CTCInventoryClothing::GetClothing{Icon,Description,Title}String and CTCInventoryWeapons::GetWeapon{Description,Title}String (guarded add-only opt-ins FABLE_RETAIL_CTCINVENTORYCLOTHING_STRINGS / FABLE_RETAIL_CTCINVENTORYWEAPONS_STRINGS). Built at 5d18251691: 8 moves expected (split_fixable -> agree_pdb).`
