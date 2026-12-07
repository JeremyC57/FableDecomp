# Agent DEF47 (2026-12-07): the def lane after DEF46 (worktree wt_DEF47)

## Status
Six runs in `runs/`, land_scripted format, **12 rows**:

| run | rows | what | state |
|---|---|---|---|
| ab | 2 | R46-2: 0x005F9BB2 respelt to `CVectorMap<long,EHeroAbility>::operator=` (implicit, engine/CVectorMap.h); CTCInventoryAbilities::Copy 0x005F3DC6 full port (retires the last stale `?Copy@CTCInventoryBase@@` line at 0x005BFB96) | READY (R47-1 is a confirmation only) |
| mc | 1 | R41-1 carrier 0x00A96E40: its /O2 pick-any `_Rb_tree_base` ctor copy kept under optimize("s") (row-local, the R46-1 form) | READY pending R47-2 (T3 line 816 names the row) |
| mp | 3 | the map<unsigned long,long> ctor chain: 0x004533C5 map() (FableWin), 0x004518B7 `_Rb_tree(less, alloc)`, 0x0045106F `_Rb_tree_base(alloc)` (template structure), all from made-up / placeholder selves | READY after mc; R47-3 (T3 re-key), R47-4 (split_pdb_multi) |
| ct | 2 | R45-4: CTCInventoryStats ctor 0x005CD2A6 and Alloc 0x004D2FDC, full ports; new add-only opt-in `FABLE_RETAIL_CTCINVENTORYSTATS_CTOR` | READY after mp |
| rl | 2 | relabel of the manifest placeholders 0x005CE0E6 / 0x005D1F0C (vfunc_86 / vfunc_89 -> ConstructPersonalityList / PC), sources unchanged | READY |
| tr | 2 | the made-up selves of the tree owners 0x004507A1 (_M_erase) / 0x00451046 (clear), respelt to the STLport spellings already bound there | READY (T3 flatten2 line pulled) |

Every row: RELOCATION_MATCH PASS non-strict and **strict headers + strict leaf**, except the carrier 0x00A96E40, whose strict verdict line is
identical to HEAD's (LEAF_MISMATCH on its prefix leaf: narrow, fails in no new way). Stock land_check pre on all four stops only at the
missing DEF47 claim line; lcrest (the rest of pre) PASSes (ab with REL=nf374, mc / mp with REL=nf303, tr with REL=flatten2 simulating the T3
pulls; ct and rl without REL).

## Landing order
1. **ab** (independent): pull T3 nf374 lines 0x005F9BB2 / 0x005F9074 (`runs/ab/T3_PULL.tsv`), TABLE_CHANGES (5 deletes, 3 adds), relabel.
2. **mc**: pull T3 nf303 0x00A96E40 (repo line 816) for the land and restore it unchanged (`T3_REKEY_old.tsv` = `T3_REKEY_new.tsv`; R47-2).
3. **mp**: re-key T3 nf303 line 682 (`T3_REKEY_old.tsv` -> `T3_REKEY_new.tsv`, onto 0x00454629; R47-3); TABLE_CHANGES (1 delete, 2 adds); relabel.
4. **ct**: header engine/CTCInventoryStats.h (`runs/ct/HEADERS/`), TABLE_CHANGES (3 deletes, 2 adds); re-run stock vtmi on 0x005CD2A6's object
   after the tables.
5. **rl** (independent): relabel only.
6. **tr** (independent): pull T3 flatten2 line 1454 (`T3_PULL.tsv`; one line per cluster member, this one resolved); TABLE_CHANGES (2 deletes); relabel.

Net moves (`runs/EXPECTED_MOVES_ALL.tsv`; `trkrun.sh all ab mc mp ct rl tr`, runs/TRACKER_MOVES_ALL.txt): 12 moves, 11 to agree_pdb / agree_std:
- ab: 0x005BFB96, 0x005F9074, 0x005F9BB2, 0x005FA1BA, 0x0066E7A6 split_fixable -> agree_pdb.
- mp: 0x0045106F split_unknown -> agree_std; 0x004518B7 standin -> agree_std; 0x004533C5 split_fixable -> split_pdb_multi (R47-4).
- ct: 0x004D2FDC split_fixable -> agree_pdb; 0x005CD2A6 agree_unverified -> agree_pdb; 0x01254ADC split_fixable -> agree_pdb (ends the split).
- tr: 0x00451046 split_unknown -> agree_std. rl, mc: none.

