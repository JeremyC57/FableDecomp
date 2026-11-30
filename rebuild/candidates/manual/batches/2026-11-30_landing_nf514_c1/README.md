# NF514 C1 (2026-11-30): five CCreatureActionBase slot selves to their PDB members

The hand-back is in `pending/2026-11-30_nf514_handback/` (NOTES.md item 1, SLOTS_CAB.tsv, batches/C1). 5 rows in 4 units, 0 held;
agree_pdb 31,934 -> 31,939 (with D1: `2026-11-30_landing_nf514_d1/`).

## The rows
- **0x006927D0 SetHitDirection and 0x006927E0 SetHitPosition:** the free `__stdcall` stand-ins (three ints, `ret 0Ch`) become
  `?SetHit{Direction,Position}@CCreatureActionBase@@UAEXVC3DVector@@@Z`. They use the CCreatureActionBase.h retail branch, in the landed
  0x006927F0 form.
- **0x006923A0:** becomes the protected virtual const `?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ`.
- **0x00692480 + 0x008579D0, one unit with two selves (R507-1):**
  - 0x00692480 becomes `?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ`.
  - Its only binder 0x008579D0 moves with it. Its own self becomes `?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ`.
  - Table: one replace, QAE -> UAE at 0x00692480, witness 0x008579D0.
- Every self is in both Ego_r and FableWin (coordinator grep).

## The coordinator's checks
- **Claim and staleness:** the claim is closed, and all six locks were released by NF514. orig/ (rows and tests) equals HEAD, and
  head/payload.json equals a fresh recheck.py payload (parsed JSON).
- **Lander:** 5 landed, 0 held. T3: 9 column-2 lines closed with `--release-t3 alias1,nf318,nf321,nF325,nf324` (into T3_CLOSED.tsv).
  - nf321 line 2211 (0x006923A0) asked only for the row's own unit, which waited on a stay-off rule for its callees. The two callee
    lines, nf309 1429 / 1430, stay.
- **lint499:** its "self unit is 00692480" objection is not a gate. R510-4 applies: the lander held 0, and 0x008579D0 reads agree_pdb on
  its own self.
- **F514-2 (0x00692DB0):** EditUpdate's HEAD object still emits a pick-any QAE `UpdateActionRunningTime` copy.
  - pk_all `--leaf`: EQ 19 v 19 at 0x00692480, and not leaf-referenced.
  - So no table line is needed and 0x00692480 lands as a full close. It gets a DEBT line, and NF515 item 2 takes it.
- **Tracker** against a fresh base at HEAD: exactly 6 moves with D1: these 5 go rtti_identified -> agree_pdb, and 0 new splits.
- **Re-witness:** of the 6 rows plus 0x00692DB0 and F514-1's four rows: 11 graded (8 RELOCATION_MATCH, 3 MATCH), 0 missing pairs.
  - The control reproduces 16 of 17 lines. The one that does not, line 3762 `?OnAnimationLoaded@CCombatActionBase@@UAEXXZ` -> 0x00859EF0
    (witness 0x00908A20), was already stale: that row's source and includes are unchanged by this landing, and its leaf never calls the
    member.
  - It has F514-1's public-letter shape (the PDB spelling is protected MAE, line 37089), so NF515 item 3 takes it.
