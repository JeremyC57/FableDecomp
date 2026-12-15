# PLAN3 kit K07: n06's access leftovers, 8 rows respelt in place (access, const and virtual letters; 9 addresses close)

Staged and gated; nothing landed. This is the N1 hand kit for n06's `left` access lines (PLAN3 B1_fixable_access). It has 36 kit
addresses, of which 0x00A249A0 (o07) and 0x0081FA90 / 0x00820100 were already agree_pdb at HEAD, plus the 0x00A63DB0 self line this kit
adds. It was built with the applied `respell_batch.py` (`--auto` letters-only edits, then hand edits) and gated by the shared kit gate (stub
`land_check.sh`). Some rows are above 0x00840000, which K kits may cross; no S2 kit row and no K02 / K02b / n13 row is touched.
8 landed rows change. `reloc_bindings.tsv` gets 12 lines (6 deletes, 1 rewitness, 5 adds) and there are 9 tracker moves.

Revised for the S2_CST-2 rule: every landed binder of each respelt self was compiled at HEAD. The binders that only reference a new self
(0x008728C0, 0x009AE7C0) are in `OWNER_DEFINERS.txt` and are linked by step 7b. 0x00560D00 defines the new UpdateTransaction spelling
strongly (a same-TU stand-in body, COMDAT NoDuplicates), so the UpdateTransaction family of 6 rows is dropped and booked (K07-8).

## Changes (each proven by objeq_rename against HEAD; every new spelling is in Ego_r + FableWin)
| was | now | rows |
|---|---|---|
| `?FrameUpdate@CCombatActionBase@@QAEXXZ` | `?FrameUpdate@CCombatActionBase@@UAEXXZ` | 0x00866D80, 0x008C67A0 |
| `?UpdateCageRadius@CStringAndCageBase@NCameraModes@@QBE_NAAVC3DVector@@@Z` | `?UpdateCageRadius@CStringAndCageBase@NCameraModes@@ABE_NAAVC3DVector@@@Z` | 0x00871D50 |
| `?FrameUpdate@CCreatureAction_TrollThrowProjectile@@QAEXXZ` | `?FrameUpdate@CCreatureAction_TrollThrowProjectile@@UAEXXZ` | 0x008C67A0 |
| `?CompileSubDefinition@CDefinitionManager@@QAEXVCCharString@@ABV2@J@Z` | `?CompileSubDefinition@CDefinitionManager@@IAEXVCCharString@@ABV2@J@Z` | 0x009AE150 |
| `?ReadFromParserAsBool@CGenericVarRef@@QAE_NAAVCStringParser@@@Z` | `?ReadFromParserAsBool@CGenericVarRef@@AAE_NAAVCStringParser@@@Z` | 0x00A63DB0, 0x00A63FC0 |
| `?ReadFromParserAsSLONG@CGenericVarRef@@QAE_NAAVCStringParser@@@Z` | `?ReadFromParserAsSLONG@CGenericVarRef@@AAE_NAAVCStringParser@@@Z` | 0x00A63FC0 |
| `?ReadFromParserAsFloat@CGenericVarRef@@QAE_NAAVCStringParser@@@Z` | `?ReadFromParserAsFloat@CGenericVarRef@@AAE_NAAVCStringParser@@@Z` | 0x00A63FC0 |
| `?ReadFromParserAsString@CGenericVarRef@@QAE_NAAVCStringParser@@@Z` | `?ReadFromParserAsString@CGenericVarRef@@AAE_NAAVCStringParser@@@Z` | 0x00A63FC0 |
| `?DatabaseSerialise@CPSCSplineBase@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@2@@Z` | `?DatabaseSerialise@CPSCSplineBase@NParticleEngine@@UAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@2@@Z` | 0x00B1B2E0 |
| `?FrameEnd@CEnginePrimitiveManager@@QAEXXZ` | `?FrameEnd@CEnginePrimitiveManager@@UAEXXZ` | 0x00B47980 |

