# Landing nfb35_csd (2026-12-09, account A, agent NFB35): T3 rename2 on 0x00C3EC80

Three rows: 0x00C3EC80 and its two unwind funclets (0x01215140, 0x0121514B). The parent's self goes from the made-up
`CAnimationOwner_00c3ec80::InitializeAnimationGroup` to `CSalPlatform::CreateSwDirectSound`, the spelling the landed caller 0x00C3F9D0
already binds and engine/CSalPlatform.h already declares, so the address has one spelling. The row is now a class port on that header.
- Name basis: descriptive (style). It is in no PDB set, FSE manifest, retail string or SDK object; descriptive_names line added.
- Table: 1 delete (`?Allocate_00c3ec80@@YAPAXI@Z` -> 0x00C3C360; the row now allocates through CCodaObjectBase::operator new). The two
  constructor stand-in lines (`??0CGroupA_00c3ec80`, `??0CGroupB_00c3ec80`) stay for the DS output constructor run.
- T3: the rename2 line for 0x00C3EC80 is pulled (resolved). No header change.
- Tracker: 00c3ec80 split_unknown -> agree_descriptive; 01215140, 0121514b standin -> agree_std.
- Not re-run by the agent: relsym on the after-sandbox objects (its two problems were the HEAD parent's undefined `?Free_00c3ec80` in the
  funclet objects of the non-sandbox pass); the landing run's own relsym line in GATES.txt is the check.

## pk gate waiver (coordinator, 2026-12-09)
The first landing attempt stopped at `FAIL pk_all --leaf: 7 finding(s)`; the run went back to the agent and was handed back unchanged with
evidence (evidence/PK_LANDING_FINDINGS.md, PKLAND*.tsv, EHHANDLER_head_v_new.txt, SYMEQ_operator_delete.txt). The second landing run
stopped on the same 7 lines and nothing else; they are waived as by-name artefacts of the renamed EH parent, the same shapes as landed
precedent `batches/2026-12-02_landing_wfm4_eax` (pk_findings_judged.txt):
- `__ehhandler$?CreateSwDirectSound@...` (static, NOADDR, 3 objects): the row's own EH handler. HEAD's objects carry the same static under
  the old parent name; the code is identical in all six objects; it equals retail 0x01215156 (coordinator read: `b8 38 f3 36 01` mov eax,
  0x0136F338 ; `e9 ...` jmp 0x00BFEB34 __CxxFrameHandler), and pk_all reads EQ there with --funclet and --addrs.
- `??3CCodaObjectBase@@SAXPAX@Z` pick-any copies in the two funclet objects: `jmp _CodaFree`, equal to retail 0x00C33100 (coordinator read:
  `e9 6b 92 00 00` -> 0x00C3C370), the landed self of that name (symeq sha1 8368ab37ecb6 in all three objects). The NOREAD / 0x5F5F3100
  line comes from grading the parent at a funclet address; HEAD's funclet pk has the same line under the stand-in name. Not traced: why
  the tool computes 0x5F5F3100.
The witness stage, which pk's stop skips, was run alone afterwards (WITNESS.log).
