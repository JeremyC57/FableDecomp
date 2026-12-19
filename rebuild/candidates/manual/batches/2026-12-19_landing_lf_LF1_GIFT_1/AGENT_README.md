# LF1_GIFT_1: CTCGift's gift-type test and its three predicates get their PDB names

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_GIFT_1.tsv`, `logs/edits.patch`). Built at db6bdcff86. Gated at db6bdcff86: `KIT_LF1_GIFT_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x008FA280 `?HasGiftType@CTCGift@@ABE_NW4EGiftType@@@Z` (was `?IsGiftOfType@CTCGift@@QAE_NW4EGiftType@@@Z`), 0x008FA2E0 `?IsRomantic@CTCGift@@QBE_NXZ` (was `?DtorHelper_008fa280@T@@QAEXH@Z`), 0x008FA2F0 `?IsFriendly@CTCGift@@QBE_NXZ` (was `?Method@CClass_008fa2f0@@QAEXJ@Z`), 0x008FA300 `?IsOffensive@CTCGift@@QBE_NXZ` (was `?Method@CClass_008fa300@@QAEXJ@Z`).

**Headers.** Guarded add-only opt-in `FABLE_RETAIL_CTCGIFT_HASGIFTTYPE` in rebuild/include/engine/CTCGift.h: includes engine/CGiftDef.h and declares `private: bool HasGiftType(EGiftType type) const;` (non-virtual: sizeof unchanged).


**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x008FA280 (`CTCGift::IsGiftOfType` -> `CTCGift::HasGiftType`), 0x008FA2E0 (`std::_Dest_val<std::allocator<NCreatureHitNotification::CFlash>,NCreatureHitNotification::CFlash>` -> `CTCGift::IsRomantic`).

**Link items cleared (4).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 008fa280 split_unknown -> agree_pdb; 008fa2e0 split_fixable -> agree_pdb; 008fa2f0 split_fixable -> agree_pdb; 008fa300 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCGift's gift-type test and its three predicates get their PDB names, 4 rows, 4 tracker moves (LF1 kit LF1_GIFT_1)`
- Body: `Link-first group 1: 0x008FA280 (the made-up IsGiftOfType) becomes the Ego_r/FableWin private CTCGift::HasGiftType, and its three one-line callers 0x008FA2E0 / 0x008FA2F0 / 0x008FA300 (stand-ins ?Dest_val@@YIXPAUT@@@Z and two row-local CallWith stand-ins) become CTCGift::IsRomantic / IsFriendly / IsOffensive, on the shared class header (guarded add-only opt-in FABLE_RETAIL_CTCGIFT_HASGIFTTYPE). Built at db6bdcff86: 4 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
