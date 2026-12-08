# Landing nfb12_sort829 (2026-12-08): account B's acctB_b12b13 line 3, the CRegionConnectionNode sort family

Agent NFB12 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB12.md`, `PRIORITY nfb12`), coordinator account A. Agent README: AGENT_README.md.

## Rows (4, all A rows)
All four are ported onto the shared headers with NF180's recipe (0x00CB7780 / 0x00CB70E0 / 0x00CB77E0 / 0x00CB7800). No header change; tests are
unchanged.

| address | new self |
|---|---|
| 0x008298F0 | STLport `sort<pair<long, CCountedPointer<CRegionConnectionNode>>*, CKeyPairCompareLess<...>>` |
| 0x008296F0 | STLport `__final_insertion_sort` |
| 0x00829950 | `CVectorMap<long, CCountedPointer<CRegionConnectionNode>, ...>::Sort` (FableWin 0x027DC7D0, one PDB) |
| 0x00829970 | `CVectorMap<...>::Update` (FableWin 0x027DB9B0, one PDB); was the made-up `?OnInitialActivate@@YIXPAVCTCVillage@@@Z` |

## reloc_bindings and catalog
- **5 deletes:** InsertionSort_008295e0, UnguardedInsertionSortAux_00828d80, FinalInsertionSort_008296f0, IntrosortLoop_008297f0, and
  `?SetGuiBoolValue@@YIXPAXH_N@Z 008298f0`.
- **3 adds:** the STLport self spellings of 0x00828D80 / 0x008295E0 / 0x008296F0, each witnessed by a run row.
- **Catalog:** relabel.tsv also fixes 0x00828D80's catalog label. That is catalog only, and it clears a RELOC_NAME warning.

## Gates
- pre PASS; lander 4 landed / 0 held.
- Tracker: exactly the 7 expected moves (agree_pdb 34,237, agree_std 5,567). 0x00828D80, 0x008295E0, 0x008296F0, 0x008297F0 and 0x008298F0 move
  to agree_std; 0x00829950 and 0x00829970 move to agree_pdb.
- pk_all OK; re-witness 3 / 3; post PASS.

## R-NFB12-1 (informational)
B's request named 0x00829950 Update. Its bytes have no Dirty test, so it is Sort. The Dirty-tested caller 0x00829970 is Update. Both names are
from one PDB (FableWin) and are used as proven.
