# B_MAPOUT_1: eighteen map writers take the name their callers already bind

Account B link-first kit (B6). Built at 59f1af8b3e. Gated at 59f1af8b3e. One add-only header opt-in.

**Problem.** Eighteen instances of the global template `GFSerialiseMapBinaryOut` stood under made-up names (`WriteState_<address>`) on row-local stream and tree models. Their landed callers bind the template's real name, so eighteen references had a name that no landed row defined.

**Fix.** Each row is an explicit instantiation of one shared body in engine/CPersistTraits.h, on the shared stream, map and traits. Leaves unchanged.

| Row | Value, key | Bound by | Named by |
|---|---|---|---|
| 0x00431277 | unsigned long, unsigned long | 0x00431242 | FableWin.pdb |
| 0x0045DA9A | float, ETargetingType | 0x0045DA65 | FableWin.pdb |
| 0x0045F31F | float, EOpinion | 0x0045F2EA | FableWin.pdb |
| 0x00461695 | float, EObjectAugmentationType | 0x00461660 | FableWin.pdb |
| 0x00463CDB | long, EHeroTrainableStatType | 0x00463CA6 | FableWin.pdb |
| 0x004645E0 | unsigned long, EWorldMapNameGraphic | 0x004645AB | FableWin.pdb |
| 0x00466848 | float, EHeroTrainableStatType | 0x00466813 | FableWin.pdb |
| 0x0046FA57 | long, ECombatCreatureType | 0x0046FA22 | FableWin.pdb |
| 0x004E507F | float, long | 0x004E504A | FableWin.pdb |
| 0x004E52B3 | long, long | 0x004E527E | Ego_r.pdb, FableWin.pdb |
| 0x004E5636 | long, EClothingSuitPart | 0x004E5601 | Ego_r.pdb, FableWin.pdb |
| 0x004E5A39 | long, CDefString | 0x004E59E1 | FableWin.pdb |
| 0x004E628D | long, EIdleStateGroup | 0x004E6258 | FableWin.pdb |
| 0x004E67C0 | float, EQuakeStrength | 0x004E678B | FableWin.pdb |
| 0x004E6A5B | float, EQuakeLength | 0x004E6A26 | Ego_r.pdb, FableWin.pdb |
| 0x004E7A62 | long, EQuestCardPrerequisite | 0x004E7A2D | FableWin.pdb |
| 0x004E9356 | long, EObjectAugmentationType | 0x004E9321 | FableWin.pdb |
| 0x004EC62F | CDefString, EObjectAugmentationType | 0x004EC5FA | FableWin.pdb |

**Names.** FableWin.pdb has all eighteen in exactly this spelling. Ego_r.pdb has 0x004E52B3, 0x004E5636 and 0x004E6A5B as well; the other fifteen are one-PDB names. None is descriptive.

**Header.** engine/CPersistTraits.h: `FABLE_RETAIL_GFSERIALISEMAPBINARYOUT`, off by default. The block stands after the last line of the file, below the include guard, so no line of a landed includer moves. No landed file names the macro at HEAD. 160 of the 779 rows whose include closure holds the header were compiled with it before and after the edit: the objects are the same, apart from the time stamp and the output file's own name.

**Home changes.** Strong to pick-any, because a template instance is pick-any; bytes unchanged. Homes: 0x00431277, 0x0045DA9A, 0x0045F31F, 0x00461695, 0x00463CDB, 0x004645E0, 0x00466848, 0x0046FA57, 0x004E507F, 0x004E52B3, 0x004E5636, 0x004E5A39, 0x004E628D, 0x004E67C0, 0x004E6A5B, 0x004E7A62, 0x004E9356, 0x004EC62F.

**Copies.** No landed object outside the kit holds a copy of any of the eighteen names (OUTDIFF.txt). No row holds a pick-any copy that differs from a landed home.

**Test.** All eighteen tests are new. Each calls the row's own function on a two-node tree and on an empty one and checks what reaches the stream; the old ones checked a model of it. All pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH, and its function equals HEAD's under the new names (LEAFEQ.tsv). For each reference the name was also compared with the name retail's target has after the kit: `_M_increment` 0x004292C0 agrees in all eighteen; WriteSLONG 0x00993EB0 and WriteFloat 0x00993EE0 have no landed row, and the names stand at those addresses in reloc_bindings.tsv.

**Debt.** None.

**Left.**
- 0x004618C9 (<float, EDamageAttribute>) is the nineteenth of the family. Its object gains an unreferenced 17-byte copy of the map iterator's operator++, whose home 0x006DA040 is 62 bytes. The home links first, but no landed object holds an identical copy, which the builder asks for before it books such a copy.
- 0x006DA040's header comment gives 102 bytes; retail and the row have 62. The comment is wrong and stays for a kit that edits the row.
- 0x00469309, 0x00472841, 0x004E910F, 0x004EC85A, 0x006327E0, 0x00632B30, 0x00756540 and 0x007AD270 carry the template's name on row-local maps without the allocator argument. They need traits for class values in the shared header.

**Moves.** EXPECTED_MOVES.tsv (18).

## Landing
- Queue subject: `land: 18 rows, the map writers GFSerialiseMapBinaryOut take the name their callers bind, 18 tracker moves`
- Body: `Link-first (account B, B6, kit B_MAPOUT_1): eighteen instances of the global template GFSerialiseMapBinaryOut take their FableWin.pdb names in place of WriteState_<address> and share one body in engine/CPersistTraits.h (one add-only opt-in). Leaves unchanged. Built at 59f1af8b3e.`
