# LF1_HITLOCS_1: CTCHitLocations::GetPDefaultHitLocation defines its PDB name instead of the DrawGetEnvironment stand-in (rule 3 pilot home 2)

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_HITLOCS_1.tsv`, `logs/edits.patch`). Built at aa0e429534. Gated at aa0e429534: `KIT_LF1_HITLOCS_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00814BE0 `?GetPDefaultHitLocation@CTCHitLocations@@QAEPAVCHitLocation@NHitLocations@@XZ` (was `?DrawGetEnvironment@@YIHPBE@Z`).

**Headers.** None changed. The row emits the in-class inline accessor of engine/CTCHitLocations.h (FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30) as its pick-any COMDAT, the copy retail calls out of line from CThingGameObject::OnHit 0x00839940 (rule 3 pilot home 2 of 20, coordinator ruling 2026-12-19).

**Rule 3 home change.** Home 0x00814BE0, CTCHitLocations::GetPDefaultHitLocation (`?GetPDefaultHitLocation@CTCHitLocations@@QAEPAVCHitLocation@NHitLocations@@XZ`). Form: the r16 / ET_1 inline + address-of scaffolding pick-any home (the body stays the header's inline; an unreferenced anonymous-namespace helper in the row takes its address, so the row object emits the out-of-line copy as a pick-any COMDAT). Copies retired into the home: the COMDAT copies emitted by 0x00816390 / 0x00816AC0; each reads IDENTICAL to the home copy under comdat_cmp.py (COMDAT selection 2, section bytes, relocation names), so none is collapsed by form. Retail calls the one out-of-line copy at 0x00814BE0.
**Body.** `mov eax,[ecx+18h] ; ret` (PDefaultHitLocation +0x18). The test models the class as CTCHitLocationsModel (header policy).
**Census residual.** RESIDUAL_OK.tsv answers the 3b text grep for the generic stand-in `?DrawGetEnvironment@@YIHPBE@Z` (coordinator ruling (c)): the object census has only D lines for it (each collision member its own self) and no U/R reference.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00814BE0 (`_global::GetMember_dword0x18_00814be0` -> `CTCHitLocations::GetPDefaultHitLocation`).

**Link items cleared (1).** 0x00814BE0 (C_strong, W_nonrow_copy_pickany): it stops defining the shared stand-in `?DrawGetEnvironment@@YIHPBE@Z` (defined by 10 other rows) and becomes the pick-any home of the identical copies emitted by 0x00816390 / 0x00816AC0.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00814be0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCHitLocations::GetPDefaultHitLocation defines its PDB name instead of the DrawGetEnvironment stand-in (rule 3 pilot home 2), 1 rows, 1 tracker moves (LF1 kit LF1_HITLOCS_1)`
- Body: `CTCHitLocations::GetPDefaultHitLocation 0x00814BE0 takes its Ego_r / FableWin name (rule 3 pilot home 2) and leaves the shared DrawGetEnvironment stand-in. Built at aa0e429534: 1 moves expected (split_fixable -> agree_pdb).`
