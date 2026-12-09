# Run clothenum (DEF62, beh71): the EClothingCoversArea placeholder onto the shared PDB enum

Rows (2): 0x00DA6240 NScript::CQ_MinionClifftopChaseScript::CM_Minion::Main and 0x00E7B970 NScript::CV_FishermanScript::CM_FishermanWaspSpawn::Main.
- Each row defines `FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM` above its `engine/CScriptThing.h` include. That header pulls in
  `engine/fable_nscript_forward.h`, which then gives `EClothingCoversArea` its Ego_r / FableWin / Ego_d enumerators.
- Each row drops its own placeholder `enum EClothingCoversArea { ClothingAreaUnspecified=0 };`. The enumerator was unused; the type is
  only a parameter of the declared `MsgOnHeroHairTypeChanged` virtual, which mangles the same either way.
- No header change. Tests are unchanged and equal orig/.
- Held: 0x00DA6740 and 0x00E33B00 (the other two brief rows). They are ported the same way and grade RELOCATION_MATCH as HEAD, but
  land_check holds them on the open T3 debt line nf328 (their ~CScriptThing pick-any copy). See HELD.tsv; their sources are in x/cl_save/.

## Results
- Grades: RELOCATION_MATCH non-strict and HEADER_POLICY strict, in both HEAD and new. The tests PASS.
- objdump -d of HEAD and new objects is identical: no byte change, as the brief expected. The symbol tables differ only in the source path.
- Tables: TABLE_CHANGES / HAND_TABLE_CHANGES / CATALOG_CHANGES / relabel / EXPECTED_MOVES / T3_PULL are all empty.
- SELF_SYMBOLS / RESULTS: 2 unchanged selves, 2 ACCEPT lines.

## Gates
| gate | result |
|---|---|
| pk_all | same as HEAD (0x00E7B970: 1 NEQ / 2 NOADDR in both, pre-existing) |
| relsym | 0 problems |
| purity / ppcheck / vtgate2 | genuine / 4 same / GATE2 OK |
| tracker | no move: simulated against main (trkrunm.sh) and against the worktree |
| witness | 2/2 reproduced, 0 missing pairs |
| land_check pre | screen OK; it stops at the DEF62 claim. lcrest PASS |
