# Plan 3 kit S2_03: nine creature-action, combat, hit and appearance rows take their PDB self spellings in place (S2 rows 0x00860060..0x0087FF60)

Staged and gated; nothing landed. Third S2 sweep kit of PLAN3 N2, the first built with the tools02 batch tool (`naming_batch/respell_batch.py`
prep / build) and gated by the shared kit gate (the stub `land_check.sh`). No row below 0x00840000 is edited; no K02 / K02b / n13 address
or row is touched. 9 landed rows change, 3 `reloc_bindings.tsv` adds, 9 tracker moves. Gated on origin/FullDecomp (`logs/GATED_AT.txt`);
the run ends with `KIT_S2_03_GATES_PASS` (`logs/land_check.log`).

## Rate (PILOT.tsv, 38 addresses)
- **9 PASS, 14 HELD (4 of them the CTools header port), 9 LEFT (STLport, N1), 6 NOT_ATTEMPTED (header_test_first).**
- respell_existing_model route: **9 / 29 = 31 %**; without the 9 STLport lines (N1's family): **9 / 20 = 45 %**. S2_01 9 / 13, S2_02 6 / 11.
- Whole kit: 9 / 38 = 24 %.
- The drop against the pilots comes from the class model: 11 of the 20 non-STL respell lines need a class the row does not model
  (CThing -> CBaseObject upcast, CCreatureActionBase base, a vptr the donor header stores as data, a nested class of a headered class)
  or a pick-any owner first. PLAN3's route column marked four of them respell_existing_model although their binder models a headered class
  (S2_03-2).

## Changes (each proven against HEAD)
| row | was | now (Ego_r + FableWin) | proof |
|---|---|---|---|
| 0x00860060 CCreatureAction_GetOutOfBed ctor | `(CThingCreatureBase*, CThing*, const CCharString&)` | references; callees take `&owner` / `&bed` | OBJEQ_RENAME 1 line |
| 0x008678B0 CCombatAction_GenericStrikeResponseBase ctor | `CThingCreatureBase*` | `CThingCreatureBase&` | OBJEQ_RENAME 1 line |
| 0x0087E7A0 CCreatureAction_StabbedToDeath ctor | `CThingCreatureBase*` | `CThingCreatureBase&` | OBJEQ_RENAME 1 line |
| 0x0087FDF0 CCombatAction_StabThing ctor | `(CThingCreatureBase*, CThing*)` | references | OBJEQ_RENAME 1 line |
| 0x0087FF60 CHitParameters ctor | `struct CHitLocation*` (global stand-in) | `NHitLocations::CHitLocation*` (namespace forward declaration) | OBJEQ_RENAME 1 line |
| 0x0086B6D0 CRandomAppearanceMorph::TransferBinaryOut | `(CDataOutputStream*)` | `(CDataOutputStream&) const` | LEAFEQ 310 bytes / 13 relocations |
| 0x00865B30 ...KnockdownRecoverBase::IsToEvadeAllHits | `unsigned char __fastcall (void*)` stand-in | `virtual bool () const`; member CanBeHit (Ego_r name, retail +0x114) | OBJEQ_RENAME 1 line |
| 0x00865E70 ...GenericStrikeResponseBase::IsOverrideableByActionOfSamePriority | `QBE` | `virtual` (`UBE`, RTTI slot) | OBJEQ_RENAME 1 line |
| 0x00866D80 ...KnockdownRecoverBase::FrameUpdate | `QAE` | `virtual` (`UAE`, RTTI slot) | OBJEQ_RENAME 1 line |

Every row gets its full `// Leaf:` line (S2_02-5); `SELF_SYMBOLS.tsv` replaces the nine self lines; `RENAMED.tsv` feeds the old selves to
the census (0 residual binders). 0x00865B30's body is `return CanBeHit ? false : true;`: `!CanBeHit` and `== 0` zero eax first (measured).

`reloc_bindings.tsv`: 3 adds, the three rtti_identified selves' PDB spellings bound by their own rows (0x00865B30, 0x00865E70, 0x00866D80).

## Gates (`logs/land_check.log`, shared kit gate)
| gate | result |
|---|---|
| header policy (0e / 1e) | 9 staged sources, 0 gained warnings (`logs/HDR_GATE.txt`); all nine are HDR_AS_HEAD rows |
| regrade | 9 / 9 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename / leaf equality | OBJEQ_RENAME PASS 8 / 8; LEAFEQ PASS 0x0086B6D0 |
| pk_all | 0 NEQ gained |
| vtgate2 | 5 objects, 5 OK |
| strong-definition pre-check | 9 objects, 3 self hits compiled, 0 clashes (`logs/STRONGDEF.txt`) |
| owner link | 9 owner objects: 0 LNK2005 (HEAD 0), 0 gained |
| residual-binder census | 0 |
| tracker | 9 moves, all in EXPECTED_MOVES.tsv: 6 split_fixable -> agree_pdb, 3 rtti_identified -> agree_pdb |

## Booked (`T3_ADD.tsv`)
- 0x00875550: the NCameraModes::CTools header port (0x00874F80 / 0x008751D0 / 0x00875550 / 0x00877160).
- 0x00867F60: GetComponent<CAnimComponentFollowingOnAnimFilter> home to the pick-any form (unblocks the 0x008664F0 binder line).
- 0x00860560: the AssignCreatureToTask generated family needs the CThing hierarchy.

## Findings (`FINDINGS.tsv`)
S2_03-1 tracker moves the rtti_identified selves (the tool predicted none); S2_03-2 the CTools items are header ports; S2_03-3 the
AssignCreatureToTask family; S2_03-4 0x00867F60 needs the pick-any owner; S2_03-5 0x0086DEB0; S2_03-6 a stale "no header" comment in
0x0087FF60, corrected; S2_03-7 the nine tests are model-only and pass unchanged.

## Landing
Independent of the other kits; touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_03 \
      "land: nine creature-action, combat, hit and appearance rows take their PDB self spellings in place (PLAN3 kit S2_03)" \
      "PLAN3 N2 S2_03: objeq_rename 8 / 8 + leafeq 1, 0 LNK2005, 9 tracker moves, 3 table adds; 20 held / left, 9 header-first."
