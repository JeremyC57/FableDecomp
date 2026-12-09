# Run vec (DEF62, `PRIORITY def62` H61-1): the CThingMapCell fill-insert chain onto the shared STLport vector

Held by DEF61 (pending/2026-12-08_def61_held, AGENT_HELD fill 0x0085D6C0): the chain's element is NThingMap::CThingMapCell, but the only
shared model of that class (engine/NThingMap_CThingMap.h) includes stlport/fable_containers.h, which clashed with the rows' local `std`
model. This run drops the local models: the four rows are one /Gr retail unit on stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR) over
engine/NThingMap_CThingMap.h's default CThingMapCell, each a thin explicit instantiation (Option S: same preamble, its own instance).
4 rows, all A's; none is in UNMATCHED_ROWS, T3_PORT_QUEUE or a claim other than the coordinator's DEF62 line. No header change.

## Rows
| address | was | now | grade (strict and non-strict) |
|---|---|---|---|
| 0x0085D6C0 | `?fill_ENavigatorType@@YIXPAW4ENavigatorType@@0PBW41@@Z` (made-up, no self_symbols line) | `std::fill<NThingMap::CThingMapCell*, NThingMap::CThingMapCell>` | MATCH, PASS |
| 0x0085E6C0 | `vector<CUnprovenEnum4_0085dc30>::_M_fill_insert` (placeholder) | `vector<NThingMap::CThingMapCell>::_M_fill_insert` (the spelling binder 0x0085E8D0 already binds) | RELOCATION_MATCH, PASS |
| 0x0085DC30 | `uninitialized_fill_n<CUnprovenEnum4_0085dc30*>` | `std::uninitialized_fill_n<NThingMap::CThingMapCell*, unsigned int, NThingMap::CThingMapCell>` | MATCH, PASS |
| 0x0085DBD0 | `?UninitCopy_0085dbd0@@YIPAUSElement@@...` (made-up POD model) | `std::__uninitialized_copy<NThingMap::CThingMapCell*, NThingMap::CThingMapCell*>(.., const __false_type&)` | MATCH, PASS |

Evidence (also in each row's header): every call site of 0x0085E6C0 is that vector (0x0085D280 in CThingMap::InitMapwhoLevels, the
landed resize 0x0085E8D0 at 0x0085E912, the insert(pos, n, x) tail jump 0x0085E830); 0x0085D6C0 / 0x0085DC30 / 0x0085DBD0 are called only
from 0x0085E6C0; Ego_r.pdb CThingMap +0x14 `vector<vector<NThingMap::CThingMapCell> > Cells`; the landed overflow 0x0085E2F0's leaf is
already vector<NThingMap::CThingMapCell>::_M_insert_overflow. No PDB carries these STL instances (STLport spellings, agree_std). Every new
spelling was read from cl's output (evidence/LEAVES.tsv).

Model: the NF68 opt-in set of the landed 0x00AD85D0 unit (FABLE_RETAIL_STLP_FILL_NOINLINE, _UNINITIALIZED_FILL_N_NOINLINE,
FABLE_STLP_OUTOFLINE_UNINIT_COPY, _VECTOR_OVERFLOW_DECL_ONLY, _RANDOM_ACCESS_COPY_BACKWARD) without its out-of-line copy_backward.
**Flags /Gr** (CATALOG_CHANGES.tsv, 4 lines `/O2 /Oy /W3 /Gr`, as the landed /Gr vector unit 0x00770990): every free STLport helper of
this unit is __fastcall in retail, and only under /Gr does VC7.1 expand the inline `__copy_backward_ptrs` into _M_fill_insert as retail
does (without /Gr: an out-of-line cdecl call, DIFFER 253 v 272; evidence/PROBE_GR.txt). The lander compiles with the catalog flags, so the
CATALOG_CHANGES lines must be applied (the trkrun / witness sandbox used a catalog copy with them).
Tests: unchanged (standalone; PassPatterns FILL_OK / `<addr>_TEST PASS` equal the catalog's). No tests/ directory.

## Tables
- TABLE_CHANGES.tsv: 4 deletes (the CUnprovenEnum4_0085dc30 fill / uninitialized_fill_n / __uninitialized_copy / _M_insert_overflow lines,
  witness 0x0085E6C0) and 4 adds (same target and witness, real spelling). No add pair exists in reloc_bindings (grepped). These four
  deletes are the reloc_bindings lines this run removes (none is B's). HAND_TABLE_CHANGES / T3_PULL: none.
- relabel.tsv: 0x0085D6C0 / 0x0085DC30 / 0x0085DBD0 -> `std` (fill / uninitialized_fill_n / __uninitialized_copy), 0x0085E6C0 ->
  `std::vector<NThingMap::CThingMapCell, ...>` / `_M_fill_insert` (clears the STANDIN_LEAF warnings).
- SELF_SYMBOLS.tsv: 4 lines (0x0085D6C0 has no self_symbols line at HEAD: an insert).

## Gates (evidence/)
| gate | result |
|---|---|
| grade non-strict / strict | 3 MATCH + 1 RELOCATION_MATCH, tests PASS; HEAD strict was LEAF_MISMATCH on 3 |
| relsym | 4 objects, 1 "problem": 0x0085E6C0's undefined _M_insert_overflow<CThingMapCell> is not bound yet; it is 0x0085E2F0's own leaf and TABLE_CHANGES adds it |
| pk_all | no NEQ; gained COMDATs are the same helpers under the real element (EQ / NOADDR) |
| purity | genuine x4 (HEAD and new) |
| ppcheck | same x4 |
| vtgate2 / vtmi | OK |
| witness | 4 table lines reproduced (leaf too), 0 of 4 rows miss a pair, 0 adds |
| land_check pre | screen OK; stops at the coordinator's DEF62 claim; lcrest PASS (holds(rows) / results / stale) |
| tracker | exactly EXPECTED_MOVES.tsv (5 moves; 0x0085E2F0 moves too: its placeholder binding is respelt to its own leaf) |

## Not in this run
- 0x0085DE40 (FLAGS F62-1): self `vector<CUnprovenEnum4_0085de40>`, bound as `vector<NThingMap::CThingMapCell>`'s copy ctor by 0x0085EAA0 and as
  two made-up ctors by 0x0085E3E0 / 0x0085EBB0: one address, three spellings. Not in the brief's scope.
