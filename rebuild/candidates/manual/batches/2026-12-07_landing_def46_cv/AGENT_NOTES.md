# Agent DEF46 (2026-12-07): the def lane after DEF45 (worktree wt_DEF46)

## Status
Three runs in `runs/`, land_scripted format, **6 rows**:

| run | rows | what | state |
|---|---|---|---|
| cv | 3 | R45-1 carriers 0x00A96DA0, 0x00ADD020 and 0x00AD9F10: retail's /Os pick-any copies of map<unsigned long,long>'s `_M_erase` / `clear` / `~_Rb_tree`, through one new add-only opt-in in stlport/fable_map.h | READY |
| cw | 1 | The fourth carrier, 0x00AD94F0: the same fix written in the row, which keeps its row-local STL model | READY pending R46-1 |
| sd | 2 | DEF45's held run, re-gated unchanged: ~CTCInventoryStats 0x005CD2FE and ~_Rb_tree 0x004518E1, with nf303 line 709 and nf334 line 2454 in T3_PULL | READY after cv + cw (R45-2 / R45-4 carried) |

Gates:
- Stock land_check pre on all three stops only at the DEF46 claim line; lcrest (the rest of pre) PASSes.
- Every row is RELOCATION_MATCH PASS non-strict.
- Strict headers + strict leaf:
  - PASS: 0x00A96DA0, 0x00ADD020 and both sd rows.
  - Narrow: 0x00AD9F10 and 0x00AD94F0. Their strict verdict and WARN lines are identical to HEAD's (HEADER_POLICY, row-local models), so
    they fail in no new way.

## Landing order
1. **cv**: header stlport/fable_map.h + 3 rows; no table change, no T3, no tracker move.
2. **cw**: 1 row, independent of cv; ruling R46-1.
3. **sd**:
   - pull the two T3 lines in `runs/sd/T3_PULL.tsv` (no header line; present once each, lines 709 / 2454 at wt_DEF46);
   - run pre, TABLE_CHANGES (3 deletes, 1 add) and relabel;
   - re-run stock vtmi on 0x005CD2FE's object after the tables.

   Without cw, sd still lands after cv, and 0x00AD94F0 takes one R42-2 NEQ copy.

Net moves (`runs/EXPECTED_MOVES_ALL.tsv`; `trkrun.sh all cv cw sd`, runs/TRACKER_MOVES_ALL.txt):
- 0x005C00A0 split_fixable -> agree_pdb;
- 0x01254ADC split_unknown -> split_fixable.

cv + cw alone move nothing.

## Scope 1: R45-1 (the CVertexGroupBlock-family TUs)
- **Cause.** The four objects are /O2 TUs. VC7.1 emits pick-any COMDATs of every referenced tree member even where it expands them
  inline. Retail kept the size-optimised bodies:
  - `_M_erase` 0x004507A1: 45 bytes (/O2 51);
  - `clear` 0x00451046: 41 bytes (/O2 51);
  - `~_Rb_tree` 0x004518E1: 23 bytes (the /O2 copy expands clear: 66).
- **Fix.** New opt-in `FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER` at the end of stlport/fable_map.h. It holds three explicit specializations
  (the header's own bodies) under `optimize("s")`, then `optimize("", on)`. This is the EXTRA_RULES 2026-11-20 / 2026-11-25 size-pragma
  scaffolding, as in `..._ULONG_ULONG_SIZE_OWNER_PASS26` and `..._GROUP_MEMBER_TREE_CLEAR_SIZE_OWNER`.
  - Explicit specializations take the optimize mode at their definition point; plain template instances take the end-of-TU mode (NF207).
  - The `/O2` callers still expand clear inline, and the leaves are unchanged.
  - The owner rows (0x004507A1, 0x00451046, 0x004518E1) all set `optimize("s",on)`.
- **0x00AD94F0** never includes fable_map.h: it has its own row-local `namespace std` model. It carries the same three specializations on
  the local model's text, as its own run cw (R46-1). The full port was tried once (216 instructions against 186) and is HELD.
- **Results:**
  - pk NEQ 2->0, 2->0, 8->6, 4->2. The remaining NEQ copies are untouched.
  - With sd's respell simulated, `~_Rb_tree` is EQ at 0x004518E1 in all four objects.
  - R41-1 census (221 candidate rows, VC7.1): every landed definer of the `~_Rb_tree` spelling is symeq-identical to sd's leaf (0x00A90AE0
    already was).
  - R52-1: link.exe over cv + sd objects, both orders, 0 LNK2005. COMDAT selection is Any as at HEAD.
