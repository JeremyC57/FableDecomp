# CX1_DELDATA_1: six CCountedPointer<NPlayerGui::CDraw*>::DeleteData deleters define their PDB names instead of one shared stand-in

CX1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_DELDATA_1.tsv`, `logs/edits.patch`). Built at 1ba99f4f9b. GATE_LINE

**Rows (6).** 0x004437E0 `?DeleteData@?$CCountedPointer@VCDrawAutoPickups@NPlayerGui@@@@SIXPAX@Z` (was `?Catch_0047e8cc@@YIXPAUCatchCleanupOverlay@@@Z`), 0x004438B0 `?DeleteData@?$CCountedPointer@VCDrawScriptScreenText@NPlayerGui@@@@SIXPAX@Z` (was `?Catch_0047e8cc@@YIXPAUCatchCleanupOverlay@@@Z`), 0x00443980 `?DeleteData@?$CCountedPointer@VCDrawWorldTime@NPlayerGui@@@@SIXPAX@Z` (was `?Catch_0047e8cc@@YIXPAUCatchCleanupOverlay@@@Z`), 0x004439E0 `?DeleteData@?$CCountedPointer@VCDrawLetterBoxBlackBars@NPlayerGui@@@@SIXPAX@Z` (was `?Catch_0047e8cc@@YIXPAUCatchCleanupOverlay@@@Z`), 0x00443AC0 `?DeleteData@?$CCountedPointer@VCDrawSpiritScores@NPlayerGui@@@@SIXPAX@Z` (was `?Catch_0047e8cc@@YIXPAUCatchCleanupOverlay@@@Z`), 0x00443B20 `?DeleteData@?$CCountedPointer@VCDrawMouseCursor@NPlayerGui@@@@SIXPAX@Z` (was `?Catch_0047e8cc@@YIXPAUCatchCleanupOverlay@@@Z`).

**Headers.** None.

**Rows.** The six rows have the same bytes and shared one free catch-cleanup stand-in over pad structs. Each is now the explicit instantiation of CCountedPointer<T>::DeleteData from the shared engine/CCountedPointer.h over NPlayerGui::CDrawBase with the IMPLICIT_DTOR opt-in, the form of the landed siblings 0x00443580..0x00443A60 (not a rule 3 change: an explicit template instantiation from a shared header). All six RELOCATION_MATCH. CDrawScriptScreenText, CDrawLetterBoxBlackBars and CDrawSpiritScores come from their shared headers; CDrawAutoPickups, CDrawWorldTime and CDrawMouseCursor have no engine header and are declared empty in the row (no member needs destruction: the six bodies are identical).
**Which row is which class.** The bytes cannot tell; the Reset that stores each row can: CPlayerGui's constructor calls each Reset on one member, and Ego_r types that member.
**Callers.** Each Reset keeps its own landed spelling of the stored address (a reloc_bindings alias); only the collision is in scope.
**Ownership.** The six targets are Codex-released link-first items (CX1 list).

**Link items cleared (6).** six group-1 collisions: the rows stop defining the shared catch-cleanup stand-in.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: six CCountedPointer<NPlayerGui::CDraw*>::DeleteData deleters define their PDB names instead of one shared stand-in, 6 rows, 0 tracker moves (CX1 kit CX1_DELDATA_1)`
- Body: `Link-first group 1 (Codex-released): six counted-pointer deleters with identical bytes shared one stand-in; each now defines CCountedPointer<NPlayerGui::CDraw*>::DeleteData for the class its Reset and the CPlayerGui member prove (FableWin name, one PDB), as explicit instantiations from the shared header. Built at 1ba99f4f9b: 0 moves expected (none).`
