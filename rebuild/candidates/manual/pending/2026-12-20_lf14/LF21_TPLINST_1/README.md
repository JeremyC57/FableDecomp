# LF21_TPLINST_1: CPersistContext::Transfer<long>(name, value) and vector<CIntelligentPointer<CThingAICreature> >::~vector leave the shared ?Transfer_long_ / ?Destroy@Vec stand-ins for their PDB names, each placed by its callers

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_TPLINST_1.tsv`, `logs/edits.patch`). Built at d6fdd603dc. Gated at d6fdd603dc: `KIT_LF21_TPLINST_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x004110B0 `??$Transfer@J@CPersistContext@@QAEXPBDAAJ@Z` (was `?Transfer_long_@CPersistContext@@QAEXPADPAJ@Z`), 0x00742210 `??1?$vector@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE@XZ` (was `?Destroy@Vec@@QAEXXZ`).

**Headers.** none. Explicit instantiations of the shared engine/CPersistContext.h named-default Transfer (the landed 0x00F2D6E0 opt-ins) and the stlport/fable_containers.h ~vector (the landed 0x00440C40 form).

**Basis.** 0x004110B0: two PDB sets plus three landed callers binding the spelling at this address, the symbol map (P1) and the Ego_r neighbour order. 0x00742210: FableWin.pdb, placed by its only caller's local vector type over a byte twin (the VECDTOR_1 witness).
**Left.** The other definers keep their stand-ins: 0x005D8C6A (?Transfer_long_, a Transfer<CCreatureKillMap> body by its caller) and 0x00440A70 / 0x007B9830 / 0x00AF7210 (?Destroy@Vec).
**Rows.** Both grade RELOCATION_MATCH (try at HEAD). Row-local CPersistContext / Vec models leave.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (4).** group 1 collision definers removed: ?Transfer_long_@CPersistContext@@QAEXPADPAJ@Z (0x004110B0; 2 -> 1 definer, collision cleared) and ?Destroy@Vec@@QAEXXZ (0x00742210; 4 -> 3); bindings resolved: 0x0057E2F1 / 0x0065CE9B / 0x00F2D6E0 -> 0x004110B0, 0x008A7A70 -> 0x00742210.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 004110b0 split_fixable -> agree_pdb; 00742210 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CPersistContext::Transfer<long>(name, value) and vector<CIntelligentPointer<CThingAICreature> >::~vector leave the shared ?Transfer_long_ / ?Destroy@Vec stand-ins for their PDB names, each placed by its callers, 2 rows, 2 tracker moves (LF3 kit LF21_TPLINST_1)`
- Body: `The persist context's named long transfer and the AI-creature pointer vector's destructor take their real names, each identified by the code that calls it. Built at d6fdd603dc: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
