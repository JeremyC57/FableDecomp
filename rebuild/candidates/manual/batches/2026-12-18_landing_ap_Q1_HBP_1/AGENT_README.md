# Kit Q1_HBP_1: CHandleBasedMemoryPool::Unlock moves onto the shared header under its PDB name, with the pool's free-list and handle members declared

PLAN7 producer Q1 (lane A), unit class:CHandleBasedMemoryPool (queue/Q1.tsv line 4, 9 records). The hport first pass ported 0 of 9. Proven and
assembled by `respell_batch.py prep / build --hand --headers` (`logs/Q1_HBP_1.tsv`, `logs/edits.patch`). Built at 08831e4f1a: 1 row proven,
1 self respell, 0 table lines; predicted moves 1, tracker check matches.
Gated at 3030fe716b: KIT_Q1_HBP_1_GATES_PASS in 82 s (logs/gate_Q1_HBP_1.log).

## Row
0x00A02710 Unlock: `CHeader* area = Handles[handle].Header; if (area->Locked) { area->Locked = 0; LockCount--; }` on engine/CHandleBasedMemoryPool.h
(FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG). MATCH v retail; was the free stand-in CHandleBasedMemoryPool_Unlock (fastcall, row-local model).

## Header (one guarded add-only opt-in; no layout change)
engine/CHandleBasedMemoryPool.h, FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS inside the DEFRAG class: Ego_r.pdb / FableWin.pdb private
InsertFreeArea (0x00A01DA0) and RemoveFreeArea (out of line 0x00A01E00; body given, retail expands it in CombineAreas), public Unlock /
GetSizeFromHandle, protected InternalSetResource. Only Unlock is used by this kit; the others are declared for the follow-up below
(all probed against retail with this opt-in). `--headers`: 313 includers checked, 1 differs (this row).

## Gate 1 (wider kit, held: logs/gate1_stop_Q1_HBP_1.log)
The first build had six rows (CombineAreas 0x00A01E40, CombineAdjacentAreas 0x00A02470, GrowFreeArea 0x00A02C00 as the Option S thin row of
the 0x00A02DF0 unit, Unlock, GetSizeFromHandle 0x00A026D0, InternalSetResource 0x00A028B0; each MATCH / RELOCATION_MATCH v retail, leaf equal
to HEAD). The gate stopped on the tracker: moves 9 v expected 3, and 0x00A01DA0 / 0x00A028F0 gain a spelling outside EXPECTED_MOVES. Six
addresses (00a01da0 00a01e40 00a01ed0 00a026d0 00a028b0 00a028f0) go split_unknown -> split_fixable because binders outside the unit keep their
stand-ins (00a02370, 00a02b30, 00a030d0, 00a893c0, 00a62e40; MoveArea's self 0x00A028F0 and 0x00C28DC0.. still compile it), which the build's
predictor does not count. This kit keeps only the row with no such side effect. The five other probes (sources in the producer's scratch,
p7_q1/u4/full/final) land together with those binders in one kit, or with a ruling that accepts split_unknown -> split_fixable as expected.

## Moves (1, EXPECTED_MOVES.tsv)
00a02710 split_fixable -> agree_pdb.

**Reservation check.** `reserved.py`: 0x00A02710 free.

## Landing
- Queue subject: `land: Q1_HBP_1, CHandleBasedMemoryPool::Unlock moves onto the shared header under its PDB name, 1 row, 1 tracker move (PLAN7 kit Q1_HBP_1)`
- Body: `Unlock takes its Ego_r.pdb / FableWin.pdb spelling on engine/CHandleBasedMemoryPool.h, with one guarded opt-in that declares the pool's free-list and handle members (PDB spellings). The row matches retail and is leaf equal to HEAD under the self rename.`
