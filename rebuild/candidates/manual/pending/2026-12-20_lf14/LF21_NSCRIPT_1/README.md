# LF21_NSCRIPT_1: The two ?EndMission@CV_ChapelOfEvilScript stand-ins become NScript::CQ_EndGameScript::CheckGuildEntering and NScript::CQ_RansomVictimScript::WatchForNewRegion (both PDBs) on the shared quest headers, each named by the Main thread spawn that binds it

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_NSCRIPT_1.tsv`, `logs/edits.patch`). Built at f524455ae5. Gated at f524455ae5: `KIT_LF21_NSCRIPT_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00D27C00 `?CheckGuildEntering@CQ_EndGameScript@NScript@@QAEXXZ` (was `?EndMission@CV_ChapelOfEvilScript@@QAEXXZ`), 0x00DE1770 `?WatchForNewRegion@CQ_RansomVictimScript@NScript@@QAEXXZ` (was `?EndMission@CV_ChapelOfEvilScript@@QAEXXZ`).

**Headers.** none. The shared engine/CQ_EndGameScript.h and engine/CQ_RansomVictimScript.h (existing FABLE_RETAIL_CQ_RANSOMVICTIMSCRIPT_METHODS) over engine/CLevelScriptBase.h; no header text changes.

**Basis: two PDB sets, placed by the thread spawns.** Each Main row (landed, compiled from the shared headers) stores the thread function's address and binds the exact PDB spelling at it (curbind, current sha); RP1's pdb_order puts both names at these positions of register_scripts.obj; the members each body reads are the Ego_r.pdb flags of its class (CQ_EndGameScript::QuestStartScreened; CQ_RansomVictimScript::RescuedVictim / EnteredNewRegion). The HEAD rows' own comments already doubted the CV_ChapelOfEvilScript label (Ego_r CV_ChapelOfEvilScript has no such bool; guild-quest strings). Surveyed by LF20.
**Port.** The row-local CQuestScriptBase / CV_ChapelOfEvilScript / CCharString models leave; the bodies are written on the shared class headers (Game at +0x40, the flags as Ego_r members). No header text change: CheckGuildEntering is declared in CQ_EndGameScript.h, WatchForNewRegion under the existing METHODS opt-in.
**Rows.** Both grade RELOCATION_MATCH (try at HEAD).
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (3).** group 1 collision cleared: ?EndMission@CV_ChapelOfEvilScript@@QAEXXZ (0x00D27C00, 0x00DE1770; no definer left); unresolved bindings resolved: 0x00D27460 -> 0x00D27C00 (CheckGuildEntering), 0x00DE0850 -> 0x00DE1770 (WatchForNewRegion).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00d27c00 split_fixable -> agree_pdb; 00de1770 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two ?EndMission@CV_ChapelOfEvilScript stand-ins become NScript::CQ_EndGameScript::CheckGuildEntering and NScript::CQ_RansomVictimScript::WatchForNewRegion (both PDBs) on the shared quest headers, each named by the Main thread spawn that binds it, 2 rows, 2 tracker moves (LF3 kit LF21_NSCRIPT_1)`
- Body: `Two quest threads (the end-game guild entry watch and the ransom quest's new-region watch) take their real names from both PDBs, each identified by the quest Main that starts it. Built at f524455ae5: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
