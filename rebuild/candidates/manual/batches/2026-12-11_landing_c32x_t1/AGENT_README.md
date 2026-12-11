# C32X run t1: in-place re-author of the STLport sort<CCharString*> family onto std:: spellings (0x005E3A50, 0x005E3740, 0x005E20C0)

Three landed rows, re-authored in place (`rows/<addr>.cpp` replaces each; repo paths unchanged):

| row | repo file | was (global stand-in) | now (leaf) |
|---|---|---|---|
| 0x005E3A50 | `00/5e/STL_sort_005e3a50.cpp` | `?sort@@YIXPAVCCharString@@0@Z` | `??$sort@PAVCCharString@@@std@@YIXPAVCCharString@@0@Z` |
| 0x005E3740 | `00/5e/STL_introsortloop_005e3740.cpp` | `?__introsort_loop@@YIX...` | `??$__introsort_loop@PAVCCharString@@V1@HU?$less@VCCharString@@@std@@@std@@YIXPAVCCharString@@00HU?$less@VCCharString@@@0@@Z` |
| 0x005E20C0 | `00/5e/STL_insertionsort_005e20c0.cpp` | `?__insertion_sort@@YIX...` | `??$__insertion_sort@PAVCCharString@@U?$less@VCCharString@@@std@@@std@@YIXPAVCCharString@@0U?$less@VCCharString@@@0@@Z` |

## Why
- **The split:** the family's leaf rows are already std:: selves. These are 0x005E19A0 __unguarded_insertion_sort, 0x005E0580 __median, 0x005E0650 __unguarded_partition, 0x005E2EB0 __partial_sort, 0x005E1A40 __linear_insert, and 0x005E0710. These three callers modelled the algorithm as global functions, so each leaf was split_unknown: std self against the global spelling.
- **Codex:** pass 32's 0x006A03A0 CCreatureAction_UseObject::Initialise calls the std:: `sort` (run t1n).
- **The change:** only the algorithm part of each TU moves into namespace std, as the STLport 4.6 templates (`sort<It>`, `__introsort_loop<It, Tp, Size, Compare>`, `__insertion_sort<It, Compare>`). Each row explicitly instantiates its function for CCharString* with std::less<CCharString>.
- **Unchanged:** the prelude (the local CCharString / CBasicString model and the out-of-line comparator) and every body statement. All callee spellings now equal the callees' std:: selves.

## Gates
| row | plain (head / new) | strict (head / new) | test |
|---|---|---|---|
| 0x005E3A50 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH / RELOCATION_MATCH | PASS |
| 0x005E3740 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH / RELOCATION_MATCH | PASS |
| 0x005E20C0 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH / RELOCATION_MATCH | PASS |

- The landed tests are unchanged standalone models. They pass against the new objects.
- **pk:** no NEQ (2 / 3 / 6 NOADDR). Purity genuine. No banned text.
- **own_split:** the gate run before the table changes shows the old global spellings. TABLE_CHANGES resolves them.
- **Link:** the three objects each define `??MCBasicStringChar@@QBE_NABU0@@Z` (the out-of-line comparator). The HEAD objects of the same three rows show the same duplicate, so it is pre-existing and not introduced here.

## Landing files
- **TABLE_CHANGES.tsv:** seven `replace` lines. Each global CCharString spelling becomes the std:: spelling, same target, witness the calling row: __linear_insert 0x005E1A40; __introsort_loop 0x005E3740; __median 0x005E0580; __partial_sort 0x005E2EB0; __unguarded_partition 0x005E0650; __insertion_sort 0x005E20C0; __unguarded_insertion_sort 0x005E19A0. None of the std:: spellings was bound before, and no other source uses the global CCharString spellings.
- **SELF_SYMBOLS.tsv:** the three new leaves.
- **relabel.tsv:** the three template names.
- **CATALOG_CHANGES.tsv:** the auto-re-candidates names with template arguments, in the style of the family's leaf rows.
- **DESCRIPTIVE_CHANGES:** none.

## DEBT
None. DEBT.tsv is header only.

## Tracker
evidence/TRACKER_SIM.tsv (with the respell, the self symbols and the table changes applied) shows eight moves to agree_std:

| address | old | new |
|---|---|---|
| 0x005E3A50 | agree_unverified | agree_std |
| 0x005E3740 | agree_unverified | agree_std |
| 0x005E20C0 | agree_unverified | agree_std |
| 0x005E0580 | split_unknown | agree_std |
| 0x005E0650 | split_unknown | agree_std |
| 0x005E19A0 | split_unknown | agree_std |
| 0x005E1A40 | split_unknown | agree_std |
| 0x005E2EB0 | split_unknown | agree_std |

Baseline: trk/rec.json recomputed at a851b52337.

## Base / T3
- orig/ matches a851b52337. No other run of mine touches these addresses.
- T3_PORT_QUEUE: no line for any of the eight addresses.

## Landing order
t1, then t1n (0x006A03A0). One commit is fine.
