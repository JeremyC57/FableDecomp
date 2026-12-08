# NFB12 runs: summary and landing order

Every run was built against $A/base: wt_BEH69 with every newer main-checkout file laid over it (rebuilt after sort829 / vlong landed).
None of the runs changes a header file; every header opt-in is an existing macro. The runs have no shared rows and no shared table pairs.

## Landing order
1. **sort829** and **vlong** landed earlier.
2. **cam** comes first of the remaining runs (the coordinator's interrupt). It clears B's 0x0069A2A0 split_fixable state.
3. **shape2**, **binders303**, **fillnav1** and **nfb9b** are independent of each other (no shared rows or pairs) and can land in any order.
4. **pkdtor** needs B's 0x00C2CBD0 row (batch acctB_b12b16, landed): its 6 thin rows include that source. It shares no row or pair with the other runs.

## Runs
| run | rows | held | serves | tracker moves | tables / rulings |
|---|---|---|---|---|---|
| cam | 10 | 2 (0x00697E20 T3 nf314, 0x0069C2F0 T3 nf295) | acctB_b12b14, NAME_FIXES_QUEUE 14439-14449 | 9 | 27 slot adds (evidence/SLOT_TABLE_CHANGES_1.tsv); R-NFB12-2 and R-NFB12-3 |
| shape2 | 1 (0x00762E10 self respell) | 1 (0x007624E0, T3 nf303) | F-NFB11-2 | 1 | none |
| binders303 | 2 (0x006C0FD0, 0x00892E30) | 0 | D-NFB11-2, T3 nf303 (T3_PULL: 0x00512210 / 0x00512260) | 2 | none |
| fillnav1 | 12 (4 fill chains) | 7 fill rows (evidence/TRIAGE.tsv) | PRIORITY def61, F60-4 | 11 | DEBT D-NFB12-1 (0x00B97A80 stand-in) |
| nfb9b | 4 (0x006F9BE0, 0x006FD330, 0x006FD400, 0x00AF2160) | 0 | PRIORITY nfb9b | 1 | 1 slot add (evidence/SLOT_TABLE_CHANGES_1.tsv) |
| pkdtor | 7 (0x00C2CC60 + 6 thin rows of B's 0x00C2CBD0 TU) | 3 (0x00C2C6E0, 0x00C2C6B0, 0x00C38550) | acctB_b12b16, NAME_FIXES_QUEUE 14452-14460 | 12 | CATALOG_CHANGES: /EHsc on 5 thin rows; 2 adds (??1CEventScript, ??1CEventContainer); 7 DESCRIPTIVE_NAMES lines; 2 HEADER_REQUESTS (libpk) |

EXPECTED_MOVES_ALL.tsv lists all 45 moves: sort829, vlong, cam, shape2, binders303, fillnav1, nfb9b and pkdtor. nfb9b was reverted by the lander (post pk: 0x006FD400 gained a NEQ ??_GCManager copy); its move 0x006FD040 stands only once nfb9b relands.

## Not done
- F-NFB11-4 (0x00C36340) and F-NFB11-5 (0x00AD3720 binders): both need class or element-type identification. See binders303/README.md.
- The cam follow-ups: the stand-in binders 0x00698D10 / 0x00699970 / 0x00698F50 / 0x0056BE00, and the 0x0069E6E0 self (??_GCTrack).
- def58it: triaged only (runs/DEF58IT_TRIAGE.tsv). Nothing is ported: the 11 iterator selves have no call sites, and the 2 distance selves have no PDB spelling.