All six together: the witness stage reproduces 32 of 32 table lines with 0 missing pairs
(runs/WITNESS_control_all_runs.txt). The 5 derived slot lines are not added (runs/WITNESS_derived_slot_lines_not_added.tsv): ct's `??_E` -> 005d88fa
waits on nf334, and the rest come from rl's unchanged objects. Symbols bound to 2+ targets: 1,168 before and after (runs/MULTI_TARGET_COUNT.txt).

## Scope 1: R46-2 (runs/ab)
- **The ruled spelling is in a PDB name set.** FableWin.pdb 0x01EB6AD2, `debug\tc_inventory_abilities.obj` (fablewin_pdb_names.tsv line 40645;
  fablewin_obj_functions.tsv). Ego_r and Ego_d carved do not have it. Under the owner's one-PDB rule (2026-11-30) it is used as proven with
  **no** descriptive_names line (R47-1). DESCRIPTIVE_NAMES.tsv is header-only; the line R46-2 asked for is in DESCRIPTIVE_NAMES_IF_RULED.tsv.
  DEF46's search missed it (likely the `$` in the mangled name).
- **0x005F9BB2:** the shared CVectorMap's implicit operator= under optimize("s") is retail's 27 bytes exactly (no ASSIGN opt-in).
  The unnamed-namespace use is the 0x004F914A form.
- **0x005F3DC6:** matched on the first compile with the ctor 0x005F3BCF's define set plus 0x005CDC1C's base / screen Copy set.
- R41-1 census: 117 landed sources naming the header or this CVectorMap; none defines or references the spelling. Both objects gain a NOADDR
  `??4?$CArray@U?$pair@JW4EHeroAbility@@..` pick-any (inlined in retail).
- `??4CTavernTableDef@@` stays on 0x00485125 / 0x004853BD (HELD; brief).

## Scope 2: the ctor 0x005CD2A6 (runs/mc, mp, ct)
- **The chain had to move together.** map() 0x004533C5 calls the tree ctor 0x004518B7, which calls the base ctor 0x0045106F. All three had
  made-up or placeholder selves. Respelling map() alone would have bound a second spelling at 0x004518B7.
  Retail E8 scan (runs/mp/evidence/CALLERS.txt): each has a single caller up the chain.
- **R41-1:** DEF46's 221-row map<unsigned long,long> census list plus 12 rows landed since. The only other definer of any of the three
  spellings is 0x00A96E40, whose /O2 base-ctor copy would read NEQ at 0x0045106F. runs/mc fixes it, the same way cw was fixed.
- **The four binders of 0x004533C5:**
  - runs/ct deletes `??0CCreatureKillMap@@` (witness 005cd2a6).
  - Three remain (NAME_FIXES):
    - `??0CMember_004533c5@@` (witness 00454629);
    - `??0CMember_004533c5Member@@` (witness 00453888);
    - `??0CSpecialEffectsStringMap@@QAE@XZ` (witness 0045c8d3), a FableWin.pdb name, but of 0x00453888. That address is
      `push esi ; mov esi,ecx ; call map() ; mov eax,esi ; pop esi ; ret`, followed at 0x00453894 by `jmp ~_Rb_tree`: the struct's wrapper
      ctor / dtor.
  - Hence split_pdb_multi (R47-4) and the T3 re-key rather than a retire (R47-3).
- **ct:**
  - The ctor's PDB self is the `CThing&` form (`@AAVCThing@@`); the landed self was the made-up pointer form, bound by the generated Alloc
    0x004D2FDC. Porting Alloc in the same run removes that binder; its PDB self `?Alloc@CTCInventoryStats@@SI..` was already bound by
    RegisterTCs.
  - vtmi (stock) GATE2 OK on the after tables, ??_G bytes EQ.
  - The derived slot line `??_E -> 005d88fa` is not added (nf334).

## Scope 3 (runs/rl, runs/tr)
- 0x005CE0E6 / 0x005D1F0C: the landed leaves already are the PDB spellings; a relabel in a graded run (rl) is all they need.
- 0x004507A1 / 0x00451046: plain explicit instantiations under optimize("s"). Both spellings were already bound at these addresses, so
  pk already compared every landed copy there, and cv had made them EQ. The clear row's own flatten2 line retires (one line per cluster member). _M_erase keeps two made-up binders (NAME_FIXES) and does not move.
- nf334 (0x005D88FA): not attempted (context). The evidence so far is in HELD.tsv.

## Not attempted
See HELD.tsv.

