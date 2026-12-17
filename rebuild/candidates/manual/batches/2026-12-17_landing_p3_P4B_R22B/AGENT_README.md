# Kit P4B_R22B (respell_batch.py): three CCountedPointer-pair `std::__adjust_heap` instances take their STLport spelling; the pair operator= records they bind close

Agent B, PLAN5 round 22, unit `group:__adjust_heap<>()` with `group:pair<>` riders (coordinator ruling: a kit per sort TU / element
type across the sort_heap / __adjust_heap / __pop_heap / pair<> units). Kit input `logs/K.tsv` + `logs/HAND.tsv`; sources written by
`logs/compose.py` (body shape: `logs/probe_body_example.cpp`); respell_batch prep / build.

## Rows and evidence
Each row defined `_Adjust_heap` / `AdjustHeap` in a local `FableHeap_<addr>` / `*_006b9f10` model of pair, CCountedPointer and the comparator. It
is now the STLport 4.6 `_heap.c` `__adjust_heap` by explicit instantiation:
- `FABLE_RETAIL_STLP_DECAL_HEAP` body; the catalog `/Gr` gives `__fastcall`;
- shared `stlport/fable_containers.h` std::pair, `engine/CCountedPointer.h`, `engine/CVectorMap.h` CKeyPairCompareLess.

The new self is the `??$__adjust_heap@...@std@@` spelling that the TU's landed `__pop_heap` row binds (census pair).

**Proof:** leaf COMDAT equal to HEAD (LEAFEQ.tsv) under two callee pairs, `__push_heap` and the pair's `operator=`. The pick-any
`pair::operator=` copy emitted here is comdat-identical to the landed operator= row of the same element type (checked against 0x006B8E20,
0x00A834B0 and 0x00AE98E0).

| row | element | binder of the new self | pair operator= target | __push_heap target |
|---|---|---|---|---|
| 0x006B9F10 | pair<unsigned long, CCountedPointer<CFaction> > | 0x006BA180 | 0x006B8E20 (K line) | 0x006B9000 (HAND) |
| 0x00A81170 | pair<long, CCountedPointer<CNavConnectorNode> > | 0x00A81F10 | 0x00A7FAF0 (HAND; its self is still a stand-in) | 0x00A801A0 (HAND) |
| 0x00AE9DF0 | pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> > | 0x00AE9FC0 | 0x00AE98E0 (K line) | 0x00AE9B00 (HAND) |

- **Codex rows touched:** the `__push_heap` targets 0x006B9000, 0x00A801A0 and 0x00AE9B00 are Codex rows (`assign/codex/C11_unknown_placeholders.tsv`).
  - Only this kit's binder spelling of them changes, to the std `??$__push_heap` spelling (TABLE_CHANGES adds those lines).
  - Their sources are untouched, and their records stay split.
- **DECISIONS.tsv:** 3 std (`__adjust_heap`) plus 2 PDB (pair operator= 0x006B8E20 and 0x00AE98E0). decisions_check `--pending --rows` passes all 5.

## Tracker moves: EXPECTED_MOVES.tsv
5 moves:
- 3 split_unknown -> agree_std: 0x006B9F10, 0x00A81170, 0x00AE9DF0;
- 2 split_fixable -> agree_pdb: 0x006B8E20, 0x00AE98E0.

The build's tracker check matches.

## Gate
Gated at d90a442f18: `KIT_P4B_R22B_GATES_PASS` (300 s, `logs/gate.log`).
- pk_all NEQ 0.
- 6b: 3 new selves, 0 defined elsewhere.
- Moves 5 = expected 5.

## LEFT
- **pk_all NEQ (respell_batch LEFT.tsv):** 0x00825B80 (CContainmentVolume, pair operator= 0x00825090) and 0x00828DC0
  (CRegionConnectionNode). The port emits a `CCountedPointer<T>::ReleaseData` pick-any copy that differs from the landed one at 0x00824390 /
  0x00510BF0. That HEAD debt needs its own fix first.
- **0x00827F80** (pair operator= of CRegionConnectionNode) fails ONE_ADDRESS: the same spelling is also at 0x00448380 (split_pdb_multi).
- **0x00A7FAF0:** its self is a stand-in (`SCountedRecord_00a7faf0`), so a self respell is a separate row.
- **0x00448950** (EGameAction / CCountedPointer<const CInputTypeBase>): not probed.

## Landing
- **Queue subject:** `land: three CCountedPointer-pair std::__adjust_heap instances take their STLport spelling, closing two pair operator= records, 5 tracker moves (PLAN5 kit P4B_R22B)`
- Body: `Each row's local FableHeap pair / CCountedPointer / comparator model is replaced by the STLport __adjust_heap (FABLE_RETAIL_STLP_DECAL_HEAP, /Gr) instantiated on the shared std::pair, CCountedPointer and CKeyPairCompareLess. The self takes the ??$__adjust_heap spelling the TU's __pop_heap row binds; the leaf equals HEAD under the __push_heap and pair operator= pairs, and the emitted operator= copies equal the landed operator= rows.`
