# runs/vg: the `??_G` of `vector<NInventory::CItem>` at 0x005C1F03 (DEF41's held run, re-gated by DEF42 after runs/tc)

| row | old self | new self | grade |
|---|---|---|---|
| 0x005C1F03 (28) | `?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z` (made-up free fastcall) | `??_G?$vector@VCItem@NInventory@@V?$allocator@...@std@@@std@@QAEPAXI@Z` (FableWin.pdb, one PDB) | strict RM PASS (re-graded in wt_DEF42) |

- The source is DEF41's, unchanged. orig/ and head/ were rebuilt from this worktree's HEAD.
- The leaf is emitted by an explicit `->~vector()` in an internal helper, as in the landed row 0x005C1390 (NF409 pattern). The helper is
  scaffolding and names no retail address.
- **TABLE_CHANGES.tsv:** 1 delete, `?AutoTinyScalarDestructor_005c1e30@@YIXPAX@Z` at 005c1e30, witness 005c1f03. That line is still in this
  worktree's reloc_bindings.tsv, and this row is its only emitter.
- **relabel.tsv:** headerless, as DEF41's.
- **EXPECTED_MOVES:** 005c1f03 standin -> agree_pdb. The trkrun of tc then vg gives exactly that one move (tc gives none).

## R41-1 is met once runs/tc lands
- **0x005BF9E3** (F41-2): with tc's source, its pick-any `??_G` copy is symeq-identical to this leaf (11 instructions; HEAD's was 16).
- **0x005C29CE**: tc's source adds one copy, also identical.
- **vb's DeleteData row 0x005C281C**: its copy is identical, as DEF41 found.
- **Census** (`evidence/CENSUS.txt`): every other landed object that defines the symbol is listed there with its symeq hash.
- **Order:** land tc before vg.

## Held by T3 nf303 until the re-key (RULINGS_NEEDED R42-1)
- Stock `land_check pre` holds this row: `005c1f03 T3 nf303` (`evidence/land_check_rest.txt`).
- `evidence/land_check_rest_release_nf303.txt` is the rest stage with `REL=nf303`. Read it as conditional on the re-key.
- The old line is `T3_REKEY_OLD.tsv` (verbatim, line 851) and the replacement is `T3_REKEY_NEW.tsv` (key 0x005BFAC6). Neither file has a
  header line.

## Gates
- relsym 0 problems.
- pk: the leaf is the only code symbol besides the helper (NOADDR).
- No vftables.
- ppcheck same.
- Grades are in `evidence/GRADES.txt`.
