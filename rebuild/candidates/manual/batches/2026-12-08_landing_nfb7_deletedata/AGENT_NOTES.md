# NFB7 hand-back (PRIORITY nfb7, 2026-12-08)

FABLE_ROOT wt_BEH69 at 06cb20ecd1. Every orig/ file, every base of a HEADERS/ copy, every deleted reloc_bindings line, both T3_PULL lines and the
self_symbols lines of every row were rechecked against the main checkout just before hand-back: all equal / present. No B address touched.

## Count
- 5 runs, **20 rows** (deletedata 7, ondie 6, ondiecd 1, libpk 5, unsheathe 1): **19 ACCEPT, 1 HELD** (0x00668ED0, R522-7, waits for H-NFB7-1).
- **14 selves respelt** (deletedata 5, ondie 6, ondiecd 1 held, libpk 1, unsheathe 1); 6 more rows are callers / definers respelt to them.
- **6 new add-only header opt-ins**: engine/CTCLightningNode.h `FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL`, engine/CTCWillLightning.h
  `FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_DTOR_DECL` (deletedata); engine/CParticleEmitterDatabase.h `FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL`,
  engine/CRandomAppearanceMorph.h `FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL` (ondie); libpk/CFader.h `FABLE_RETAIL_CFADER_SETVALUE_DECL` (libpk);
  engine/CCreatureAction_UnsheatheItemFromInventory.h `FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_IMPLICIT_DTOR` (unsheathe). Each with PPID_includers
  (every transitive includer `same`, run rows as positive control) and HDRCHECK2 (default + existing macros `same`).
- reloc_bindings: **18 lines deleted, none added or respelt** (19 tracker moves in runs/EXPECTED_MOVES_ALL.tsv); without the held ondiecd: 17 deleted, 17 moves.
- 1 header request (H-NFB7-1), 3 rulings (R-NFB7-1..3), 4 debts (D-NFB7-1..4), 4 flags, 1 descriptive name (0x00C3A950), 13 NAME_FIXES lines.

## Landing order
deletedata, ondie, libpk, unsheathe (any order: no shared file, header or table line; trackers disjoint). ondiecd only after H-NFB7-1 is granted
(land evidence/H-NFB7-1's header form, re-graded) or on a coordinator waiver of R522-7 for its row-local form.
Releases: ondie needs `REL=nf291` (T3 line 210), unsheathe `REL=nf423` (T3 line 2904; F-NFB7-2: coordinator's call), each T3_PULL.tsv has the exact line.

## reloc_bindings lines deleted or respelt (symbol, target, witness)
- deletedata (5 deleted): `@Mapwho_Member@4 007a0770 007a4120`; `@Mapwho_Cleanup@4 007f2360 007f3f00`; `_helper_9f9020 009f9020 009a73b0`;
  `?Destroy_009a73b0@@YIXPAX@Z 009a73b0 009a7510`; `?Reset@CPProfile@@QAEXPAVCProfileManager@@@Z 009a7510 009a6610`.
- ondie (8 deleted): `?Destroy_00676720@@YIXPAX@Z 00676720 00676840`; `?Destroy_00aecca0@@YIXPAX@Z 00aecca0 00aeccc0`; `@Mapwho_PreDie@4 00675b10 00676720`;
  `?CTCMapwho_Method@@YIXPAVCTCMapwho@@@Z 00aecb80 00aecca0`; `??1CStringKeyedTable_006fd040@@QAE@XZ 006fd040 00aecb80`;
  `?DestroyRange@@YIXPAUSNodeEntry@@0ABUSNonscalarPtrIteratorTag@@@Z 00ae9d50 00aecb80`; `??1CMember_006753b0@@QAE@XZ 006753b0 00675b10`;
  `?DestroyRange_00675850@@YIXPAUSEntry_00675b10@@0ABUSScalarTag@@@Z 00675850 00675b10`.
- ondiecd (1 deleted, HELD with the row): `??1CTCMapwho@@QAE@XZ 00863790 00668ed0`.
- libpk (3 deleted): `?Set@CRange@@QAEXJJ@Z 00c3a950 00c38cd0`; `?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMM@Z 00c3a950 00c2d210`;
  `?Transfer@CTarget_00c118e0@@QAEXPAX0@Z 00c25ff0 00c118e0`.
- unsheathe (1 deleted): `??1CMember_0048afb0@@QAE@XZ 0048afb0 005cc091` (the row calls the landed 0x0048AFB0 Leaf `?ReleaseData@?$CCountedPointer@VCCreatureActionBase@@@@QAEXXZ`; no table line needed).
- Kept (now equal to the target's self; deletable if preferred): `?DeleteData@?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@SIXPAX@Z 007a4120 007a4210`,
  `?DeleteData@?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@SIXPAX@Z 007f3f00 007f3f60`, `?SetTarget@CInterpolatedFloat@@QAEXMM@Z 00c3a950 00c3a970`,
  `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ 005cc091 008ba140`.

## Not done
- libpk: 0x00C38600's self, 0x00C118E0's own name / signature and CAudioParamBlock.h's void* slot parameters are rulings (RULINGS_NEEDED.tsv), not ports.
- Item 5 (H-NFB3-2 0x007713C0; GetDef / PopCurrentSourceDef 0x007719C0, 0x0056D0C0, 0x00771510): not attempted (context).

## Process disclosures
- No gate tool or land_check patched. Agent kit copies only ($A/tools); ppid.sh fixed mid-session (F-NFB7-4).
- Object trees deleted after each run was recorded (runwork lvw_* / census_obj, x/after_*, x/trk_<run>).
