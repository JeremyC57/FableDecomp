# 0x0076CCE0 CTCEnemy::IsEnemyOf: gates (wfm4 ENEMY, porter WM4ENEMY)

## Status
**READY** on top of `UNITS/ENEMY` (land that unit first). Landing the row alone would open a split at 0x0076D810: see
`../evidence/tracker_rowonly_control.txt` and `../UNITS/ENEMY/README.md`.

**Three items stated first:**
- **name_gate FAIL (1).** 0x004365B0 split_unknown, a spelling the table already holds (witness 0x005C47D5). This is R-WFM4-4 debt,
  and all three conditions hold:
  - (a) the base tracker (lwr6/post_trk after.json) already reads 0x004365B0 as split_unknown with 9 spellings, and the sandbox with
    UNITS/ENEMY and this row still reads 9 (`../evidence/tracker_compare.txt`: `after 004365b0 split_unknown 9 y`);
  - (b) the row's binding there, `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z`,
    equals the landed self (the `// Leaf:` of `00/43/CVectorMap_LowerBound_004365b0.cpp`, tracker self_leaf) character for character;
  - (c) it is name_gate's only FAIL.
  The binders that opened the split are the landed stand-in table spellings witnessed by 0x005EB510, 0x008D0820, 0x00809D60, 0x00809270, 0x0085B5B0, 0x006AC390, 0x00811760, 0x006CE730
  (CInterfaceMap / CTCInterfaceMap / CTCMap / DoorMap LowerBound). Their respell is T3_PORT_QUEUE line 3236 (nf435 family). R-NF435-1 also
  covers the landing (granted 2026-11-25, COORDINATION_LOG line 1369: "TC rows may land using the established CVectorMap LowerBound
  spelling at the split 0x0040F020 / 0x004365B0"). DEBT line.
- **Two pick-any copies beside NoDuplicates owners, both pairs already at HEAD** (R-WFM2-DUP: debt):
  - `?GetPRegionDef@CRegion`, owner 0x00419650;
  - `??$GetSubDef@VCCreatureDef`, owner 0x00485815.
  The HEAD objects of 0x004A3740 / 0x00839420 emit identical copies, re-proved at this HEAD (`../evidence/0076cce0/precedent.tsv`).
- **R-WFM4-1 closes the R-WFM2P1-3 hold:** the test now runs the row's code on the real classes.

## Final stamp
`../evidence/final_stamp.log`: no landing at start (00:08:18 UTC) or end (00:08:45 UTC); wfr3-C0203 had finished. Row sha1 34ecf65900,
test sha1 0875e77061.

| gate | result |
|---|---|
| vland non-strict | `0076cce0 RELOCATION_MATCH PASS IsEnemyOf` (754 bytes, `/Gr`) |
| vland strict (HEADERS, LEAF, RELOCS) | `0076cce0 RELOCATION_MATCH PASS IsEnemyOf` |
| test | PASS in vland (self-contained link). Direct run: "30 scenarios", `0076cce0_TEST PASS` |
| mutation control | 17 / 17 one-token mutants of the pasted body fail (`../evidence/mutants.tsv`), same compile, link and run as behaviour_of |
| purity | genuine (row and test; `../evidence/purity.txt`); no `__asm` / `naked` / `_emit` / `volatile` |
| shared headers | the row uses 17 engine headers and has no local class; the test defines no class that has an engine / libpk header |
| name_gate | FAIL (1): 0x004365B0 only, under R-NF435-1 (above). Self agree_pdb (egor, fablewin); 11 callees / globals agree_pdb or agree_std; 0x004FC180 and 0x00A01B50 split_fixable, binding the PDB self spelling, which adds no spelling |
| pk_all `--leaf` `--addrs` | `# leaf ?IsEnemyOf@CTCEnemy@@ABE_NABVCThing@@@Z source_a=yes`; 10 EQ, 66 NOADDR, 0 NEQ. Leaf-referenced: 0x004365B0 LowerBound, 0x00485815 GetSubDef<CCreatureDef>, 0x0076D810 find_if, all EQ. Reach-y copies: none besides those. `__find` 0x0076D760 EQ via `--addrs` |
| definer | 79 externals; 1 strong (the leaf, NoDuplicates). 8 pick-any are landed selfs: 6 are Any + Any; 2 are the R-WFM2-DUP pairs above, each owner body identical |
| definer link | expected counts written first (`../evidence/link/link_expected.txt`). HEAD 3, new 5, plant 8: exactly as stated. 0 new pairs; the 2 extra lines are the existing pairs, once more |
| .drectve | `/DEFAULTLIB:"LIBC" /DEFAULTLIB:"OLDNAMES"`, the same as the co-row's HEAD and new objects |
| table | 14 relocation pairs; 11 already in the table; 3 recorded at landing (`../evidence/relpairs.tsv`): find_if (new owner self) -> 0x0076D810, GTargetingFugitiveMakeThingsEnemies -> 0x0137574F, IsEnemyOfFaction -> 0x006B94C0 (the PDB self). RELOC hard 0, warn 0 |
| tracker | see below |
| T3 | no line names 0x0076CCE0 (with or without `0x`); the lines for relocation targets 0x004365B0 / 0x004FC180 / 0x00A01B50 are in `../T3_PULL.tsv` (6 lines, `pull_and_restore`, re-grepped after wfr3-C0203) |
| holds / claims / locks | no claim or lock names 0x0076CCE0. HOLDS: `pending/2026-11-29_research/HOLDS.tsv` line 320 is the wfm2 test hold on 0x0076CCE0; R-WFM4-1 answers it, so it closes at landing (land_check stage_holds does not read HOLDS files) (HOLDS.tsv was rewritten at 00:26 UTC during the wfm4-ENEMY landing; at 00:27 no line names 0x0076CCE0, so the coordinator has closed it). NAME_FIXES_QUEUE line 523 (QBE -> ABE) is answered by the self |

## Tracker dry run (sandbox: current HEAD + UNITS/ENEMY + this row; base lwr6/post_trk after.json)
**Expected moves (written before the run, `../evidence/trk_expected.txt`):**
- 0x0076CCE0: agree_pdb, landed n -> y.
- 0x0076D810: agree_std -> agree_std, 1 spelling (the new self).
- 0x004365B0: 9 spellings, unchanged.
- 0 new splits.

**Result (`../evidence/tracker_compare.txt`):**
- 0x0076CCE0 agree_pdb, landed n -> y.
- 0x0076D810 agree_std, 1 -> 1, with the new spelling.
- 0x006B94C0 agree_pdb (spelling witness only).
- **0x0137574F None -> agree_pdb.** This is a new record for the data global `NGlobalConsole::GTargetingFugitiveMakeThingsEnemies`.
  It was NOT in the pre-stated list. I missed that a table line for a data address creates a tracker record.
- NEW_SPLIT 0. The other 20 differing records are wfr3-C0203's moves (it landed during my work), none at a unit address. The pre-landing run differed only in these 4 (agree_pdb +1).

**Control without the unit (`../evidence/tracker_rowonly_control.txt`):** 0x0076D810 split_unknown, 2 spellings.