## Header-set check
- **engine/CTCInventoryStats.h:** the only header changed, add-only in a new `#ifdef` at the end of the class's opt-ins.
  - Not in BRIEF_BEH54's set. That set is BEH53's plus CThing.h, CClassFactory.h and CQuestManager.h; the BEH lane owns the CAIStateGroup*,
    NCreatureMode*, CTCCreatureModeManager*, NScript*, CScript* and CThing* families. DEF45 / DEF46 used this header for the sv rows.
  - hdrcheck2: default=same and every existing macro =same; 74 of 74 landed includers preprocess the same.
  - The static assert is the pinned `FABLE_STATIC_ASSERT_AT(67, ..)`.
- No other header changed.

## Recipe notes
- **Implicit members on shared headers:** an unnamed-namespace use under optimize("s") emits the out-of-line COMDAT (0x004F914A form). It
  gave CVectorMap's operator= at once.
- **STLport tree constructors:** emit them by explicit instantiation of the member constructor (`template _Rb_tree_base<..>::_Rb_tree_base(const
  A&);`) under optimize("s"). The /Os TU then calls the base out of line as retail does. map() needs FABLE_RETAIL_STLP_MAP +
  FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE (0x004DF86C).
- **Name search:** grep the PDB name sets with `grep -F` or `-h` and a quoted pattern. A `$` in a mangled name silently breaks a regex search
  (R47-1).
- **Witness stage:** witness501s.py hard-codes R=/home/user/FableDecomp. I ran it through a copy whose only change is the root
  (gen/witness501s_sim.py), on the trkrun sandbox. trkrun.sh now also places run HEADERS into the sandbox. Evidence only (F47-2).

## Process disclosures
- **git:** none. The no-op shim was on PATH only inside trkrun.sh (naming_status). land_check ran without it.
- **Writes:** only under $A.
- **LANDING_IN_PROGRESS polling:**
  - Polled before each cl compile (cl1.sh), grade_run2 (once at start), gates.sh, lnk.sh, hdrcheck2, wit.sh, census2 (per row), mkrun and
    land_check / lcrest (per run).
  - Not polled:
    - the pk_all `--addrs` simulation loops (pk_all reads objects and the exe only, no compile);
    - the first vtmi attempt (it failed at once for a missing env var), and the vtmi rerun on the sandbox;
    - the clang -E includer compare and the read-only scans.
  - No poll had to wait.
- **Processes:** one probe used relative paths and made cl.exe spin (cl1.sh cds into the worktree). I killed my own PIDs by number (cl.exe
  23560, its cl1.sh 23544, then the queued cl1.sh 24722 / python 24736); its background task then ended. No pkill. No background job is
  running.
- **Patched gate:** none. witness501s_sim.py is a simulation (F47-2). Stock vtmi.py ran on the sandbox.
- **Evidence:** address + mnemonic only, no byte columns.

## Final checks (after the advisor review)
- **Census gap closed:** every table witness whose bound symbol contains `pair@$$CBKJ@std@@` is among the 233 rows compiled for R41-1
  (runs/mp/evidence/CENSUS_raw.txt). That is 20 witnesses.
- **R52-1:** one VC7.1 link over 12 objects, in both orders, gives 0 LNK2005 (runs/tr|mp|ct/evidence/LINK_R52*.txt).
  - The objects: tr's 2, mp's 3, mc, ct's 2, and the HEAD objects of the other tree-member definers 0x00A90AE0 / 0x0045C79E / 0x004518E1 /
    0x00A96DA0.
  - RegisterTCs 0x004EE23F only references the Alloc spelling.
- **Final regrade** (all six runs, rebuilt from the current files):
  - non-strict RELOCATION_MATCH PASS 12 / 12;
  - strict 11 / 12, the twelfth being mc's narrow carrier, with the same LEAF_MISMATCH line as HEAD.
- **Final tracker:** exactly the 12 expected moves (MOVES_MATCH). Final witness: 32 / 32 reproduced, 0 missing pairs over 12 rows.
- **Derived slot lines not added:** 4 of the 5 are witnessed by rl's unchanged objects 0x005CE0E6 / 0x005D1F0C (`??_E` of
  NUISystem::CActionParam*); 1 by ct (`??_ECTCInventoryStats` -> 005d88fa, nf334).
- **mc's SELF_SYMBOLS / RESULTS** carry HEAD's full self, `??0?$map@KJ..@QAE@ABV01@@Z`; the prefix leaf stays in leaf_given.
- **Process:** at one cleanup I deleted the runwork oracle files. I regenerated them with mkrun.sh (recheck.py, read-only) before regrading.
  All work dirs were deleted again at the end, and no process of mine is running.
