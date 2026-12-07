# Agent DEF34 (2026-12-07): the def lane after DEF33 (worktree wt_DEF34)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/vs | 0x005D82F3 _Vector_base<NUISystem::CComponent*>(n,a), 0x005D85DE vector<NUISystem::CComponent*> copy ctor, onto stlport/fable_containers.h | **READY pending R34-2** (DEBT line): strict RM PASS x2, relsym 0, ppcheck same, pk 1 NEQ = the leaf-referenced gained base copy (R-LINKORDER-1, owner in the same run); TABLE delete of the mis-bound _Vector_base<long> line; T3_PULL nf345; 2 moves; land_check pre PASS after the claim check |
| runs/vl | 0x00512630 vector<long>(n, v, a) onto the shared header | **READY** (after vs): strict RM PASS; leaf identical to 5 landed carriers; pk NEQ only via the line vs deletes (EQ with --addrs; symeq = R33-3's copy); no table lines; 0 moves; land_check pre PASS after the claim check |
| runs/hs2 | 0x006D8B00 CTCHeroExperience::OnInitialActivate (DEF33's held run) with the granted list resize opt-in | **READY pending R34-1** (test __LINE__ note): strict RM PASS, pk 0, relsym 0, vtgate2 OK; T3_PULL nf378; 2 moves; land_check pre PASS after the claim check (nf378 released by the run) |
| runs/hu | 0x006D8AD0 CTCHeroExperience::UpdateAbilitiesForAllStats onto CTCHeroExperience.h (+ add-only UPDATEALLSTATS) | **READY** (after hs2): strict RM PASS, pk 0, relsym 0, vtgate2 OK, 153 includers preprocess-same; 2 deletes; 3 moves after hs2 (both nf309 lines retire); land_check pre PASS after the claim check |
| held | 0x00D38F30 (R34-3 + HEADER_REQUESTS), 0x0056FC5D (not attempted, context), campaign runs 4 / 5, CWorld rows | HELD.tsv |

## Landing order
vs, vl, hs2, hu. vs before vl (vl's only pk NEQ reads through the line vs deletes); hs2 before hu (hu's EXPECTED_MOVES includes 0x006D8170 /
0x006D83B0, which move only when both runs' made-up binders are gone; hu alone: EXPECTED_MOVES_ALONE.tsv). runs/EXPECTED_MOVES_ALL.tsv: the four
applied in that order v wt_DEF34 (gen/trkrun.sh) give exactly the union (7 moves). Every land_check pre stops only at the claim check (the
coordinator adds the DEF34 claim line); lcrest (REL=nf378 for hs2, nf345 for vs) PASS. No HAND_TABLE_CHANGES (no table line witnessed outside
my runs). No FLAGS.tsv (catalog flags). No derived ??_E lines.

## Headers
- stlport/fable_containers.h (runs/hs2/HEADERS): the grant only; 5 lines inside class list, wholly inside the new `#ifdef
  FABLE_RETAIL_STLP_LIST_RESIZE_DECL` (hs2/fable_containers.h.diff). No source/test/oracle/tool defines the macro (worktree and repo).
  hdrcheck2 default + 253 macros =same. Preprocess compare of 41,019 rows + tests: two test DIFFs from their own abort() __LINE__ macro (R34-1).
- engine/CTCHeroExperience.h (runs/hu/HEADERS; DEF33's set): add-only FABLE_RETAIL_CTCHEROEXPERIENCE_UPDATEALLSTATS (private decl).
  hdrcheck2 default + 37 macros =same; 153 includers same.
- Both bases equal the repo's at hand-back (cmp), as do the five row sources and the self_symbols / reloc_bindings lines at the touched
  addresses. Neither header is in BRIEF_BEH40's set (BEH39's + the new Dinkumware _List_val header; the BEH briefs name neither);
  engine/CWorld.h untouched. vs / vl use the shared headers unchanged (FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE exists).

## Findings
- Explicit instantiation of ONE member (`template std::vector<T,A>::vector(const vector&);`, precedent 0x007ACEA0) is the clean way to move
  a row-local std model onto fable_containers.h: the leaf is byte-identical, and only the inline helpers it uses come along as pick-any
  COMDATs (NOADDR in pk), unlike `template class` (every member).
- An add-only block inside a header still moves __LINE__ for everything below it; tests that `#define abort() fixtureAbort(__LINE__)`
  pick that up through STLport's inline throw helpers (0x0064E978 / 0x0064AE80 tests). Preprocess compares should be read with that in mind.
- 0x00D38F30: the shared header inlines _Vector_base(n,a); retail calls 0x0050FA40. A decl-only opt-in reproduces retail's mnemonics (tested).
- Orphan check for the respells: the retail E8 callers of every respelt self and every deleted binder target (gen/callers.py) were
  compiled at HEAD (gen/census_lib.sh) and read with llvm-nm: no landed object references any old spelling; 0x005CDD86 and 0x006D8E30
  already reference the new PDB / STLport spellings.

## Coordinator-side relabels (catalog names follow the new selves; not in any run's relabel.tsv, so the measured moves stand)
- 0x005D85DE `std::vector<long>::vector` -> std::vector<NUISystem::CComponent*,std::allocator<NUISystem::CComponent*> >::vector (run vs)
- 0x00512630 `std::vector<unsigned long,std::allocator<unsigned long> >::vector` -> std::vector<long,std::allocator<long> >::vector (run vl)
- 0x005D82F3 `std::_Vector_base::_Vector_base` (already neutral; element in the self)

## Scope 2 leftovers
- 0x00D38F30: its only retail caller is 0x00D38D48 in 0x00D38D20 (a script thread, not PDB-typed), and 0x0050FA40's only caller is
  0x00D38F30, so no PDB-typed caller pins the element (R34-3).
- 0x0056FC5D: scoped, not ported (HELD.tsv has the headers, the bound PDB base spelling and the two witness lines to retire).

## Process disclosures
No git (the no-op shim only on PATH inside gen/trkrun.sh; land_check ran without it). Wrote only under $A. Background jobs (mine, waited on
until they exited): the 41k preprocess compare, the 804-row census, grades, tracker runs, land_check. One cl.exe of mine (PID 22518) spun on a
relative-path mistake and was killed by PID. LANDING_IN_PROGRESS was never observed. No job left running. Grade dirs (lvw_*) and tracker
sandboxes deleted after use.
