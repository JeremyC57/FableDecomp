# Kit P4B_R23A (respell_batch.py): three scalar `std::__adjust_heap` instances take their STLport spelling; two Codex `_Push_heap` riders

Agent B, PLAN5 round 23, unit `group:__adjust_heap<>()` (coordinator ruling round 23, item 1). Kit input `logs/K.tsv` + `logs/HAND.tsv`
(header only); sources by `logs/compose.py` (body shape: `logs/probe_body_example.cpp`); respell_batch prep / build.

## Rows and evidence
Each row defined `_Adjust_heap` over a local SPair / SLess, SFloatLess or CAStarState model. It is now the STLport 4.6 `_heap.c`
`__adjust_heap` by explicit instantiation (`FABLE_RETAIL_STLP_DECAL_HEAP` body; the catalog `/Gr` gives `__fastcall`; `__push_heap`
emitted out of line, as in retail). The new self is the spelling its STLport caller binds. Proof: leaf COMDAT equal to HEAD under the
one `__push_heap` pair (LEAFEQ.tsv); the probes predicted each build.

| row | element / comparator | header | __push_heap target |
|---|---|---|---|
| 0x00680750 | pair<EReactionSpeechType, long> / CKeyPairCompareLess | stlport/fable_containers.h, engine/CVectorMap.h, engine/EReactionSpeechType.h | 0x00680460 (Codex C10, RESERVED: binding add only) |
| 0x00A5A580 | float / std::less<float> | stlport/fable_containers.h | 0x00A586D0 (Codex C6, RESERVED: binding only, see below) |
| 0x00A20750 | CNavigatorAStar::CAStarState* / CAStarStateTotalGreaterThan | engine/CNavigatorAStar.h (the SEARCH_PASS23 opt-in set the landed CNavigatorAStar rows use) | 0x00A206F0 (binding only; its third binder 0x00A22460 already spells it so) |

- **0x00A5A7D0 (sort_heap, owner, 0 moves):** its out-of-line callee 0x00A586D0 was declared with the Dinkumware `_Push_heap` name. The
  kit renames that declaration and its call to the STLport `__push_heap` (same parameters; objeq under the one pair, same bytes). Without
  it, 0x00A5A580's respell would give 0x00A586D0 a third spelling (gate step 8 stop, the 0x004CB640 case). With it, 0x00A586D0 keeps 2
  spellings (binders `??$__push_heap`, self `?_Push_heap`), stays split_unknown and no Codex source changes: TABLE_CHANGES deletes the two
  pairs nobody binds any more and adds the std one.
- **0x00A5A580** is in SHARED_ROWS (B, CODEX). No pending kit or plan5/decisions file touches it, 0x00A5A7D0, 0x00A20750 or 0x00680750.
- **DECISIONS.tsv (3, std):** decisions_check `--pending --rows` passes 0x00A5A580 / 0x00A20750 and reports COVERAGE for 0x00680750
  (binding row 0x00680E00 not in the kit). That is a stale `rows_touched`: since P4B_R22A that sort_heap row already binds the decided
  spelling, and the build's census check and the gate agree.

## Tracker moves: EXPECTED_MOVES.tsv
5 moves:
- 3 split_unknown -> agree_std: 0x00680750, 0x00A5A580, 0x00A20750;
- **riders (Codex records, no Codex source changed; binding-only table add at 0x00680460):**
  - 0x00680460 standin -> agree_std (its binder 0x00680750 now spells it `??$__push_heap<pair<EReactionSpeechType,long>*,...>`);
  - 0x004CFD80 standin -> agree_unverified (its stand-in self `_Push_heap` is no longer shared with 0x00680460).

## Gate
Gated at 8164952489: `KIT_P4B_R23A_GATES_PASS` (237 s, `logs/gate.log`).
- pk_all NEQ 0 (5 no-home inline helper copies listed, unreached, none stopping).
- 6b: 3 new selves, 0 defined elsewhere.
- Owner link: LNK2005 gained 0. Moves 5 = expected 5; 0 spellings gained outside EXPECTED_MOVES.

## LEFT
- **0x004CBED0** (pair<ETCInterfaceType, CTCBase*>): dropped again by the coordinator ruling (round 23). Its binder respell gives Codex row
  0x004CB640 a new spelling without a status move (gate step 8). FINDINGS.tsv line.

## Landing
- **Queue subject:** `land: three scalar std::__adjust_heap instances take their STLport spelling, with two Codex _Push_heap riders, 5 tracker moves (PLAN5 kit P4B_R23A)`
- Body: `Each row's local pair / float / CAStarState model is replaced by the STLport __adjust_heap (FABLE_RETAIL_STLP_DECAL_HEAP, /Gr) instantiated on the shared std::pair, std::less and CNavigatorAStar headers; __push_heap stays out of line as in retail. The self takes the ??$__adjust_heap spelling its STLport caller binds; leaf equal to HEAD under the __push_heap pair. The sort_heap row 0x00A5A7D0 respells its callee 0x00A586D0 from the Dinkumware _Push_heap to __push_heap (same bytes). Riders: Codex records 0x00680460 (agree_std) and 0x004CFD80 (agree_unverified) move by binding only.`
