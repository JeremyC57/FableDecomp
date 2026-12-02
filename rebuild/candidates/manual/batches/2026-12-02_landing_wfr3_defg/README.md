# wfr3 landing (2026-12-02): header item F-WH4-DEFS-5, unit wh5a_defg (10 rows, 10 naming moves)

Hand-back: `pending/2026-12-01_wfr3_handback/DEFG/` (wfh5 unit wh5a_defg).

## Headers

Four add-only declaration-only opt-ins declare the Transfer / Copy / GetSizeofClass overrides; asserts are pinned:
- FABLE_RETAIL_CCARRYINGDEF_VIRTUAL_DECLS (engine/CCarryingDef.h);
- FABLE_RETAIL_CCREATUREMODEDEF_VIRTUAL_DECLS (engine/CCreatureModeDef.h);
- FABLE_RETAIL_CPARTICLEATTACHERDEF_VIRTUAL_DECLS (engine/CParticleAttacherDef.h);
- FABLE_RETAIL_CSKELETALMORPHDEF_VIRTUAL_DECLS (engine/CSkeletalMorphDef.h).

engine/CKrakenDef.h is unchanged.

## Rows (5 owner + Option S thin pairs)

- **Owners:** implicit ctors 0x004DD8FF CCarryingDef, 0x004DE7DC CCreatureModeDef, 0x004E0B9C CParticleAttacherDef and 0x004E2895 CSkeletalMorphDef, emitted through the RN-WN3A-3 harness. 0x004DEF86 is the declared CKrakenDef ctor.
- **Thin rows:** 0x004DFE78, 0x004E0B61, 0x004E2B10, 0x004E3DEF and 0x004E13C3 are respelled to the PDB `??_G<Class>@@UAEPAXI@Z`. Ego_d carved or FableWin, one PDB set each.

## Moves

- Five thin rows: rtti_identified -> agree_pdb.
- Destructors 0x004DFE94, 0x004E0B7D, 0x004E2B2C, 0x004E3E0B and 0x004E13DF: split_fixable -> agree_pdb.
- agree_pdb is now 32,955.

## Debt

- **D-WH5A-DEFG-5:** owner 0x004DEF86 and thin row 0x004E13C3 both define ??0CKrakenDef strongly (user-written ctor). This is the landed Option S form of 0x00B2AB10 / 0x0044F65A; the owners-only link adds 0.
- **D-WH5A-DEFG-6:** CKrakenDef sizeof 120 -> 124 (truncated HEAD stub; retail GetSizeofClass returns 124).
- **D-WH5A-DEFG-4:** 5 slot pairs whose target self is a stand-in are withheld (R527-1).
- **D-WH5A-DEFG-2 / -3:** standalone tests.

## Bookkeeping

- T3: 5 lines pulled and restored.
- prep.py pulled nf359 0x0044F71B instead of 0x0044C1BB after a line shift. That was harmless (restored), and prep.py now requires the column-2 address before taking a line by number.
- HEADER_QUEUE F-WH4-DEFS-5 marked done.

## Gates

- land_all OK: lander 10/10; tracker exactly 10 moves; pk 0 NEQ; witness control 25/25 (15 through a slot).
- purity genuine.
- multi-target lines 21 -> 21.
- Verifier: landable, may_land all ten rows.
