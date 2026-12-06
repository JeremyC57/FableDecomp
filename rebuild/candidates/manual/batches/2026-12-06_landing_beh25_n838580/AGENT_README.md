# runs/n838580 (agent BEH25, 2026-12-06): 0x00838580 CThingNoise::ConstructFromParams, a new thin row of 0x008385B0 (landing beh24_u4C9030 ruling 2)

| address | new self | grade | files |
|---|---|---|---|
| 0x00838580 | `?ConstructFromParams@CThingNoise@@AAE_NJABVC3DVector@@@Z` (Ego_r 0x0082C380 + FableWin 0x02802430, private) | RELOCATION_MATCH PASS | rows/00838580.cpp -> rebuild/src/compiled/00/83/CThingNoise_ConstructFromParams_00838580.cpp; tests/00838580_test.cpp -> rebuild/tests/00/83/CThingNoise_ConstructFromParams_00838580_test.cpp (NEWFILES.tsv) |

New row: MANIFEST_ROW.tsv holds its manifest line (the 19-column `discovered` / `function_partition` form of the landed new rows; length 42,
0x008385AA..0x008385AF int3 padding). Retail: no rel32 caller (Create 0x008385B0, the same TU, inlines it); `evidence/retail_00838580.dis`.
The row is the 0x00836C10 thin form: a comment, the `// Leaf:` and `#include` of the landed Create row, which defines the function out of line
(engine/CThingNoise.h `_CONSTRUCTFROMPARAMS`, landed with BEH24). No header change (HEADERS/ empty).

Grade: oracle_from_exe on rows.tsv, vland strict headers + strict leaf with FABLE_ROOT = a symlink shadow of the worktree whose
rebuild/manifest/functions.tsv carries MANIFEST_ROW.tsv (the worktree has no row for 0x00838580). `logs/vland.log`: RELOCATION_MATCH, test PASS
(`00838580_TEST PASS`, a host model of the body), no WARN, no RELOC_IDENTITY. The owner 0x008385B0 is registered with CompilerFlags `/Gr`:
  payload.json carries `/Gr` so the thin row compiles exactly as its owner (`logs/vland_Gr.log`: RELOCATION_MATCH PASS); `logs/vland.log` is the
  same grade without it (RELOCATION_MATCH PASS; the function is __thiscall, so /Gr does not touch it).
- Relocation symbols (`logs/relsyms.txt`): `?ConstructFromParams@CThing@@IAE_NJJJ_N@Z` (bound 0x004CA010) and
  `?PCurrentThingManager@CThing@@0PAVCThingManager@@A` (bound 0x013B8A1C), the retail call / load targets.
- objcheck9 (`logs/objcheck9.txt`): 0 bad. vtgate2 (`logs/vtgate2.txt`): GATE2 OK (??_7CThingNoise 46 slots, slot 0 EQ 28 = 0x00838740).
- pk_all (`logs/pk_00838580.tsv`): 1 NEQ, `??1CTCParamsPhysicsBase@@UAE@XZ` 5 v 7 at 0x0099A300, reach n: the Create TU's object, the same NEQ
  BEH24 measured in HEAD's 0x008385B0 object (PK_head there); no new NEQ.
- NF532-4 identity: the self is no self, bound spelling or `// Leaf:` anywhere in the worktree.
- EXPECTED_MOVES.tsv: not measurable here. trksim2 with MANIFEST_ROW appended, the row file at its NEWFILES path, the self in SELF_SYMBOLS and
  an auto-re-candidates line for 0x00838580 in the shadow (the file the landed new rows 0x0062D3D0 / 0x00404C70 appear in) still leaves
  0x00838580 out of the tracker records; the file is the header only. The landed new rows read agree_pdb at HEAD.
- land_check pre does not apply (no orig/ / HEAD file for a new row); this is a new-row hand-back in the def14 b2 form (VERDICTS.tsv).
