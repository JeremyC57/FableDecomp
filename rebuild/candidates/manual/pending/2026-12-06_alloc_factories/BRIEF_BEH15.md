# Agent BEH15 (2026-12-06): the behaviour lane after BEH14

You replace agent BEH14 (its rsV / rsL landed, `batches/2026-12-06_landing_beh14_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH14.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH15`). Workspace
   `$S/w23/agentBEH15` (write only there); worktree `$S/w23/wt_BEH15` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh14_rsV/README.md`** (rulings 1-2) and `..._beh13_b1/README.md`.
3. **`$S/w23/agentBEH14/`** (NOTES.md, **staged_rsC_headers/** with CThing.h `_ORIGINAL_SAVE` and CClass.h `_CTOR` and their proofs, the
   CThing slot probe, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py).

## Rules you inherit
As BRIEF_BEH14 (R522-7: a rename may add `virtual` only where the local model already has a vptr and nothing in layout / members / slots
changes, as BEH14 ruling 2; anything else is a port; ruling 9; NF532-4 identity by symeq.py; RN564-2; R-WFB1-AMBIG; R524-1; one PDB set =
proven; T3-named rows held unless your run is that port; base-header proof by transitive includers or by a diff wholly inside unused new
`#ifdef`s). Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you. **Every** grade, compile and land_check call
waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: BEH set + CClassFactory.h, CThing.h, CClass.h,
`NGraphicAppearance_CTCGraphicAppearance.h` (granted for slot 44), minus the def lane's. DEF11 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **vtgate2:** stop a retail vftable at the first dword that is not a code address in .text (BEH14 ruling 1), and re-run it on the CThing probe.
2. **The remaining CThing slots:** 44 (0x004C7BF0 IsFrameUpdated with the inline WasRenderedLastFrame opt-in; binder 0x007040E0), 41
   (0x004C8DA0 OnCollision full port; callee 0x004CC000's made-up name; binder 0x00839080), 15 (0x004CA930 CreateFromDef as T3 nf374's port,
   closing that line).
3. **rsC** with BEH14's staged CThing.h / CClass.h opt-ins: 0x004C9030 + binders 0x005296B0 / 0x008385B0 (T3 nf374 / nf437 ports), NoThings
   0x013B8A20, and the CClass ctor 0x00A372D0 onto CClass.h `_CTOR` (`PRIORITY beh14`).
4. 0x00970610 / 0x0095B280 full local-model ports; the MinionSitAtWork local declarers 0x0090F770 / 0x0090FBF0; 0x00934920 (RN564-2);
   CThingMarker; JackOfBladesStage3; BackAway / HeroTitle / Marriage; nested entity-script Allocs in-class.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
