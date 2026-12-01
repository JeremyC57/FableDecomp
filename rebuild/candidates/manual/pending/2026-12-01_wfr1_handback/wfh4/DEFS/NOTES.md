# WH4B-DEFS: HEADER_QUEUE F-WB1-DEFS (wfh4, 2026-12-01)

- Verdict: ready. One run dir, `UNITS/wh4b_defs` (README has every gate). Five rows, five units, RESULTS verdict ACCEPT x 5.
- First probe passed for all five (vland RELOCATION_MATCH PASS non-strict and strict on the new side). No second probe was needed.
- Headers: four new (CCarryingDef, CCreatureModeDef, CParticleAttacherDef, CSkeletalMorphDef) and the opt-in
  FABLE_RETAIL_CKRAKENDEF_IMPLICIT_DTOR on engine/CKrakenDef.h (a body change, includers proven: equiv 0 differ, objeq 11 / 11). Texts are wfb1 P1's overlays re-applied on the current repo copies.
  - One change from P1's CKrakenDef text: the size assert the hunk moves (line 38 -> 44) is pinned, `FABLE_STATIC_ASSERT_AT(38, ...)`.
- Each row's leaf is relocation-masked equal to HEAD's; the one new relocation is DIR32 `??_7CDefPointeeBase@@6B@` at +0x13 -> 0x01230BA0.
- Purity: baked_address -> genuine on all five.
- Tracker: exactly five moves, split_unknown -> split_fixable (expected, written first). agree_pdb unchanged at 32,809.
- RHP37-3 census: 26 landed rows have a same-named row-local class; 9 flip strict PASS -> HEADER_POLICY, 17 gain a warning. Debt, with
  five proposed HEADER_QUEUE lines in HEADER_QUEUE_ADD.tsv (four class ports and the five `??_G` binders).
- Withheld: the vftable slot-0 pair (`??_ECDefPointeeBase@@UAEPAXI@Z`, 0042d9a0), R527-1. wfn3 pool 1 holds the claim on 0x0042D9A0.
- T3: close flatten2 line 1593 (0x004DFE94; the lander needs `--release-t3 flatten2`); restore nf303 729 and nf415 3156.
- Tracker base: the given lwb1/post_trk dump (no repo file under rebuild/ or ghidra_out is newer than it); my own unit dump was deleted
  after the compare (disk). work/ holds logs and small objects only; nothing of work/ or rv/ is part of the hand-back.
- tools/: the wfh3 F570-3 toolkit with the folder path changed (unrun leftovers in tools_unused/), P1's maskcmp / purity1 / objcmp569, and new: newhdr_census.py (RHP37-3
  text stage with the strict checker's own function), job_vl.sh, job_gsrc.sh, job_census.sh, job_link.sh.
- Locks: five, all released (LOCKS.txt). No repo write, no git command.
