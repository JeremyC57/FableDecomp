# runs/cc (DEF59): two new rows, the unreferenced ~map stubs of CTCIdleScheduler's two maps (PRIORITY def59: 0x004DFAC0, plus its twin 0x004DFAA2)

New rows (the R56-2 new-row recipe, as DEF57 te 0x00593EE9):
- There is no HEAD source, no orig/, and no head/.
- Land with `session_kit/batch_template.sh` (rows.tsv, payload.json, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv), after appending
  MANIFEST_ROW.tsv to rebuild/manifest/functions.tsv (insert in place, never re-sort).
- The oracle is cut from Fable.exe at land (5 bytes each).
- Both addresses are `MISSING` in function_partition/UNREFERENCED_INCOMPLETE_00.tsv, and manifest-gaps.tsv lists them as the 5-byte gaps
  after 0x004DFA89 / 0x004DFAA7.

| row | leaf | retail | form |
|---|---|---|---|
| 0x004DFAA2 (new) | `??1?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAE@XZ` | `jmp 0x004DD52B` (run cb's `<EIdle,long>` ~_Rb_tree); follows the map ctor 0x004DFA89 | the landed 0x004DF885 / 0x00593EE9 form (pointer destructor call; TREE_DTOR_DECL_ONLY) |
| 0x004DFAC0 (new) | `??1?$map@W4EIdleStateGroup@@PAVCAIStateGroupBase@@U?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@4@@std@@QAE@XZ` | `jmp 0x004DD56C` (run cb's `<EIdle,CAI*>` ~_Rb_tree); follows the map ctor 0x004DFAA7 | same |

**Names.** Both decorated spellings appear verbatim in FableWin.pdb publics (offsets 8400616 / 8401652; S_GPROC32 at symbols 713212 /
714904). That is one PDB set, used as proven, so there is no descriptive line. The maps are CTCIdleScheduler::IdleStatesWeight /
CIdleSchedulerDef::Period (`<EIdle,long>`) and CTCIdleScheduler::IdleStates (`<EIdle,CAI*>`), from Ego_r.pdb.

**Unreferenced in retail.** There is no binder, so TABLE_CHANGES.tsv is header only and relabel.tsv is empty (the MANIFEST_ROW lines carry the labels).

## Gates (evidence/)
- **Grades** (GRADE_new_*): non-strict and strict both RELOCATION_MATCH PASS, run in a sandbox FABLE_ROOT (`$A/sbx`: symlinks to the
  worktree, functions.tsv copied with MANIFEST_ROW.tsv appended; no tool changed; now deleted) with the exe oracle. A find -newer over the
  worktree and /home/user/FableDecomp (excluding .git) listed no file: nothing was written through the symlinks.
  - Warnings left: RELOC_NAME on the two tree destructor targets, whose catalog labels `StdList_Dtor_004dd52b` / `_004dd56c` are fixed by
    run cb's relabel.tsv.
- **relsym** (RELSYM.txt): 2 UNDEF against HEAD tables, the two `~_Rb_tree` spellings. These are run cb's selves and add lines, so **cc
  lands after cb**.
- **pk_all** (pk_after_*.tsv): NOADDR only (the object's `??_G` of the map and the helper, as in 0x004DF885 / 0x00593EE9); no NEQ.
- **Object-level gate** (CENSUS_cd_cc.txt, the same 182 landed sources as cb's census, 0 CLFAIL):
  - Only the landed 0x004E3F21 object defines `~map<EIdle,long>`, and it is EQ at 0x004DFAA2 (PK_AFTER_004e3f21_census.tsv).
  - No landed object defines `~map<EIdle,CAI*>`.
  - After cb, cb's 0x004E1537 object emits both COMDATs, EQ at 0x004DFAC0 / 0x004DFAA2 (PK_AFTER_cb_cc_cd_004e1537.tsv: 4 EQ, 0 NEQ).
- **Tests**: new behaviour tests, pass patterns `004dfaa2_TEST PASS` / `004dfac0_TEST PASS` (the 0x00593EE9 model test; the catalog entry
  needs the patterns).
- **Witness stage**: not run. The rows bind nothing, and their two relocation pairs are covered by run cb (the tree destructor selves and
  add lines).
- **UNMATCHED_ROWS.tsv**: neither address is there.
- **Tracker**: not simulated (new rows). Expected: two new landed addresses reading agree_pdb (EXPECTED_MOVES.tsv).

## Checked against the main checkout (read-only)
- Main's functions.tsv still lacks 0x004DFAA2 and 0x004DFAC0.
- No landed source in main names the two maps beyond the worktree's set.
- Module strings: MANIFEST_ROW / rows.tsv / payload use the catalog spacing of the landed 0x004DA468 row, the same strings as runs cb / cd
  relabel.tsv. The grades ran with a no-space spelling of the same module; that is a label only, and the bytes and leaf are unchanged.

## To land
After run cb.
