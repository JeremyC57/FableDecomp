# LF19_DEFTRANSFER_1: The two ?Transfer@S@@ stand-ins become CBoastingPodiumDef::Transfer and CWaspQueenBattleDef::Transfer on their new shared headers, each placed by its class's RTTI vftable slot 18 (group-1 collision cleared)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF19_DEFTRANSFER_1.tsv`, `logs/edits.patch`). Built at 77f3563aa3. Gated at 77f3563aa3: `KIT_LF19_DEFTRANSFER_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x004DE772 `?Transfer@CBoastingPodiumDef@@UAEXAAVCPersistContext@@@Z` (was `?Transfer@S@@QAEXPAVCPersistContext@@@Z`), 0x004E39A2 `?Transfer@CWaspQueenBattleDef@@UAEXAAVCPersistContext@@@Z` (was `?Transfer@S@@QAEXPAVCPersistContext@@@Z`).

**Headers.** none in the kit. Both rows include the new shared headers engine/CBoastingPodiumDef.h (: CSubDefClassBase, HeroOnPodiumRadius +0x28, sizeof 0x2C) and engine/CWaspQueenBattleDef.h (: CParentDefClassBase, NumFramesPauseBetweenAttacks +0x3C, sizeof 0x40), committed alone by main as c168363c35 (scope note option (b)), and engine/CPersistContext.h.

**Basis (main ruling): the RTTI slot-18 owners plus both PDBs.** Each address is slot 18 (CDefClassBase::Transfer) of exactly one class's vftable, and both PDB sets name that class's override. The bodies differ (offset +0x28 float vs +0x3C long, callees 0x00431061 / 0x00431102), so they only shared the stand-in spelling.
**Precedent.** The other two ?Transfer@S@@ rows, 0x004DDB66 CWifeDef::Transfer and 0x004DEC1C CCoinGameObstacleDef::Transfer, landed on their real classes through HP7 header ports with the same shared-header form. rebuild/oracles/self_symbols.tsv still lists ?Transfer@S@@ for those two (stale lines; follow-up).
**Exact binders (census grep, current-sha).** Only the two selves carry ?Transfer@S@@QAEXPAVCPersistContext@@@Z; no row binds it (both are reached only through their vftables: abs refs 0x0123BF54 / 0x01242E1C in .rdata). Nothing LEFT.
**Callees.** ??$Transfer@M@CPersistContext@@QAEXAAM@Z 0x00431061 and ??$Transfer@J@CPersistContext@@QAEXAAJ@Z 0x00431102, the spellings HEAD already bound; the template stays declared only (engine/CPersistContext.h).
**Rows.** Both probes grade RELOCATION_MATCH with no pick-any lines; the row-local `S` / CPersistContext models leave for the shared headers (two local models leave, none added). No descriptive_names lines.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none in the kit (the two new headers landed first, c168363c35).

**Link items cleared (1).** group 1 collision cleared: ?Transfer@S@@QAEXPAVCPersistContext@@@Z (0x004DE772, 0x004E39A2 both leave for their own PDB spellings; the spelling has no definer left).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 004de772 rtti_identified -> agree_pdb; 004e39a2 rtti_identified -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two ?Transfer@S@@ stand-ins become CBoastingPodiumDef::Transfer and CWaspQueenBattleDef::Transfer on their new shared headers, each placed by its class's RTTI vftable slot 18 (group-1 collision cleared), 2 rows, 2 tracker moves (LF3 kit LF19_DEFTRANSFER_1)`
- Body: `The boasting podium and wasp queen battle definitions' save/load functions take their real names: each is its class's Transfer override (the podium's hero radius, the queen's pause between attacks), on the two new class headers. Built at 77f3563aa3: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
