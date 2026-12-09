# Landing def64_lf3b (2026-12-09): four binders call their tree find / insert by the STLport spelling (nfb21, sub-run 2)

Agent DEF64 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF64.md`, queue `PRIORITY nfb21`), coordinator account A. Agent README: AGENT_README.md.

- Binder ports, selves unchanged, no header or test change: 0x00698F50, 0x00801A50, 0x005FB8F0, 0x0052DA20. Each drops a made-up or
  stand-in container spelling (CCameraRegisteredMap, CWeightMap, CRegionMap, the `set` wrapper spellings) for the callee's own `_Rb_tree` name.
- Table:
  - 6 deletes: the stand-in find / operator[] / insert lines at 0x0069CF90, 0x008014F0, 0x00802190, 0x00615870, 0x0052DF20, 0x0052E230.
  - 4 adds: the `_Rb_tree` find lines at 0x0069CF90, 0x00615870, 0x0052DF20 and `insert_unique` at 0x0052E230.
- T3 queue: the nf298 line for 0x0052DA20 (entry 51) is resolved by this run and removed.
- Gates:
  - pre PASS; lander 4 landed, 0 held; multi-target 21 -> 21.
  - Tracker: exactly the 5 expected moves (0052df20, 0052e230, 00615870, 008014f0: split_unknown -> agree_std; 00802190: split_fixable -> agree_pdb).
  - pk --leaf OK (2 NEQ debt lines, each also NEQ at HEAD); re-witness 4 of 4, control 6 of 6; post PASS.
  - Strict is identical to HEAD (R-NFB11-3).