How each was edited:
- the letters-only edits were made by the tool;
- the four CGenericVarRef::ReadFromParserAs* members, Bool included, become private (AAE) on both of their rows' local models;
- the base calls CCombatActionBase::FrameUpdate, CEnginePrimitiveManager::FrameEnd and CPSCSplineBase::DatabaseSerialise become virtual
  (UAE) on the owners' local models, where the call is qualified (direct) and no vtable is emitted;
- 0x008C67A0's own FrameUpdate follows its base and becomes UAE (a HAND self line).

Moves (9): 0x00871D50 split_fixable -> agree_pdb, 0x008C67A0 rtti_identified -> agree_pdb, 0x009AE150 split_fixable -> agree_pdb, 0x00A63CC0 split_fixable -> agree_pdb, 0x00A63D20 split_fixable -> agree_pdb, 0x00A63DB0 agree_unverified -> agree_pdb, 0x00A63EE0 split_fixable -> agree_pdb, 0x00B22670 split_fixable -> agree_pdb, 0x00BACDA0 split_fixable -> agree_pdb.

## Left (`LEFT.tsv`, `FINDINGS.tsv` K07-1..8, `T3_ADD.tsv`)
- **K07-1**, 10 self-const lines (QAE -> QBE / IBE): the const self does not compile on the row-local models, which have no const helper
  overloads. Each is a model cascade.
- **K07-2**, 6 virtual lines whose owner TU emits the class's vtable (a ctor, an inline ctor or an inline dtor). The added slot changes the
  emitted table, so objeq fails. They need the full retail vtable model, gated by vtgate2.
- **K07-3:** 0x007DA360 / 0x008F2E00 (hand). 0x008F1D40 needs v01..v08 on its local CTCTavernGame model, a headered class, so it goes to T3.
- **K07-4**, 3 callee access edits that break their callers: friend with proof, or a header opt-in.
- **K07-5:** 0x009C7D90 / 0x009C8250. CTextEntry::Sizeof is QBE in both PDBs, and CResource has no Sizeof. The self passes, but it is
  held until the ctor 0x009C8250 is ported.
- **K07-6:** the private Bool pair.
- **K07-7:** a respell_batch prediction gap, for tools02d.
- **K07-8:** the UpdateTransaction family (0x0055FB80 and binders 0x00561450, 0x005615C0, 0x00561980, 0x00561DC0, 0x005621B0).
  0x00560D00 holds a strong same-TU copy of the PDB spelling, so the home's respell would be a real LNK2005. It needs an owner port of
  0x00560D00 first (T3).
- T3: 0x0082E0E0. `engine/CThingBuilding.h` declares GetIsAvailableForResidency const, but both PDBs spell it non-const.
- T3: 0x005EB9E0 (CTCTavernGame::FrameUpdate, via 0x008F1D40).
- T3: 0x0055FB80 (owner port of 0x00560D00, K07-8).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 8 staged sources, 0 gained warnings, 0 notes |
| regrade | 8 / 8 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 8 / 8 |
| pk_all | 0 NEQ gained (the owners' HEAD objects have the same 1 NEQ copy) |
| vtgate2 | no objects with a vftable |
| strong-definition pre-check | 0 clashes |
| owner link (7b, 8 owner objects + 2 binders as definers) | 0 LNK2005 lines at HEAD and in the kit, 0 gained |
| residual-binder census | 0 |
| tracker | 9 moves = EXPECTED_MOVES |
| T3 | 3 lines |

Gated at the commit in `logs/GATED_AT.txt`: `KIT_K07_GATES_PASS`.

Rate against PLAN3 (about 20 of 35): **9 addresses close**. The const and vtable-emitting shapes and the UpdateTransaction owner port are the remainder.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh K07 \
      "land: n06's access leftovers, 8 rows take their PDB access, const and virtual letters in place (PLAN3 kit K07)" \
      "PLAN3 N1 K07: objeq_rename 8 / 8, 12 table lines, 9 tracker moves; S2_CST-2 binders linked; const-cascade, vtable-emitting and UpdateTransaction lines booked."
