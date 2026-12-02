# WH5A-DEFG: HEADER_QUEUE F-WH4-DEFS-5 (wfh5, 2026-12-02)

- Verdict: ready. One run dir, `UNITS/wh5a_defg` (README has every gate). 10 rows in 5 units (owner + Option S thin ??_G row), RESULTS ACCEPT x 10.
- First probe passed for all 10 (vland RELOCATION_MATCH PASS both modes on the new side, leaves raw-equal). No second probe.
- Headers: add-only declaration-only opt-ins FABLE_RETAIL_<CLASS>_VIRTUAL_DECLS on engine/CCarryingDef.h, CCreatureModeDef.h,
  CParticleAttacherDef.h, CSkeletalMorphDef.h (asserts pinned, 10); engine/CKrakenDef.h unchanged (it already declares the ctor and the
  overrides; the owner takes the existing FABLE_RETAIL_CKRAKENDEF_IMPLICIT_DTOR). Includer closure = the 4 destructor rows: equiv 0 differ,
  token 4 / 4, objeq 4 / 4.
- Tracker (base: coordinator post-C10 dump lwr14/post_trk): exactly the 10 stated moves, 0 new splits, agree_pdb 32,941 -> 32,951.
- Table: 5 delete + 20 add (apply_table --dry misses 0, multi-target 21 -> 21). 5 slot pairs withheld (R527-1).
- Definer link: unit adds exactly the stated ??0CKrakenDef owner/thin Option S pair (user-written ctor; landed precedent 0x00B2AB10 /
  0x0044F65A), owners-only adds 0, control adds exactly the stated harness symbol.
- T3: 5 lines, all pull_and_restore (none names a unit row in cols 2/3).
- HEAD during the work: after landing wfr3_c10 (03:40Z); orig/, repo headers and table re-checked unchanged at hand-back.
- tools/: the DEFVIRT kit with the folder changed, plus mk_headers.py / mk_rows.py (this item), job_link_defg.sh, t3scan.py (adds every
  object relocation target), model_unused/ (empty).
- Locks: ten, all released at hand-back (LOCKS.txt). No repo write, no git command. work/ holds logs and small objects only.
