# Agent DEF64: notes (2026-12-09)

Brief: rebuild/candidates/manual/pending/2026-12-06_alloc_factories/BRIEF_DEF64.md (PRIORITY nfb21, then the rest of PRIORITY beh71).
FABLE_ROOT $W = $S/w23/wt_T1B2 (18949cfac1, read-only). Tools: DEF63's kit plus NFB17's find tools, repointed to agentDEF64; new
`allgates.sh` (the whole gate chain for one run), `mktab.py` / `mktab2.py` (TABLE_CHANGES from main's bindings and the new objects),
`mkres.py`, `passchk.py`, `port.py`; `relsym.py` takes RELSYM_ROOT. No git was run. Nothing was written outside $A (checked at hand-back: no file in $W is newer than the first run).

## Runs (4 runs, 13 rows; independent of each other)
State at hand-back: lf3a, lf3b and lf3c are LANDED by the coordinator (batches/2026-12-09_landing_def64_lf3a / _lf3b / _lf3c). crime1 is land-ready;
its one add pair was re-checked against main after those landings (not present).
| # | run | rows | headers | tables | tracker moves |
|---|---|---|---|---|---|
| 1 | lf3a (D-NFB17-1) | 5: 0x004CE4E0 0x006C58F0 0x00701940 0x007F98E0 0x00802890 | none | 5 delete + 2 add | 004d0980, 006c7830, 00701fc0, 007f9830: split_unknown -> agree_std |
| 2 | lf3b (D-NFB17-1) | 4: 0x00698F50 0x00801A50 0x005FB8F0 0x0052DA20 | none | 6 delete + 4 add; T3_PULL nf298 (land with --release-t3 nf298) | 0052df20, 0052e230, 00615870, 008014f0: split_unknown -> agree_std; 00802190: split_fixable -> agree_pdb |
| 3 | lf3c (D-NFB17-1) | 2: 0x006E5660 (self respell) 0x007F1B70 | engine/CScriptConversationManager.h opt-in FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ISCONVERSATIONACTIVE (ppid 8 same) | 3 delete + 3 add; SELF_SYMBOLS 1; relabel 1 | 006e5660: split_fixable -> agree_pdb; 006e69e0, 007f1fa0, 007f1ff0: split_unknown -> agree_std |
| 4 | crime1 (D-NFB17-2 part 1) | 2: 0x00638D70 (self respell) 0x0065A7A9 | none | 1 delete + 1 add; SELF_SYMBOLS 1; relabel 1 | 00638d70: split_unknown -> agree_std |

Every HAND_TABLE_CHANGES is empty. No test changed. Every add pair was checked against main's reloc_bindings before its hand-back (none present).
All binder rows keep strict exactly as at HEAD (HEADER_POLICY, local class models): they land non-strict under R-NFB11-3. The two respelt
selves (0x006E5660, 0x00638D70) go from strict LEAF_MISMATCH to RELOCATION_MATCH.

## Gates run per run (evidence/)
HEAD / new / after-tables grades (ns + st), relsym (HEAD, new, after), pk_all against the worktree tables and against main's tables + the run
(PK_AFTER_MAIN.txt), post simulation (R524-1 / NF532-4 / RN564-2), ppcheck, vtgate2 / vtmi, purity, passchk (test prints the catalog PassPattern),
land_check pre (stops at the claim check) + lcrest, witness control / derive, tracker against main on a fresh before and at the worktree.

## Every reloc_bindings line deleted (none respelt)
- lf3a: `?find@CIndexTextMap@@QBE?AUCTagIterator@@ABJ@Z` 004d0980 004ce4e0; `?find@COpinionDeedMap@@QBE?AUCOpinionDeedIterator@@ABJ@Z` 006c7830 006c58f0;
  `?find@CToleranceMap@@QBE?AUCToleranceIterator@@ABW4EOpinionAttitudeType@@@Z` 00701fc0 00701940; `?find@CDistanceMap@@QBE?AUiterator@1@ABJ@Z` 007f9830 007f98e0;
  `?find@CTargetingRangeMap@@QBE?AUCRangeConstIterator@@ABW4ETargetingType@@@Z` 007f9830 00802890.
- lf3b: `?Find@CCameraRegisteredMap@@QAE?AUCCameraRegisteredIterator@@ABW4EMode@NCameraModes@@@Z` 0069cf90 00698f50; `?find@CWeightMap@@QBE?AUCWeightMapIterator@@ABJ@Z` 008014f0 00801a50;
  `??ACWeightMap@@QAEAAJABJ@Z` 00802190 00801a50; `?find@CRegionMap@@QAE?AUCRegionIterator@@ABJ@Z` 00615870 005fb8f0; the non-template
  `?find@?$set@W4EEvent@NUISystem@@...` 0052df20 0052da20; `?insert@?$set@W4EEvent@NUISystem@@...` 0052e230 0052da20.
- lf3c: `?find@CRetailTree_longkey_006e5660@@QAE?AUiterator@1@ABJ@Z` 006e69e0 006e5660; `?Find@?$Tree@W4EQuakeLength@@@NFactory007f1b70@@...` 007f1ff0 007f1b70;
  `?Find@?$Tree@W4EQuakeStrength@@@NFactory007f1b70@@...` 007f1fa0 007f1b70.
- crime1: `?erase@CCrimeSet@@QAEXUSCrimeIterator@@@Z` 00638d70 0065a7a9.
(full text in each run's TABLE_CHANGES.tsv)

## Findings
- Strict for these binder rows is HEADER_POLICY at HEAD, not a pass: compare GRADE_head_st with GRADE_new_st line for line.
- A size-optimised TU (`#pragma optimize("s")`) that uses `it != end` on STLport iterators emits its own `??9_Rb_tree_base_iterator` copy, NEQ against
  retail's /O2 copy 0x0041C830 (a gained NEQ, R524-1). Compare `_M_node` in place there (crime1, 0x0065A7A9).
- A row that defines FABLE_RETAIL_STLP_BITSET_TEST_DECL must do so before the first STLport include, or it gains a NEQ `bitset::test` copy.
- lcrest takes `REL=<t3 unit>` for a T3 line the run resolves (lf3b: nf298); allgates.sh passes REL through.
- pk_all needs the wine env sourced (FABLE_EXE).

## Not done (see DEBT.tsv / HELD.tsv)
- D-NFB17-1: 0x00698840 (held on T3 nf300), 0x0055FC90 and 0x0070A570 (deep local models).
- D-NFB17-2: 0x00639590, 0x0065C146, 0x0065C2D0, 0x0065CE56 and the out-of-run made-up lines at 0x00512DA0 / 0x00639590 / 0x00638EE0.
- 0x00519F50: not examined.
- All of scope 2 (beh71 rest: the CModeHoverBase rows, the script Mains, 0x008E3720, beh66..beh60): not started.
