# C32X run s1: in-place re-author of landed row 0x007C8130 as std::__find<CThingGameObject**, CThingGameObject*> (STLport)

Row: 0x007C8130, repo file `rebuild/src/compiled/00/7c/global_Find007c8130_007c8130.cpp` (in place; `rows/007c8130.cpp` replaces it).

- **Before:** a stand-in, `?Find_007c8130@@YIPAJPAJ0ABJUCIteratorTag@@@Z`, a hand-written Dinkumware-style long* model (tracker: standin).
- **Now:** the STLport 4.6.2 _algobase.c `__find` from `stlport/fable_algorithm.h` (FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH + _NOINLINE_BODY), explicitly instantiated for the range its caller names.
- **New leaf:** `??$__find@PAPAVCThingGameObject@@PAV1@@std@@YIPAPAVCThingGameObject@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z`
- **Name:** this is the spelling Codex pass 32's 0x007C81F0 CTCHitOnCollision::OnCollision binds (run s1n). As a std:: template it has no PDB spelling (agree_std). Whether other 4-byte instantiations fold onto this address is not proven.

## Gates
| grade | head | new |
|---|---|---|
| plain | MATCH | MATCH |
| strict | LEAF_MISMATCH | MATCH |

- MATCH means no relocations. pk: no other function.
- Purity genuine (source and test). No banned text. own_split none.
- **Test (new, links the row):** the header without the body arm declares `__find` only, so the calls resolve to the row's instantiation. It covers ranges of length 0..12, the value at every position, the first of two duplicates, and an absent value: 157 cases PASS.

## Landing files
- SELF_SYMBOLS.tsv: the new leaf.
- relabel.tsv: `std / __find<class CThingGameObject **, class CThingGameObject *>`.
- CATALOG_CHANGES.tsv: the auto-re-candidates name `std::__find<CThingGameObject **, CThingGameObject *>`, in the style of the landed __find rows.
- TABLE_CHANGES: none. No table line binds the old spelling, and no other source uses it.
- DESCRIPTIVE_CHANGES: none.

## Tracker
evidence/TRACKER_SIM.tsv (with this run's respell and self symbol applied): 0x007C8130 standin -> agree_std.

## Base / T3
- orig/ is the worktree (3c1bb11b98). No landed run of mine touches 0x007C8130.
- T3_PORT_QUEUE: no line.

## Landing order
s1, then s1n (0x007C81F0). One commit is fine.
