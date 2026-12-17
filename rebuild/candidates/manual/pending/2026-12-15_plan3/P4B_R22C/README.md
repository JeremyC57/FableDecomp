# Kit P4B_R22C (respell_batch.py): three scalar-pair `std::__adjust_heap` instances take their STLport spelling; two `__push_heap` records close

Agent B, PLAN5 round 22, unit `group:__adjust_heap<>()`. Based on P4B_R22A (landed 1498524be1), whose sort_heap rows now bind these
addresses under the std spelling. Kit input `logs/K.tsv` + `logs/HAND.tsv`; sources by `logs/compose.py` (body shape:
`logs/probe_body_example.cpp`); respell_batch prep / build.

## Rows and evidence
Each row defined `_Adjust_heap` / `AdjustHeap` over a local SPair / SLess or FableHeap model. It is now the STLport 4.6 `_heap.c`
`__adjust_heap` by explicit instantiation:
- `FABLE_RETAIL_STLP_DECAL_HEAP` body; the catalog `/Gr` gives `__fastcall`;
- shared `stlport/fable_containers.h` std::pair, with `engine/CVectorMap.h` CKeyPairCompareLess or `engine/CKeyPairCompareGreater.h`;
- `__push_heap` emitted out of line, as in retail.

The new self is the spelling that the partial_sort row and the R22A sort_heap row bind. Proof: leaf COMDAT equal to HEAD under the one
`__push_heap` pair (LEAFEQ.tsv).

| row | element / comparator | __push_heap target |
|---|---|---|
| 0x0088CA20 | pair<long, CAIStateGroupBase*> / CKeyPairCompareGreater | 0x0088C7C0 (Codex C11; HAND, binding only) |
| 0x009B2FF0 | pair<unsigned long, long> / CKeyPairCompareLess | 0x009B1D10 (self already std; comdat-identical; K line) |
| 0x009B3060 | pair<unsigned long, unsigned long> / CKeyPairCompareLess | 0x009B1D80 (self already std; comdat-identical; K line) |

- **0x0088CA20** is in SHARED_ROWS (B, CODEX). No pending kit or decision touches it (grep of pending/*/FILES.tsv, OWNERS.tsv and
  plan5/decisions).
- **DECISIONS.tsv (5, std):** decisions_check `--pending --rows` reports COVERAGE for 0x0088CA20 / 0x009B2FF0 / 0x009B3060 (binding rows
  0x0088CEA0 / 0x009B5BB0 / 0x009B5C10 not in the kit). That is a stale `rows_touched`: since R22A those sort_heap rows already bind the
  decided spelling, and the build's census check and the gate agree.

## Tracker moves: EXPECTED_MOVES.tsv
5 split_unknown -> agree_std: 0x0088CA20, 0x009B2FF0, 0x009B3060, 0x009B1D10, 0x009B1D80.

## Gate
Gated at 3c2dd64e06: `KIT_P4B_R22C_GATES_PASS` (248 s, `logs/gate.log`).
- pk_all NEQ 0.
- 6b: 3 new selves, 0 defined elsewhere.
- Moves 5 = expected 5; 0 spellings gained outside EXPECTED_MOVES.

## LEFT
- **0x004CBED0** (pair<ETCInterfaceType, CTCBase*>): its binder respell gives Codex row 0x004CB640 (`?_Push_heap@N004cb640@@`, C10) a new
  spelling outside EXPECTED_MOVES (gate step 8 stop). The probe and build proved it; it waits for 0x004CB640's own port.
- **0x00680750** (pair<EReactionSpeechType, long>): proven, but its respell moves the Codex C10 rows 0x00680460 and 0x004CFD80 (the shared
  C name `_Push_heap`) standin -> agree_std / agree_unverified. Those are Codex records, so it is left for a joint decision.

## Landing
- **Queue subject:** `land: three scalar-pair std::__adjust_heap instances take their STLport spelling, closing two __push_heap records, 5 tracker moves (PLAN5 kit P4B_R22C)`
- Body: `Each row's local SPair / SLess or FableHeap model is replaced by the STLport __adjust_heap (FABLE_RETAIL_STLP_DECAL_HEAP, /Gr) instantiated on the shared std::pair and comparator headers; __push_heap stays out of line as in retail. The self takes the ??$__adjust_heap spelling its partial_sort and (since P4B_R22A) sort_heap callers bind; leaf equal to HEAD under the __push_heap pair; the two __push_heap rows whose selves were already std close.`
