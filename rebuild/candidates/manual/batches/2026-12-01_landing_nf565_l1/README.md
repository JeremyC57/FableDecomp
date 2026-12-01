# NF565 landing (2026-12-01): the CEngineLandscapeMap reissue, the F7 FindMostRecentDeed port and ten single-N slot rows

The hand-back is in `pending/2026-12-01_nf565_handback/`. Rulings in BRIEF_NF_BATCH.md (NF565).
Batches: `_l1/` (this one), `_f7/`, `_s1/`. 14 rows; agree_pdb 32,618 -> 32,630 (12 moves; 0x0070B460 narrows 6 -> 5).

## Runs
- **L1 (3 rows):** 0x00BEAA50 (CWaterPatchMesh::CanRelocateData onto engine/CWaterPatchMesh.h), 0x00BFD390 and 0x00BFDDB0 (debt retires:
  objects identical to HEAD's, objeq), each including engine/_quarantine/CEngineLandscapeMap.h instead of a row-local model (NF563-3);
  three slot lines (HAND). **0x00BF7F70 was held by the lander:** its `// Leaf:` line and self are the private virtual
  `...@@EAE_NXZ`, but its object (HEAD's too) defines the public `...@@QAE_NXZ` form, so the grader takes the largest function
  (F565-11).
- **F7 (1 row):** 0x00930A70 calls the FindMostRecentDeed template through engine/CTCCreatureOpinionOfHero.h; its same-TU stand-in is
  gone; one `/alternatename` line (NF531-1 checked).
- **S1 (10 rows):** NF554-1 slot rows onto their engine headers (NF563-2: both neighbours agree_pdb); 0x009635C0's base call moves the
  0x00962AF0 binding to the PDB spelling (split closes; T3 nf285 closed); 0x008BAC40's stand-in GetAnimation line deleted.

## Coordinator checks
objeq HEAD v new on the three debt retires (SYMS_EQUAL, SECTIONS_EQUAL); one retail data reference each to 0x00BEAA50 / 0x00BFD390 /
0x00BFDDB0 (no fold); the unmodified laymove548 on all 50 S1 field pairs: 49 SAME_OFFSET and one bitfield (CThing::Dead at 145:0-0,
the bit HEAD's body tests with `& 1`); no `sizeof` / `new` of a moved class in S1 (NF531-2); F7's `/alternatename` right-hand side is in
no table line and defined by no other source, and T3 lines 268 / 403 are not `drectve unit` lines.

After the run the six self-equal slot pairs the witness stage derived (F565-10) were applied (DERIVED_SELF_ADDS.tsv; tracker re-run: 0 moves); the two CMovableResource slot adds target stand-in selves and stay out (NF561-4).
The two rows whose text NF565 restored after its gates (0x00927EA0, 0x008BAC40): landed objects equal its gated ones (objeq).
