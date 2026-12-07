# runs/rd (DEF26, BRIEF_DEF26 scope 3): 0x00556540 CanAcceptChanges and the 0x013B8AC4 static PRedefinerList across all its emitters

Worktree HEAD c7b0be0b03. Six rows, one unit. Header: engine/NUISystem_CRedefinerList.h (NUISystem headers: DEF set; not in BEH31's), add-only
opt-in FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST (HEADERS/ + .diff): `static bool __fastcall IsRedefinerListActive();` (Ego_r + FableWin,
public static) and `protected: static CRedefinerList* PRedefinerList;` (Ego_d carved name set only: one PDB set, used as proven, tracker
`pdb_sets` notes it), then `public:` restored. Static members only: no layout change (size assert already pinned at 30). hdrcheck2: default=same and every pre-existing macro =same;
the new macro itself shows DIFF (expected: it is the opt-in). Strict leaf: evidence/LEAF_DEFINED.txt (llvm-nm: each object defines its
`// Leaf:` symbol, incl. the three rows whose strict grade stops at HEADER_POLICY).

| row | kind | old self | new self |
|---|---|---|---|
| 0x00556540 | port | `?CanAcceptChanges@@YA_NXZ` (global over made-up `Obj* g_obj`) | `?CanAcceptChanges@CRedefinerList@NUISystem@@SI_NXZ` |
| 0x00556520 | port | `?IsRedefinerListActive@@YADXZ` (global over made-up `RedefinerMgr* g_redefinerMgr`) | `?IsRedefinerListActive@CRedefinerList@NUISystem@@SI_NXZ` |
| 0x00556470 Cancel | R522-7 (name + access) | unchanged self; Leaf `?Cancel@` completed | `?Cancel@CRedefinerList@NUISystem@@SIXXZ` |
| 0x00557360 ??_G | R522-7 | unchanged; Leaf `??_GCRedefinerList` completed | `??_GCRedefinerList@NUISystem@@UAEPAXI@Z` |
| 0x005565C0 ResetKeysToDefaults | R522-7 | unchanged | `?ResetKeysToDefaults@CRedefinerList@NUISystem@@SIX_N@Z` |
| 0x005566A0 Initialise | R522-7 | unchanged; Leaf line added | `?Initialise@CRedefinerList@NUISystem@@UAEXXZ` |

- R522-7 rows: in each row-local CRedefinerList model the static `s_pActiveList` (public, made-up) is renamed `PRedefinerList` and made
  protected (Ego_d `1`), the surrounding access restored (`public:`); comments respelt. Nothing else changes (HEAD's grade: strict
  HEADER_POLICY for 0x00556470 / 0x005565C0 / 0x005566A0 as at HEAD, non-strict RELOCATION_MATCH PASS; 0x00557360 strict RELOCATION_MATCH
  now that its Leaf is complete). Census: no other landed source spells s_pActiveList / g_redefinerMgr / g_obj for 0x013B8AC4.
- Tests: HEAD's six standalone tests unchanged (each prints its registered PassPattern: OK_0x00556540, OK_0x00556520, `<addr>_TEST PASS`).
- relabel.tsv: 0x00556540 / 0x00556520 build_candidates Module `_global` -> NUISystem::CRedefinerList; 0x00557360 name
  `scalar_deleting_destructor'` -> `scalar deleting destructor' (the STANDIN_LEAF warning; standin_leaf.standin() returns None after it:
  evidence/STANDIN_after_relabel.txt).
- pk (non-strict objects, since three strict grades stop at HEADER_POLICY): 0 NEQ x5; 0x005566A0 3 NEQ = HEAD's 3 (none gained). relsym 0
  problems (PRedefinerList is a PDB spelling). vtgate2: 0x00557360's three MI `??_7` (row-local made-up bases, HEAD debt) are unchanged from
  HEAD (evidence/VTGATE2_00557360_{head,new}.txt identical; checked by hand: the rename touches no slot).
- TABLE_CHANGES: delete the three made-up 0x013B8AC4 lines (g_obj / g_redefinerMgr / s_pActiveList), add
  `?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A 013b8ac4` witnessed by 0x00556540. No other derived line (every other external
  is already bound).
