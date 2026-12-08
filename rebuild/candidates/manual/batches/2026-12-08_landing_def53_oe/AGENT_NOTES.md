# Agent DEF53 (2026-12-07): naming lane after DEF52 (worktree wt_DEF53)

## Status
Runs in `runs/` (land_scripted format: README.md, rows.txt, rows/, orig/, head/payload.json, RESULTS.tsv `ACCEPT`, SELF_SYMBOLS.tsv,
EXPECTED_MOVES.tsv, evidence/; bs / bu / bl also tests/). Shared: runs/rb/T3_PULL.tsv + runs/ra/T3_PULL.tsv, runs/RETAIL_DISCARDED.tsv, runs/EXPECTED_MOVES_ALL.tsv,
runs/binding_census/ (census list, symbols, per-copy tables, chain classifier).

| run | rows | what | moves | lands |
|---|---|---|---|---|
| oe | 3 | 0x004804DE / 0x004830A1 / 0x0058AF10: SLONG / State / ULONG inline-dtor opt-ins (od's recipe); their 6 out-of-line ??_G copies -> /Os inline, EQ under the simulated binding | 0 | yes |
| rb | 1 | 0x0058578B: the SLONG / State opt-ins (DEF52 od-built); nf391 pull and restore (list-iterator copies symeq-identical) | 0 | yes, with the T3 pull |
| sg | 1 | 0x0047E196: Flags /O1 (was /O1 /Oy-), y-on after SaveGame, + SLONG opt-in; both ??_G copies /Os, 4 NEQ -> EQ, 0 EQ -> NEQ (Q52-3 premise fails; Q53-2) | 0 | yes (Q53-2 confirms) |
| ra | 1 | 0x0056AD40: DTOR_DECL_ONLY (not nf383's RELEASEDATA_DECL_ONLY, which DIFFERs) + SLONG opt-in; 12 -> 9 NEQ | 0 | only if Q53-1 |
| bs | 1 | State binding: 0x0047CE87 respelt to Ego_d's ??_GCActionParamState@NUISystem@@UAEPAXI@Z; every landed copy EQ; nothing exempt | 1 | yes |
| bu | 1 | ULONG binding: 0x0041C8C5 respelt to FableWin's ??_GCActionParamULONG@NUISystem@@UAEPAXI@Z; 3 /O2 copies on RETAIL_DISCARDED | 1 | yes |
| bl | 1 | SLONG binding: 0x0047CEBD respelt to FableWin's ??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z; 9 /O2 copies on RETAIL_DISCARDED | 1 | after ra |

**Landing order:** oe -> rb (T3 nf391 pull, restore unchanged) -> sg -> bs -> bu -> ra (Q53-1; retire nf383's 0x0056AD40 line) -> bl.
bs needs oe + rb (State copies of 0x004830A1 / 0x0058578B); bu needs oe (0x004804DE / 0x0058AF10 ULONG); bl needs oe + rb + sg + ra.
No header change in any run; no table line, relabel or descriptive_names change. Tracker (all seven stacked): exactly 3 moves, agree_std ->
agree_pdb (0x0041C8C5, 0x0047CE87, 0x0047CEBD).

Held: the String binding (held/str; its trial runs are held/str/run_st_attempt1 (SHARED_ACTION, DIFFER) and held/str/run_st2, ready but blocked on HEADER_REQUESTS engine/NUISystem_CClickable.h, Q53-3); the base binding (after
held/str); scope 3 / 4 not attempted (HELD.tsv).

## Scope 1 (preconditions)
- oe / rb: one #define per class, as DEF52's od. q2class: every family ??_G copy in the four objects is the /Os inline body b74d9e1c349c.
- ra: attempt 1 (RELEASEDATA_DECL_ONLY) DIFFER 4313 v 4284 (held/ra_try1/); attempt 2 DTOR_DECL_ONLY matches. Q53-1.
- sg: the Q52-3 test (evidence/Q52_3_MATRIX.txt) compiled the HEAD source at /O1 /Oy-, /O1, /O2, /O2 /Oy-. No copy is EQ only at /O1 /Oy-;
  /O1 makes the base ??_G, ??0_List_iterator_base and placement new EQ too. The shared-header probe TU at /O1 /Oy- reproduces
  d7f26ae05d81 / 6e2bea93edfa (the ruling's second condition), but the first fails, so the binding would hold. The row already scoped y-off to
  SaveGame; dropping /Oy- from the command line and restoring y-on after SaveGame fixes every copy with the leaf unchanged.
- String (held/str): 0x0054DB10 has no self_symbols line, so binding it is a SELF_SYMBOLS insert. Census: 4 String copies, 3 shapes. The
  CClickable.h copy declares the dtor out of line (0x0055FEC0 / 0x0055B040 call ??1); 0x0054DF50's local model had an implicit dtor (drops the
  own-vftable store). Both fixed (held/str/README.md); CClickable.h is a header request.

## Scope 2 (the binding)
- Census (F52-8 widened): include closures of NUISystem_CComponent.h, the 7 CActionParam headers and NUISystem_CClickable.h over rebuild/
  tools/ lift/ refs/ share_openfable/, + every source naming CActionParam: 845 catalog sources, exactly DEF52's set; 0 CLFAIL; 253 objects
  define a listed symbol. Stacked objects (x/stk1): the census objects with oe / rb / ra / sg / bs / bu / bl's new objects substituted.
- pk_all of every stacked object under the simulated binding (x/pkstk/, all 7 spellings bound). State: 0 non-EQ copies. ULONG: exactly
  the 3 RETAIL_DISCARDED copies. SLONG: exactly the 9.
- Reachability (gen/q3chain.py): roots = matched leaf + every function pk reports EQ at its bound address; edges = relocations of whole COMDAT
  sections ($L labels included, F53-1), ??_7 slot -> ??_G through the AuxWeakExternal record of ??_EX (must link to that object's ??_GX:
  F52-6), and only qualified ??_GY copies as intermediates. Chains per copy are in RETAIL_DISCARDED.tsv.
- One shape per symbol: every exempt ULONG / SLONG copy is 47f4026e5097. Condition 3: 18 ULONG / 38 SLONG copies EQ.
- The unscoped ??_GCActionParam@@UAEPAXI@Z is defined only by the four selves (census), so the respells lose no EQ copy.

## NEQ copies (brief: does a landed object already emit it symeq-identical?)
Every NEQ copy in the seven new objects is also NEQ in that row's own HEAD object and symeq-identical to it (evidence/SYMDIFF.txt: SAME), so
a landed object already emits each one: oe 4 / 4 / 12, rb 8, ra 9, sg 0, bs / bu / bl 0. pk against the main repo's current bindings
(FABLE_ROOT=/home/user/FableDecomp, evidence/PK_MAIN.txt) gives the same verdicts as the worktree for every run.

## Gates per run (evidence/)
Strict and non-strict grades HEAD v new; relsym (HEAD parity); ppcheck; pk_all v HEAD (worktree + main repo) + the simulated binding;
symdiff HEAD v new; vtgate2 + vtmi new v HEAD; R52-1 links both orders v HEAD (the same 2 LNK2005: the shared ?MakeOne@@YAPAXXZ helper,
F51-4); census + chains (binding runs); trkrun stacked; witness (sim, 42 / 42); stock land_check pre (stops at the claim line) + lcrest PASS
(rb / ra with their T3 lines released).

## Main HEAD (2026-12-08)
The census and the simulated pk hold at main HEAD: the main-repo delta is BEH-lane only (2 CAIStateGroup headers, 11 sources, 4 tests, 4
catalog entries), none in the family closures or naming CActionParam; no family / run-row table line changed; run rows identical
(runs/binding_census/MAIN_HEAD_DELTA.txt, with the Q51-1 extension rule). pk against main-repo bindings: evidence/PK_MAIN.txt.

## Header-set check
No header edited in any landing run. held/str: engine/NUISystem_CActionParamString.h (DEF set, NUISystem_CActionParam*.h, add-only) and a
REQUEST for engine/NUISystem_CClickable.h. Included only: the shared CActionParam headers. No NScript / NCreatureMode / CAIStateGroup /
CThing* header touched.

## Process disclosures
- git: none (the no-op shim is on PATH only inside trkrun.sh, as DEF52). Writes only under $A.
- Processes: no pkill / kill. The container restarted at 23:17:41 and killed one background `&` chain (its grades had all finished, EXIT 0).
  oe, rb and ra's HEAD side were regraded after the restart (00:00, same verdicts) and the evidence recopied; ra attempt 1's DIFFER
  (held/ra_try1/) finished at 23:16, before the restart, EXIT 0. Afterwards only tool-managed background jobs, all finished. Not mine: wineserver (shared), a write_decomp_dashboard.py process.
- Landing marker: polled by every gated script (grade_run2, gates, census2 per compile, cc1, lnk, wit, lcall, mkrun, rest, trkrun). Not
  polled: clang pre-checks, closure, q2class / q3chain / symdiff, pk_all and objdump reads (read-only).
- Evidence: address + mnemonic only; LITERAL_DIFF lines stripped from the saved grade files.
