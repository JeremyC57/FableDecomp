# LF4_BOASTUI_1: CTCBoastUI::RequestActivate and CTCBoastUI::Deactivate get their PDB names on the shared class header

LF4 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF4_BOASTUI_1.tsv`, `logs/edits.patch`). Built at d6a50f558d. Gated at d6a50f558d: `KIT_LF4_BOASTUI_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x0056A860 `?RequestActivate@CTCBoastUI@@QAEXXZ` (was `?CTCBoastUI_RequestActivate@@YIXPAVCTCBoastUI@@@Z`), 0x0056A880 `?Deactivate@CTCBoastUI@@QAEXXZ` (was `?Deactivate@CTCBoastUI_Retail@@QAEXXZ`).

**Headers.** None changed. Both rows move onto the shared engine/CTCBoastUI.h retail branch (FABLE_RETAIL_CTCBOASTUI), which already declares both members.

**Selection (step 6b).** Both homes take pick-any selection: an out-of-class `inline` definition plus the anonymous-namespace address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home", the r16 / 0x008C3510 form, as LF2_CRATE_1's 0x00660848). The landed caller units inline the members and still emit pick-any copies: AllowUIToOpen 0x0056A930 emits RequestActivate (26 bytes), BoastTaken 0x0056A980 emits Deactivate (55 bytes). comdat_cmp on the kit objects against those link-probe objects: IDENTICAL for both (selection 2, bytes, relocation names). A strong home would be LNK2005 against them, and a declaration edit in those rows would change their leaves (they inline the bodies), so rule 4 does not apply.
**Tests.** 0x0056A860's test is rewritten on a host model of the member (the stand-in free function is gone); 0x0056A880 keeps its HEAD test.

**Link items cleared (2).** 0x0056A860 and 0x0056A880 now define the spellings their callers bind (group 2 wrong bindings W_nonrow_copy_pickany: the callers bound the copies in 0x0056A930 / 0x0056A980).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 0056a860 split_fixable -> agree_pdb; 0056a880 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCBoastUI::RequestActivate and CTCBoastUI::Deactivate get their PDB names on the shared class header, 2 rows, 2 tracker moves (LF4 kit LF4_BOASTUI_1)`
- Body: `Link-first group 2: 0x0056A860 and 0x0056A880 defined stand-ins (a free function and a made-up class view), so their callers bound pick-any copies in 0x0056A930 / 0x0056A980. Both rows now define the Ego_r/FableWin spellings on engine/CTCBoastUI.h, with pick-any selection (inline + scaffolding helper) because those caller copies are comdat_cmp IDENTICAL. Built at d6a50f558d: 2 moves expected (split_fixable -> agree_pdb).`
