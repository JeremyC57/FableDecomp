# LF1_EVTMGR_1: NAnimationEvents::GetGameEventManager / GetSoundEventManager define their PDB names instead of the _GetGlobal stand-in (rule 3 pilot homes 16, 17)

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_EVTMGR_1.tsv`, `logs/edits.patch`). Built at 1c7b4db096. Gated at 1c7b4db096: `KIT_LF1_EVTMGR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x006F90B0 `?GetGameEventManager@NAnimationEvents@@YIAAVCManager@1@XZ` (was `?g_value_013babb4@@3HA`), 0x006F90C0 `?GetSoundEventManager@NAnimationEvents@@YIAAVCManager@1@XZ` (was `?g_value_013babbc@@3HA`).

**Headers.** engine/NAnimationEvents_CManager.h: guarded opt-in FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE (the two inline namespace accessors over the counted-pointer globals GameEventManager / SoundEventManager, 0x013BABB4 / 0x013BABBC). **Home form:** the inline + address-of scaffolding pick-any home (r16 / ET_1 form): each body moves into the header as an inline function, and rows 0x006F90B0 / 0x006F90C0 take its address in an unreferenced anonymous-namespace helper, so each emits the out-of-line copy as a pick-any COMDAT (rule 3 pilot homes 16 and 17, granted).

**Rule 3 home change.** Home 0x006F90C0, NAnimationEvents::GetSoundEventManager (`?GetSoundEventManager@NAnimationEvents@@YIAAVCManager@1@XZ`). Form: the r16 / ET_1 inline + address-of scaffolding pick-any home (the body stays the header's inline; an unreferenced anonymous-namespace helper in the row takes its address, so the row object emits the out-of-line copy as a pick-any COMDAT). Copies retired into the home: the COMDAT copies emitted by 0x006F9EE0 / 0x006FABF0; each reads IDENTICAL to the home copy under comdat_cmp.py (COMDAT selection 2, section bytes, relocation names), so none is collapsed by form. Retail calls the one out-of-line copy at 0x006F90C0.
**Rule 3 home change.** Home 0x006F90B0, NAnimationEvents::GetGameEventManager (`?GetGameEventManager@NAnimationEvents@@YIAAVCManager@1@XZ`). Form: the r16 / ET_1 inline + address-of scaffolding pick-any home (the body stays the header's inline; an unreferenced anonymous-namespace helper in the row takes its address, so the row object emits the out-of-line copy as a pick-any COMDAT). Copies retired into the home: the COMDAT copies emitted by 0x006F9EE0 / 0x006FABF0; each reads IDENTICAL to the home copy under comdat_cmp.py (COMDAT selection 2, section bytes, relocation names), so none is collapsed by form. Retail calls the one out-of-line copy at 0x006F90B0.
**Bodies.** Both RELOCATION_MATCH, byte-identical to the copies in 0x006F9EE0 / 0x006FABF0.
**Data respell (names right the first time).** HAND.tsv respells the data stand-ins `?g_value_013babb4@@3HA` / `?g_value_013babbc@@3HA` (rows 0x006F90B0 / 0x006F90C0) and the landed descriptive globals `?GameEventManager@NAnimationEvents@@3V?$CCountedPointer@VCManager@NAnimationEvents@@@@A` / `?SoundEventManager@...` (rows 0x006F9EE0, 0x006FABF0, 0x006FAA90 and the tests of 0x006F9EE0 / 0x006FAA90, their only users) to the retail names `?PGameEventManager@NAnimationEvents@@3V?$CCountedPointer@VCManager@NAnimationEvents@@@@A` / `?PSoundEventManager@...`: Ego_r.pdb 0x01010F40 / 0x01010F50 and FableWin.pdb 0x03FF2FD0 / 0x03FF3000 name their dynamic initializers (`dynamic initializer for 'PGameEventManager'` / `'PSoundEventManager'`), and Ego_d carves both data spellings (three sources). The header opt-in declares the PDB spellings.
**Data addresses.** 0x013BABB4 / 0x013BABBC move split_unknown -> split_fixable (MOVES_ADD): every row binder now uses the P spelling; the one stand-in left is `?g_pointer_013babb4@@3UCCountedPointerStatic@@A` (and its 0x013BABBC twin) in 0x01229560 / its twin, the atexit destructors (Ego_r / FableWin `dynamic atexit destructor for 'PGameEventManager'`), not in this kit.
**Census residual.** RESIDUAL_OK.tsv answers the 3b text grep for the generic stand-in `_GetGlobal` (D-only in the census, no U/R; substring hits from GetGlobalTargetingDistanceOffset).
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x006F90B0 (`_global::GetGlobal_013babb4_006f90b0` -> `NAnimationEvents::GetGameEventManager`).

**Link items cleared (2).** 0x006F90B0 (C_strong, U_split_alias_fixes, W_nonrow_copy_pickany) and 0x006F90C0 (C_strong, W_nonrow_copy_pickany): both stop defining the shared `_GetGlobal` stand-in and become pick-any homes of the identical copies in 0x006F9EE0 / 0x006FABF0.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 006f90c0 split_fixable -> agree_pdb; 013babb4 split_unknown -> split_fixable; 013babbc split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NAnimationEvents::GetGameEventManager / GetSoundEventManager define their PDB names instead of the _GetGlobal stand-in (rule 3 pilot homes 16, 17), 2 rows, 3 tracker moves (LF1 kit LF1_EVTMGR_1)`
- Body: `NAnimationEvents::GetGameEventManager / GetSoundEventManager 0x006F90B0 / 0x006F90C0 take their PDB names (rule 3 pilot homes 16, 17) on the NAnimationEvents_CManager.h opt-in. Built at 1c7b4db096: 3 moves expected (split_fixable -> agree_pdb, split_unknown -> split_fixable).`
