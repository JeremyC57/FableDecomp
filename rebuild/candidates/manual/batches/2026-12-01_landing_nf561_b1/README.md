# NF561 landing (2026-12-01): nine slot-named CAIStateGroup rows, CHoverable::Initialise, CThingCreatureBase::GetCurrentMeshHeight and the 0x00724240 std:: unit

The hand-back is in `pending/2026-12-01_nf561_handback/`. Rulings NF561-1..4 (with the coordinator's checks) are in BRIEF_NF_BATCH.md.
Batches: `_b1/` (this one), `_b2/`, `_b3/`. 14 rows; agree_pdb 32,566 -> 32,578, agree_std 5,338 -> 5,340 (14 moves). Landed with
`land_all.sh` against NF560's post rec dump; every stage passed on the first run. The four catalog relabels were applied after the run
(the coordinator had not copied relabel.tsv), and the tracker stage was re-run after them: the same 14 moves.

## Runs
- **B1 (9 rows):** NF554 slot-named rows onto their engine headers with their PDB selves: 0x00917330, 0x00922FA0, 0x00957BB0,
  0x009365E0, 0x0096F730, 0x0096F6F0, 0x00918AC0, 0x00956460, 0x0091EB60.
- **B2 (2 rows):** 0x0055B880's self `_Forward` -> `?Initialise@CHoverable@NUISystem@@UAEXXZ` (one vftable, no fold) and 0x00661AA0's
  self -> `?GetCurrentMeshHeight@CThingCreatureBase@@QBEMXZ`; both relabelled. 0x0084D8B0's RELOC_NAME warn is gone (NF559-2).
- **B3 (3 rows):** 0x00724240 (NF559's draft) with 0x00724A90 / 0x00724A50 as the std:: `__find_if` / `remove_copy_if` instances (two
  table replaces; one `/alternatename` under NF531-1).

## Pulled at landing
0x00960760 (NF561-2: engine headers exist for its row-local models) and 0x00958CB0 (NF561-3: R499-2), with their table changes, T3
closes and moves. Held at hand-back: 0x00979260 / 0x0097AAE0 (NF561-1, NF563), 0x00941210, 0x00932990, 0x00934920; header lane
0x0092D7C0. See HOLDS.tsv.