- **Census method** (recipe): candidates are the landed sources whose `clang -E` text names `map<unsigned long,long>` or its tree, with the
  `FABLE_STATIC_ASSERT` lines dropped. fable_map.h's `sizeof(std::map<unsigned long,long>)` assert otherwise matches 5,563 files. Add the
  row-local models by raw grep. A clang -O0 emission filter is **not** a superset of VC7.1's emissions: it missed 0x00A96DA0's internal
  scaffolding helper, so do not use it.

## Scope 2: 0x005BF77D (CDefPointer release form)
No PDB evidence supports a release without the null store (`held/005bf77d/PDB_EVIDENCE.txt`):
- **Retail decides it.** Its own out-of-line copies (0x0044B930, 0x005ED330, 27 bytes) are the HEAD null-store body to the byte.
- **Ego_r sizes are indicative only.** Ego_r.pdb has two out-of-line `~CDefPointer` bodies, 24 and 29 bytes, consistent with a null store,
  but its compiler and STL are not shown to be retail's (Dinkumware layouts).
- **Names give no body form.** FableWin has 249 dtor / 249 Release.

DEF45's CDefPointer.h HEADER_REQUESTS line is withdrawn. The gap is the row's source shape.

## Scope 3: R45-3 (0x005F9BB2)
Evidence: `held/005f9bb2/R45-3_EVIDENCE.txt`; proposal: RULINGS_NEEDED R46-2.
- The address is CVectorMap<long,EHeroAbility>::operator=:
  - its only retail caller is CTCInventoryAbilities::Copy, on AbilityButtons;
  - its body is vector<pair<long,EHeroAbility>>::operator= plus the Dirty byte.
- `??4CTavernTableDef@@` (Ego_r + FableWin name of a different function) is a shape-propagated self shared by three addresses. No fold is
  shown.

## Scope 4
Not attempted (context). HELD.tsv lists every open item with DEF45's next steps.

## Header-set check
- **stlport/fable_map.h:** the only header changed. It is the def lane's (BRIEF_BEH53: "stlport/ and fable_algorithm.h are the def lane's"),
  and the change is add-only inside a new `#ifdef` (BRIEF_DEF37).
  - hdrcheck2: default=same and every existing macro =same.
  - Includer compare: 8,879 transitive includers, 0 DIFF apart from F46-2's blank lines.
  - No static assert moved: the block sits at the end of the file.
- **engine/CVertexGroupBlockOptimiser.h:** an overlay probe only (x/p1), never in a run. It is not in BEH53's set.

## Process disclosures
- **git:** none. The no-op shim (`shim/git`) was on PATH only inside trkrun.sh (naming_status). land_check ran without it.
- **Writes:** only under $A.
- **LANDING_IN_PROGRESS polling:**
  - Polled before each call: every cl compile (cl1.sh, also inside carr.sh / vt-style probes), each pk_all in carr.sh and the CARRIERS_PK
    loop, hdrcheck2, the link tests (lnk.sh), census2 (per row), both stock vtmi runs, and land_check / lcrest (lcall.sh, before each).
  - Polled once at the start only: grade_run2.sh (its four vland passes follow without a re-check) and gates.sh (its per-row relsym / pk_all).
  - Not polled (read-only): clang -E / -c, llvm-nm / objdump / llvm-readobj, symeq, the retail xref scan, the tracker (naming_status).
  - No poll had to wait.
- **Processes:** no pkill, no background job. Every command ran in the foreground; none is running.
- **Patched gate:** none. Stock vtmi.py on the tracker sandbox with cv + sd's after-tables gives GATE2 OK.
- **Evidence:** address + mnemonic only, no byte columns.
- **Disk:** lvw_* grade dirs, land_check work dirs, census objects and tracker sandboxes deleted; the workspace is 5.8 MB. Probe sources kept under held/ (00ad94f0/port_attempt1.cpp, 005bf77d/cdp_probes/).
