# runs/te (DEF57): two new rows, the unreferenced container-destructor stubs of CTCInventory's members (PRIORITY def57 map unit)

New rows (R56-2 new-row recipe, as `landing_beh25_n838580`): no HEAD source, no orig/, no land_check `pre` (its stale stage needs orig/;
evidence/land_check_*.txt show the expected stop). Land with `session_kit/batch_template.sh` (rows.tsv, payload.json, SELF_SYMBOLS.tsv,
TABLE_CHANGES.tsv) after appending MANIFEST_ROW.tsv to rebuild/manifest/functions.tsv (insert in place, never re-sort). The oracle is cut from
Fable.exe at land (5 bytes each; not in this run).

| row | leaf | retail | form |
|---|---|---|---|
| 0x00593EE9 (new) | `??1?$map@JPAVCComponent@NUISystem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@4@@std@@QAE@XZ` | `jmp 0x00593AC7` (~_Rb_tree, landed DEF56 ta); follows the map's ctor 0x00593ED0 | the landed 0x004DF885 form (pointer destructor call; tree dtor declared only) |
| 0x00593A08 (new) | `??1?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE@XZ` | `jmp 0x005931F5` (~_List_base, run tc) | the landed 0x004DF54F form (explicit instantiation; `FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE`) |

Names: both spellings are in FableWin.pdb (0x0211D457, 0x0214C677), one PDB set (owner 2026-11-30: used as proven, no descriptive line).
Unreferenced in retail (no binder, so no table lines; TABLE_CHANGES.tsv is header only).

## Gates (evidence/)
- Grades in a sandbox FABLE_ROOT (`$A/sbx`: the worktree with MANIFEST_ROW.tsv appended to functions.tsv; no tool changed) with the exe oracle:
  non-strict and strict RELOCATION_MATCH PASS both (GRADE_new_*.txt). Warning left on 0x00593A08: RELOC_NAME, the 0x005931F5 catalog label
  `std::list<T_005931f5>::~list`, which run tc's relabel.tsv fixes.
- relsym (RELSYM.txt): 2 UNDEF against HEAD tables; with run tc's selves and add lines (RELSYM_after_tc.txt): 0 problems.
- objcheck9 (ruling 9): HEAD 1 bad (0x00593A08's `~_List_base` target is bound only by run tc); after tc 0 bad (OBJCHECK9_after_tc.txt).
- pk_all: 0x00593EE9 2 NOADDR (the object's `??_G` of the map and the helper, as 0x004DF885's object), no NEQ; 0x00593A08 none.
- Object-level gate (CENSUS_te.txt, with run tc's CEditBox census runs/tc/evidence/CENSUS_tc.txt for the ~list spelling; 265 landed sources naming CComponent* on the shared containers or the map model; 0 CLFAIL): no landed
  object defines the ~map, its `??_G`, or the ~list spelling; the `~_Rb_tree` only its own row 0x00593AC7. After tc lands, tc's 0x00589C55
  object emits both COMDATs: symeq-identical to these rows (SYMEQ_te.txt).
- vtgate2 / vtmi: OK (no tables). Tests: new behaviour tests, pass patterns `00593ee9_TEST PASS` / `00593a08_TEST PASS` (the default
  `<addr>_TEST PASS`; land_check does not copy patterns into the catalog, so the catalog entry needs them).
- Witness stage: not run. The new rows have no catalog entry, and they bind nothing (unreferenced in retail, no table lines). Their two
  relocation pairs are covered by run tc: 0x00593EE9 -> 0x00593AC7 by tc's `~_Rb_tree` add line (also DEF56 ta's landed self), and
  0x00593A08 -> 0x005931F5 by tc's `~_List_base` add line and self.
- Order of checks: relsym, pk, objcheck9 and symeq ran on the objects built before a comment-only edit (the `// Name:` lines); both grades
  were rerun after it (GRADE_new_*.txt, same verdicts).
- UNMATCHED_ROWS.tsv: none of the addresses this run touches or names (UNMATCHED_CHECK.txt).
- Tracker: not simulated (the kit's trkrun maps rows onto landed paths). Expected: two new landed addresses reading agree_pdb (FableWin
  spelling, as 0x004DF885), no move of an existing address.

## To land
After run tc (0x00593A08's jump target spelling is tc's add line). 0x00593EE9 alone could land before tc.
