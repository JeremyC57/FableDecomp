Rows compiled: 1000 (grades {'RELOCATION_MATCH': 792, 'MATCH': 199, 'NOPRECHECK': 7, 'NOLOCK': 2}); graded rows: 991, of which 653 witness no table line (zero-witness stratum).

| Kind | Leaf relocations | Missing pair (no table line) | Witness-level (pair under another witness) | Witnessed by this row |
|---|---:|---:|---:|---:|
| func | 5549 | 73 | 4879 | 597 |
| data | 382 | 11 | 320 | 51 |
| vftable | 438 | 16 | 285 | 137 |
| c | 351 | 5 | 320 | 26 |
| all | 6720 | 105 | 5804 | 811 |

R499-2 (the symbol is not the target's self), pairs by table class x target status:

| Table | Target status | Pairs |
|---|---|---:|
| other_witness | split_fixable | 218 |
| same_witness | split_unknown | 125 |
| same_witness | split_fixable | 88 |
| other_witness | split_unknown | 45 |
| missing | agree_pdb | 18 |
| missing | split_fixable | 14 |
| missing | split_unknown | 11 |
| missing | standin | 9 |
| missing | agree_std | 9 |
| other_witness | split_pdb_multi | 8 |
| missing | agree_unverified | 7 |
| same_witness | split_pdb_multi | 4 |
| missing | agree_descriptive | 2 |
| missing | split_pdb_multi | 1 |

Rows with >= 1 missing pair: 85; rows with >= 1 other-spelling pair: 279; rows binding another spelling at an agree_pdb target (a split the table hides): 18.
Of the zero-witness rows, 70 have >= 1 missing pair; 204 have no relocation the table could record at all.
Rows binding another spelling where the table records that spelling under ANOTHER witness (a binder no table line names; a T1 respell wave driven by the table misses it): 128.
