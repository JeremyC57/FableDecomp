# Naming follow-on g04: full `// Leaf:` lines for 12 rows that strict leaf refused (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 4d4879c0a4. Source: the 15 LEAF_MISMATCH witnesses the coordinator listed (0x0057CB7E and the 14 of
`batches/2026-12-14_landing_c33n_fix1/logs/grades0.txt`).

- **3 of the 15 already pass strict leaf at this HEAD** and are not touched: 0x00557080, 0x00A74E50, 0x00A826D0.
- **12 rows** (`ROWS.tsv`): the `// Leaf:` line was a bare name, a prefix, or absent. It is now the full symbol the row's object defines
  (the grader's own measurement, the last `self_symbols.tsv` line of the address). Comment lines only: `pk_all` output of every new
  object is identical to HEAD's object. `tools/mk_g04.py` makes every edit.

## The spelling question (not solved by a Leaf line)
For 8 rows the compiled symbol is the PDB spelling or compiler-generated: 7 are in Ego_r and FableWin exactly (0x0057CB7E, 0x005022F0,
0x005B5BE6, 0x005C39F0, 0x0064F885, 0x00891FA0, 0x00BDC450) and 0x009E9900 is an STL `__copy` instance. For 4 rows the object defines
a symbol that is **not** the PDB spelling, so the Leaf line is now true but the name is still wrong; each needs its source respelt:

| Row | Compiled symbol (now on the Leaf line) | PDB spelling |
|---|---|---|
| 0x0048CB50 | `??$GetPBestLeafThing@...@J@std@@...@CThingSearchToolsMethods@@QAE_N...` | Ego_r / FableWin: predicate over `W4ETCInterfaceType@@`, class `CThingSearchTools`, `QBE` (tracker: split_fixable) |
| 0x008E7040 | `?IsAbilityValid@CMeleeCombatAbilityDef@@QAE_NPAVCThingCreatureBase@@@Z` | `?IsAbilityValid@CMeleeCombatAbilityDef@@QBE_NABVCThing@@@Z` |
| 0x005192B0 | `??1CRetailTree_erase005149b0@@QAE@XZ` | a stand-in class name; no PDB spelling looked up |
| 0x007E5920 | `?CTCBetting_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | a stand-in free function for a deleting destructor |

## Gates (`land_check.sh` on a clean worktree; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict leaf; strict headers for 3 rows, HEAD's own header verdict for 9 (`HDR_AS_HEAD.txt`: the same body is refused by strict headers at HEAD) | 12 / 12 MATCH or RELOCATION_MATCH with test PASS (at HEAD all 12 read LEAF_MISMATCH under strict leaf) |
| pk_all `--leaf` | 10 EQ, 80 NOADDR, 10 NEQ: the 10 NEQ lines are exactly those of HEAD's objects (`PK_HEAD_NEQ.tsv`), existing pick-any debt of these rows, not a change |
| Real VC7.1 link, 12 objects | rc 0, 0 LNK2005 / LNK1169 |
| Tracker | 0 moves, no address gains a spelling (the self symbols were measured already) |
| Tables | none: no TABLE_CHANGES, SELF_SYMBOLS, RELABEL, DESCRIPTIVE or LABELS line. No catalog flag differs from a `// Flags:` line |

`land_naming33.sh` stops on pk NEQ, so it cannot take this group unchanged (the 10 NEQ are HEAD's); `land_check.sh` compares them with HEAD's.
