# Agent DEF52 (2026-12-07): naming lane after DEF51 (worktree wt_DEF52)

## Status
Runs ready in `runs/` (land_scripted format: README.md, rows.txt, rows/, orig/, head/payload.json, RESULTS.tsv `ACCEPT`, SELF_SYMBOLS.tsv,
EXPECTED_MOVES.tsv, evidence/; eb also HEADERS/ and tests/):

| run | rows | what | moves |
|---|---|---|---|
| eb | 6 | scope 1: 0x0047CEF3 respelt to FableWin's `??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z` (one PDB) on engine/NUISystem_CActionParamEBOOL.h + the add-only inline-dtor opt-in, defined by its 5 landed definers (copies EQ at 0x0047CEF3). Q51-3: 0x004804DE / 0x004830A1 keep HEAD's local CTCFishing, strict HEADER_POLICY at HEAD and new alike | 1 |
| oc | 4 | scope 2 precondition (a): the 4 out-of-line copies (0x00535AB0 / 0x00535AC0 / 0x0054DF50 base, 0x00544D20 ULONG) become the /O2 inline shape of the other category-C copies. Q52-1 for the 3 strict HEADER_POLICY rows | 0 |
| od | 13 | scope 2 precondition (c): the existing SLONG / State / ULONG inline-dtor opt-ins defined in 13 out-of-line definers; /Os copies EQ under the simulated binding, /O2 copies the one /O2 shape; 0 EQ -> NEQ | 0 |
| bp | 2 | scope 3: 0x005A3E47 / 0x005A79E6, DEF50's held/bp recipe + include-only engine/CThingPlayerCreature.h (Q51-2); strict now PASS (was HEADER_POLICY); 6 NEQ -> EQ per object, ??_G copies EQ under the simulated binding | 0 |

**Landing order:** eb, oc, bp and od share no row and no header (eb's only header is NUISystem_CActionParamEBOOL.h, add-only; oc, bp and od
change no header). They are independent; tracker-stacked as eb -> oc -> bp -> od, so land in that order. eb: apply HEADERS/ first. No T3 line,
table line, relabel or descriptive_names change in any run. 0x00544D20 can land alone if Q52-1 holds the other three oc rows.

Held: 0x0056AD40 / 0x0058578B (od-built, T3 nf383 / nf391 name them: held/od_t3/); the Q50-2 binding (held/bind/BLOCKERS.txt; Q52-2 / Q52-3), 0x0047E196 (Q52-3), and the rest of the queue (HELD.tsv).

## Scope 1 (run eb)
- DEF51's held/eb regraded at wt_DEF52 (after fl / q1): sources and header base unchanged since DEF51; only the test comment fixed (it named
  0x0054A480).
- Pitfall: grade_run2.sh's default overlay is `$A/HEADERS`; a run's header must be there (or HOV= set) or the macro silently compiles the
  repo header and the row reads DIFFER / LINK_FAIL. First grade hit it; regraded.
- Census (evidence/CENSUS_EBOOL.txt): header closure + textual CActionParamEBOOL + the 81 local-CActionParam sources (88), and cross-checked by the
  845-source binding census: the five EBOOL definers are exactly the five ports; 0 newly NEQ. The unscoped ??_GCActionParam@@UAEPAXI@Z keeps 3 self
  rows (+ 0x0041C88F's object defines it); the five retail bodies are mnemonic-identical, so dropping 0x0047CEF3 changes no verdict.

## Scope 2 (run oc; held/bind)
- The 4 out-of-line copies were not a macro: 0x00535AB0 / 0x00535AC0 / 0x0054DF50 carry row-local CActionParam models with `virtual
  ~CActionParam();`, and 0x00544D20 a local CActionParamULONG with the same. Inline dtors (local) / the shared ULONG header fix the shape.
- Census of every copy (held/bind/): 845 catalog sources (closure of engine/NUISystem_CComponent.h, which declares CActionParam as a CComponent
  base, + the derived-class headers + every source naming CActionParam), 72 definers. q2class.py prints per copy the symeq hash, whether the
  leaf symbol was found (all found), the leaf's ??_7 relocations, and the ??_7X slot -> ??_EX/??_GX relocation.
- Findings (BLOCKERS.txt): beyond 0x0047E196 and the 4 fixed copies, (1) 17 base /O2 copies and 0x00544D20's ULONG copy fail Q51-4 condition 1 as
  worded (Q52-2); (2) 23 out-of-line derived copies in 17 objects remain (SLONG / State / ULONG; the classes' INLINE_DTOR opt-ins already exist).
  Only 5 base copies + 0x0054B4B0's Float copy satisfy condition 1.
- 0x0047E196: no new attempt; DEF50's two forms stand (Q52-3).

- Run od: all 15 remaining out-of-line definers outside eb already use the shared headers, so the fix is one #define per class. After it the
  only out-of-line copies left are in eb's 0x004804DE / 0x004830A1 / 0x0058AF10 (a follow-on stacked on eb) and the 2 T3-held rows.
- land_check's 400 KB payload limit: 15 rows were 428 KB; the 2 T3 rows came out, 13 rows = 360 KB.

## Scope 3 (run bp)
- DEF50's recipe applies unchanged at wt_DEF52. The include-only port needs five FABLE_RETAIL_ macros (the retail branch of
  CThingPlayerCreature.h), copied from the landed includers. No edit to the BEH-lane header.

## Debt
DEBT.tsv is header-only: no run adds debt. The four Q50-1 opt-out rows (DEF51 q1) stand as landed debt; their re-port is a HELD line.

## Header-set check
- Edited: engine/NUISystem_CActionParamEBOOL.h (DEF set, add-only). Included only: engine/CThingPlayerCreature.h (Q51-2),
  engine/NUISystem_CActionParamULONG.h (DEF set, existing opt-in). No NScript / NCreatureMode / CAIStateGroup header touched.

## Gates per run (README + evidence/)
Strict and non-strict grades HEAD v new; relsym; ppcheck; pk_all v HEAD plus the simulated binding (x/addrs_bind.tsv); vtgate2 + stock vtmi
new v HEAD; hdrcheck2 + full-tree includer preprocess compare (eb); census (eb, binding); R52-1 links both orders v HEAD; trkrun stacked
(eb, eb+oc, eb+oc+bp, eb+oc+bp+od: only 0x0047CEF3 moves); witness (sim); stock land_check pre (stops at the claim line) + lcrest PASS, rerun on the final
directories.

## Process disclosures
- git: none (the no-op shim is on PATH only inside trkrun.sh). Writes only under $A.
- Processes: no pkill / kill. Every job I started has finished. A 14-hour-old `sh -c while pgrep -f 'grade_run2.sh ie' ...` loop (PID 24845,
  parent 1) is not mine; left alone.
- Landing marker: polled by every gated script (grade_run2, gates, census2 per compile, lnk, wit, lcall, mkrun). Not polled: clang
  pre-checks, closure, symeq / q2class, vtgate2 / vtmi and objdump reads (read-only).
- Evidence: address + mnemonic only; LITERAL_DIFF lines (retail strings) stripped from the saved grade files.
