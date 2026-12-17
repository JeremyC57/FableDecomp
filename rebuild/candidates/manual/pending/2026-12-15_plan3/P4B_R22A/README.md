# Kit P4B_R22A (respell_batch.py): seven `std::sort_heap<>` instances take their STLport template spelling (sort TUs ported onto the shared heap opt-ins)

Agent B, PLAN5 round 22: unit `group:sort_heap<>()` (moved from lane C). Kit input `logs/K.tsv` + `logs/HAND.tsv`; sources written by
`logs/compose.py` from probe bodies made by `logs/gen.py` (`logs/rows1.txt`, `logs/rows2.txt`); respell_batch prep / build.

## Rows and evidence
Each row defined a local non-template `sort_heap` / `SortHeap_<addr>` over a local pair / comparator model. It now has the STLport 4.6
`sort_heap` template, made by explicit instantiation on the shared headers. This is the NF87 route of the landed row 0x00AF3770:
- `FABLE_RETAIL_STLP_SORT_HEAP_BODY`, plus `FABLE_RETAIL_STLP_HEAP` where retail calls `__pop_heap` out of line;
- `stlport/fable_containers.h` std::pair;
- `engine/CVectorMap.h` CKeyPairCompareLess, `engine/CKeyPairCompareGreater.h`, `engine/CCountedPointer.h`;
- the enum headers `engine/ETCInterfaceType.h` and `engine/EReactionSpeechType.h`.

The new self is the `??$sort_heap@...@std@@` spelling that the row's partial_sort caller already binds, which is the PDB name (tracker
agree_pdb). Proof: the leaf COMDAT equals HEAD under one callee pair (LEAFEQ.tsv, 7 lines). Where `__pop_heap` is emitted, its pick-any
copy is comdat-identical to the landed callee row's object (checked against 0x006BA180 and 0x00A81F10).

| row | element / comparator | caller binding std | out-of-line callee |
|---|---|---|---|
| 0x004CD130 | pair<ETCInterfaceType, CTCBase*> / CKeyPairCompareLess | 0x004CD370 | __adjust_heap 0x004CBED0 |
| 0x00680E00 | pair<EReactionSpeechType, long> / CKeyPairCompareLess | 0x006810E0 | __adjust_heap 0x00680750 |
| 0x0088CEA0 | pair<long, CAIStateGroupBase*> / CKeyPairCompareGreater | 0x0088CFD0 | __adjust_heap 0x0088CA20 |
| 0x009B5BB0 | pair<unsigned long, long> / CKeyPairCompareLess | 0x009B6B70 | __adjust_heap 0x009B2FF0 |
| 0x009B5C10 | pair<unsigned long, unsigned long> / CKeyPairCompareLess | 0x009B6BE0 | __adjust_heap 0x009B3060 |
| 0x006BA830 | pair<unsigned long, CCountedPointer<CFaction> > / CKeyPairCompareLess | 0x006BADB0 | __pop_heap 0x006BA180 |
| 0x00A83600 | pair<long, CCountedPointer<CNavConnectorNode> > / CKeyPairCompareLess | 0x00A83E80 | __pop_heap 0x00A81F10 |

- **Callee spellings:** each row's callee reference also moves to the std spelling. For 0x006BA180 this is a K.tsv line: its self
  already has the std spelling, so the record closes. The other callees are HAND lines (owner, old, new, target). Those callee selves are
  still stand-ins, so their records stay split_unknown: one disagreeing binder fewer, no status change.
- **0x0088CA20** is in SHARED_ROWS (B, CODEX). Only this kit's binder spelling of it changes; its source is untouched.
- **DECISIONS.tsv:** 7 PDB names (empty basis) plus 0x006BA180 (std). decisions_check `--pending --rows` passes all 8.
- **Tests:** the rows' tests are standalone behaviour tests with their own types, so they are unchanged.

## Tracker moves: EXPECTED_MOVES.tsv
8 moves:
- 7 split_fixable -> agree_pdb: 0x004CD130, 0x00680E00, 0x006BA830, 0x0088CEA0, 0x009B5BB0, 0x009B5C10, 0x00A83600;
- 1 split_unknown -> agree_std: 0x006BA180.

The build's tracker check matches.

## Gate
Gated at 3f0268f812: `KIT_P4B_R22A_GATES_PASS` (325 s, `logs/gate.log`).
- Step 5: pk_all NEQ 0.
- Step 6b: 7 new selves, 0 defined elsewhere.
- Step 8: moves 8 = expected 8.

## LEFT (rows of the unit left out, with reasons)
- **0x00BEE990** (pair<long, CCompositeSurfaceInfo>): the gate stopped it on an unbooked no-home pick-any copy,
  `??_GCCompositeSurfaceInfo@@UAEPAXI@Z`, that the leaf reaches. Dropped, along with its callee move 0x00BEE070.
- **0x007A3B60** (CThing** / CThingCompare_NearestToPos): 6b. The landed row 0x007A4140 has its own, differing pick-any copy of the same
  sort_heap. Dropped, along with 0x007A34A0. That copy must be made equal first.
- **Probe failures:**
  - 0x00BEF350 (decal pair): the leaf differs, because the vector copy is inline.
  - 0x006BF0E0 (CMusicManager.h) and 0x0086C950 (CRandomAppearanceMorph.h): compile timeout over 500 s.
  - 0x009B8CA0: CDefinitionManager.h has no CDefClassInfo.
- **No route without a header change:** 0x00624FC0, 0x00A466F0, 0x009E7950, 0x00CB6F10 and 0x00CBC580. Their out-of-line `__pop_heap`
  callee self is still a stand-in, and STLP_HEAP would emit a new std-spelled definer. 0x007FA980 calls `__pop_heap_aux` out of line, and
  no opt-in pairs that with SORT_HEAP_BODY.
- **Untrusted target:** 0x0080A3F0 and 0x008182E0 (`?A0x` per-TU names); 0x00A338C0, 0x00A339A0, 0x00A6B990, 0x00A719A0 and 0x00A71A40
  (class-keyed pair / `@std` element); 0x00CBC470 (research).
- **B8 P_self binders (sort_heap self already PDB):** not attempted here.

## Landing
- **Queue subject:** `land: seven std::sort_heap instances take their STLport template spelling on the shared heap opt-ins, 8 tracker moves (PLAN5 kit P4B_R22A)`
- Body: `Each row's local pair / comparator / heap-helper model is replaced by the STLport sort_heap template (FABLE_RETAIL_STLP_SORT_HEAP_BODY, with FABLE_RETAIL_STLP_HEAP where __pop_heap is out of line) instantiated on the shared headers, as the NF87 row 0x00AF3770. Each self takes the ??$sort_heap spelling its partial_sort caller already binds; the leaf COMDAT equals HEAD under one callee pair, and the emitted __pop_heap copies equal the landed callee rows.`
