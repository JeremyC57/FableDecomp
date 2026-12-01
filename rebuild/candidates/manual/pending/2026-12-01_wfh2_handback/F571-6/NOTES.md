# WH2E notes (wfh2, item F571-6; 2026-12-01)

HEAD at start cce341f68e. No landing marker was seen during the run. The lock on 0x0045C614 was taken at 10:48Z and released before
land_check pre. orig/ and the header base were cmp-checked against the repo (UNITS/wh2e_f571_6/evidence/stale_check.txt). The oracle files
have not changed since the lwh1 tracker base (mtimes 10:19), and the own sandbox base reads 0 differences from it.

| unit | item | rows | status | headers |
|---|---|---|---|---|
| wh2e_f571_6 | F571-6 | 0x0045C614 (binder; target 0x0045C64D not edited) | ready to land | CCreatureGenerationFamilyDef.h new opt-in FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ASSIGN_DECL (add-only) |

- First probe: vland RELOCATION_MATCH in both modes, and strict improved from HEADER_POLICY. The leaf is raw-equal 57 / 57. The objects
  differ only in the two undefined vector operator= names.
- The draft from the NF571 hand-back was used with two changes:
  - `#pragma optimize("s", on)` moved after the includes (F519-3).
  - The comment block was updated, because the "modelled locally" text no longer applies.
- Moves: 0x0045C64D split_fixable -> agree_pdb (FableWin.pdb, one PDB). T3 nf303 938 closes.
- No rulings needed, no holds, no debt, no name fixes, no relabel.
- tools/: WH2A's (F571-2) tools, copied with their paths moved here. The new or changed scripts are job_u1.sh (compile gates, expectations
  stated first), job_trk.sh, and job_gsrc.sh (owner WH2E).
- Not hand-back: work/ and rv/ (scratch: objects, payloads with oracle, tracker sandboxes, link outputs).
- land_check pre ran once, after the lock release, and stopped at stage 2 (the workflow claim). Stage 3 shells out to git (`git ls-files` / `git show`), so it is not re-run here; evidence/stale_check.txt covers it.
- Layout: 12 / 12 SAME_OFFSET, including the vector members. HEAD dumped in complete mode; on the new side clang crashed in complete mode, so it used the fallback plain+force mode.
