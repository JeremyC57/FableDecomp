# agent DEF73 hand-back (2026-12-09, naming lane, account A)

Work dir: this directory. Base: wt_T1B2 at 67fc937ca2. No git run; nothing written outside this directory.

## Runs (4, 6 rows), each handed back by message; all RELOCATION_MATCH + test PASS with allgates run
| run | rows | what | header (new macros) | state |
|---|---|---|---|---|
| substr | 0099ec70 | GetSubString self onto the two-PDB const by-value spelling; row onto fable_string.h; 2 made-up data lines deleted | - | land-ready (coordinator: landing) |
| gdtor | 004a8380 004a83a0 | new selves ??_GCAtmosProcess / ??_GCScriptInfoManager (ONE PDB: FableWin) | - | land-ready |
| vsync | 009c0e50 | CDynamicTextureList -> CVsyncCallbackTimer; 2 deletes + 1 add; T3 nf303 x2 pulled | engine/CVsyncCallbackTimer.h (_CTOR, _SIZE) | land-ready under RN73-1 (a): land_check pre holds on T3 nf297, set aside by the coordinator |
| dereg | 009f03b0 00cb5b90 | RemoveSection@CodeSections -> two-PDB DeregisterSection; GetSection -> PDB GetSectionDesc | engine/CCodeSectionManager.h (_DEREGISTERSECTION, _GETSECTIONDESC) | land-ready |
Landing order: any; no run shares a row, header or table line with another. runs/EXPECTED_MOVES_ALL.tsv: 7 lines.

## Not started
- Scope 5 (CTCFineDialogue header + 0x0093D580's two declarations), scope 6 (0x0070A570 full re-port), scope 7 (queue lines after the PRIORITY blocks).
- dereg is not the full re-port the brief asked for: see DEBT.tsv.

## Inferred, not proven
- substr: statement shape and the parameter names start / end.
- gdtor: nothing beyond "no other class folded onto the address"; both names are one-PDB.
- dereg: that 0x009F03B0 is DeregisterSection (behaviour + signature + caller; retail has no address-level PDB match).
- vsync: nothing (the 0x10 opaque bytes are a size, not a layout claim).

## Things a later agent should know
- VC7.1 keeps a local's member in a callee-saved register across a call (and drops stores / reloads) only when the bodies of every callee that receives the local's address
  are in the TU. For CCharString members that means the FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29 macro set (GetAsUpperCase 0x0099EE20's list). Try it on the CWideString twin 0x0099BDB0.
- /tmp/claude-0/egod_pdb holds FableWin.exe and Ego_d.exe next to the PDB dumps (shape oracles).
- census2.py over ~1150 sources takes about 25 minutes at 6 processes and prints only at the end; run it in the background.
- allgates' land_check pre has no REL switch: a T3 column-3 hold shows as FAIL there even when lcrest passes with REL=<source>.
- After a comment-only edit, regrade and recopy GRADE_new_*; allgates need not be rerun (say so in the message).
