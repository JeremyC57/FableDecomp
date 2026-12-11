# C32X run u1: in-place re-author of the vector<vector<CCard*> > family onto the STLport allocator spellings (0x007DCB10, 0x007DC600, 0x007DC650, 0x007DCAD0)

Four landed rows, re-authored in place (`rows/<addr>.cpp` replaces each; repo paths unchanged):

| row | repo file | was | now (leaf) |
|---|---|---|---|
| 0x007DCB10 | `00/7d/STLvectorvectorCCard_insert_007dcb10.cpp` | `?insert@?$vector@V?$vector@PAVCCard@@@std@@@std@@...` (no allocator) | `?insert@?$vector@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@V?$allocator@...@2@@std@@QAEPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@2@PAV32@ABV32@@Z` |
| 0x007DC600 | `00/7d/global_CopyBackwardCElement12007dc3f0007dc600_007dc600.cpp` | `?CopyBackward_CElement12_007dc3f0_007dc600@@...` (global stand-in) | `??$__copy_backward@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@PAV12@H@std@@YI...` |
| 0x007DC650 | `00/7d/global_CopyCElement12007dc3f0007dc650_007dc650.cpp` | `?Copy_CElement12_007dc3f0_007dc650@@...` (global stand-in) | `??$__copy@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@PAV12@H@std@@YI...` |
| 0x007DCAD0 | `00/7d/global_PushBackCElement12007dc350007dcad0_007dcad0.cpp` | `?PushBack_CElement12_007dc350_007dcad0@CRetailVector_CElement12_007dc350@@...` (standin) | `?push_back@?$vector@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@V?$allocator@...@2@@std@@QAEXABV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@2@@Z` |

Full leaves: SELF_SYMBOLS.tsv. (The HEAD 0x007DCB10 `// Leaf:` line was truncated to `?insert@?$vector@`; the new one is complete.)

## Why
- **The split:** the family's other rows are already std:: selves with the allocator parameter: 0x007DC350 vector<CCard*> copy ctor, 0x007DC3F0 operator=, 0x007DC9A0 _M_insert_overflow (protected, `IAE`). 0x007DCB10 modelled vector without its allocator; 0x007DC600 / 0x007DC650 / 0x007DCAD0 were generic CElement12 stand-ins. So each of the three callees was split_unknown.
- **Codex:** pass 32's 0x007DB5C0 CTCTavernGameCardBlackjack::Split calls insert under the allocator spelling (run u1n). Landing it on HEAD would split 0x007DCB10 (UNITS: FAIL:007dcb10:agree_std>split_unknown).
- **The change:** 0x007DCB10 gains `template <class _Tp, class _Alloc = allocator<_Tp> > class vector` and a protected `_M_insert_overflow`, as in STLport. The three stand-ins become the STLport 4.6 templates / member they are: `__copy_backward<It1, It2, _Distance>` and `__copy<It1, It2, _Distance>` (tag by `const random_access_iterator_tag&`, distance `int*`, explicit instantiation for vector<CCard*>*), and `vector<vector<CCard*> >::push_back`. Body statements are unchanged in all four.
- **Identity of 0x007DCAD0:** retail has no direct call to it. Its callees are 0x007DC350 and 0x007DC9A0, called as `(_M_finish, __x, __false_type(), 1, true)`: STLport's push_back for this vector. 0x007DC600 is called from 0x007DCB9E (insert) and 0x007DC70C; 0x007DC650 from erase 0x007DC8D0 and 0x007DC72C. The calls at 0x007DC70C / 0x007DC72C sit in small unlanded wrappers starting at 0x007DC700 / 0x007DC720.

## Gates
| row | plain (head / new) | strict (head / new) | test |
|---|---|---|---|
| 0x007DCB10 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH / RELOCATION_MATCH | PASS |
| 0x007DC600 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH / RELOCATION_MATCH | PASS |
| 0x007DC650 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH / RELOCATION_MATCH | PASS |
| 0x007DCAD0 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH / RELOCATION_MATCH | PASS |

- The landed tests are unchanged standalone models. They pass against the new objects.
- **pk:** no NEQ (0x007DCB10 1 EQ / 7 NOADDR; 0x007DCAD0 1 EQ / 2 NOADDR; 0x007DC600 / 0x007DC650 none). Purity genuine. No banned text.
- **own_split:** the gate run before the table changes shows 0x007DCB10's old `__copy_backward` spelling. TABLE_CHANGES resolves it.
- **objcheck9 with the table changes** (evidence/OBJCHECK9_after_tables.txt): every undefined external is bound. The only finding per row is `leaf:` (the leaf is in no PDB set). HEAD gives the same `leaf:` finding for all four rows, agree_std 0x007DCB10 included (evidence/OBJCHECK9_head.txt).
- **apply_table --dry** on a copy of the HEAD table (evidence/APPLY_TABLE_DRY.txt): u1 7 replaces, u1n 3 adds, 0 misses, no new multi-target symbol. Four replaces land on a (symbol, target) pair that another witness already holds (copy ctor and `_M_insert_overflow`); apply_table keeps one line per witness, as for the 165 such pairs already at HEAD.
- **Link:** the four new objects together: 0 duplicates.

## Landing files
- **TABLE_CHANGES.tsv:** seven `replace` lines, each onto the callee row's own self spelling, same target and witness:
  - witness 0x007DCB10: `__copy_backward` (0x007DC600), copy ctor (0x007DC350), operator= (0x007DC3F0), `_M_insert_overflow` (0x007DC9A0, now `IAE`).
  - witness 0x007DC600: `??4CElement12_007dc3f0` -> operator= (0x007DC3F0).
  - witness 0x007DCAD0: `??0CElement12_007dc350` -> copy ctor (0x007DC350); `?InsertGrow@CRetailVector_CElement12_007dc350` -> `_M_insert_overflow` (0x007DC9A0).
  - 0x007DC650's operator= call has no table line at HEAD (the table is keyed on symbol + target, and that pair is already bound); it needs none.
- **SELF_SYMBOLS.tsv / relabel.tsv:** the four new leaves and template names.
- **CATALOG_CHANGES.tsv:** auto-re-candidates names, in the style of 0x007DC9A0.
- **DESCRIPTIVE_CHANGES:** none. No descriptive_names line names these rows.
- `rebuild/oracles/reloc_audit.tsv` still names the CElement12 symbols on its 0x007DC600 / 0x007DC650 / 0x007DCAD0 lines. It is a generated audit; regenerate it if the landing does.

## DEBT
None. DEBT.tsv is header only.

## Tracker
evidence/TRACKER_SIM.tsv (respell, self symbols and table changes applied) shows six moves to agree_std. 0x007DCB10 stays agree_std.

| address | old | new |
|---|---|---|
| 0x007DC350 | split_unknown | agree_std |
| 0x007DC3F0 | split_unknown | agree_std |
| 0x007DC600 | split_unknown | agree_std |
| 0x007DC650 | split_unknown | agree_std |
| 0x007DC9A0 | split_unknown | agree_std |
| 0x007DCAD0 | standin | agree_std |

Baseline: trk/rec.json at a851b52337. Independent of runs t1 / t1n (no shared address, file or table line).

## Base / T3
- orig/ matches a851b52337. No other run of mine touches these addresses.
- T3_PORT_QUEUE: no line for any of the eight addresses (0x007DC350 / 3F0 / 600 / 650 / 9A0 / AD0 / B10, 0x007DB5C0).

## Landing order
u1, then u1n (0x007DB5C0). One commit is fine.
