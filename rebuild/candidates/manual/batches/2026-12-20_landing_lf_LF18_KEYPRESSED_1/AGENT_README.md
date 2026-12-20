# LF18_KEYPRESSED_1: The first of NUISystem::CManager's two key tests (0x0041E10D, event type 1) takes its PDB name IsKeyPressed instead of IsKeyHeld, which stays at 0x0041E16E (group-1 collision cleared)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF18_KEYPRESSED_1.tsv`, `logs/edits.patch`). Built at e282e1f612. Gated at e282e1f612: `KIT_LF18_KEYPRESSED_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0041E10D `?IsKeyPressed@CManager@NUISystem@@QAE_NW4EUsedKeys@12@@Z` (was `?IsKeyHeld@CManager@NUISystem@@QAE_NW4EUsedKeys@12@@Z`).

**Headers.** none. The row keeps its HEAD row-local NUISystem::CManager model (the generated engine/CManager.h is a flat global struct CManager, which would mangle another name); only the method name changes.

**Form:** a self respell between two PDB-named sibling members of one class whose bodies differ (not byte-identical): the PDB proc order, the body sizes and FableWin's distinguishing constant all place IsKeyPressed at 0x0041E10D. The tracker read both addresses as agree_pdb because both carried a PDB spelling; 0x0041E16E (IsKeyHeld) keeps its spelling.
**Binders.** Neither 0x0041E10D nor 0x0041E16E has a caller (no rel32 or absolute reference in Fable.exe), and curbind (current-sha census) finds no binder of either, so no binder moves and there is no LEFT line.
**Row-local model (for SHIP_LOCALMODEL_OK).** The row-local NUISystem::CManager / CInputManager / CInputEvent models are pre-existing at HEAD; the kit adds none and changes only the method name. engine/CManager.h cannot serve: it is a generated flat global `struct CManager` (Ego_r donor, no NUISystem namespace, struct key), so a member defined on it mangles ?IsKeyPressed@CManager@@... instead of ?IsKeyPressed@CManager@NUISystem@@QAE_NW4EUsedKeys@12@@Z. Follow-up: a namespace-correct NUISystem::CManager shared header, then this row and 0x0041E16E move onto it.
**Row.** The probe grades RELOCATION_MATCH; only the method name and comments change (no new model, no header edit). The behaviour test keeps its self-contained copy of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (1).** group 1 collision cleared: ?IsKeyHeld@CManager@NUISystem@@QAE_NW4EUsedKeys@12@@Z (0x0041E10D leaves for its own PDB spelling ?IsKeyPressed@..; 0x0041E16E keeps it).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The first of NUISystem::CManager's two key tests (0x0041E10D, event type 1) takes its PDB name IsKeyPressed instead of IsKeyHeld, which stays at 0x0041E16E (group-1 collision cleared), 1 rows, 0 tracker moves (LF3 kit LF18_KEYPRESSED_1)`
- Body: `The UI manager's key-pressed test takes its own name instead of sharing the key-held test's: the PDB order, the sizes and the event type it asks for place it. Built at e282e1f612: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
