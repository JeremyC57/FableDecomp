# Plan 3 kit S2_TSE: eleven GetEvent / GetPBestThing instances move off the *Methods stand-ins onto their header classes (CTCEntityEvents / CThingSearchTools)

Staged and gated; nothing landed. PLAN3 N2 kit S2_TSE: the CThingSearchTools / CTCEntityEvents family, FAMILY_RANK rank 3. It was built
with `naming_batch/respell_batch.py` (tools02b) and gated by the shared kit gate (stub `land_check.sh`).
- 11 landed rows change, all at or above 0x00840000. There are no `reloc_bindings.tsv` changes and 11 tracker moves.
- The shared headers are not edited. Each row turns on a flattened-branch opt-in that engine/CTCEntityEvents.h and
  engine/CThingSearchTools.h already carry.
- No row below 0x00840000 is edited, and no K02 / K02b / n13 address or row is touched.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_TSE_GATES_PASS` (`logs/land_check.log`).

## Rate (PILOT.tsv, 28 family lines at or above 0x00840000)
- **11 PASS, 17 NOT_ATTEMPTED (header first, T3_ADD.tsv).**
- Every self whose declaration the flattened branch already carries passes: 11 / 11.

## Changes
| rows | was | now | proof |
|---|---|---|---|
| 0x008AC7A0, 0x0094F890, 0x00953000, 0x00953090, 0x0095D920, 0x0096BB70: `CTCEntityEvents::GetEvent<E, F>` | member template of the derived stand-in `CTCEntityEventsMethods` | `CTCEntityEvents`'s own const member template (`#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL`, the 0x0096BAC0 form; the list getter becomes a file-static `GetEventList`) | LEAFEQ (S2_TSE-2) |
| 0x009223A0, 0x0093B640, 0x0093F930, 0x00941450, 0x00986D90: `CThingSearchTools::GetPBestThing<F, C, T>` | `CThingSearchToolsMethods`, non-const (`QAE`) | `CThingSearchTools`'s own const member template (`QBE`; `#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_DECL`, the 0x0093F8A0 form) | OBJEQ_RENAME, 1 map line |

0x008AC7A0 also drops the const from its event type: the PDB instance is `GetEvent<NEntityEvents::CEventShotStruck, ...>` (S2_TSE-3).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 11 staged sources, 0 gained warnings |
| regrade | 11 / 11 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 5 / 5; LEAFEQ PASS 6 / 6 (the GetEvent ports, one map line each) |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| strong-definition pre-check | 0 clashes, 0 HEAD debt |
| owner link | 0 LNK2005 (HEAD 0) |
| residual-binder census | 0 |
| tracker | 11 moves, all in EXPECTED_MOVES: split_fixable -> agree_pdb |

## Findings (`FINDINGS.tsv`)
- S2_TSE-1: what the family needs.
- S2_TSE-2: the LEAFEQ proof for the GetEvent ports.
- S2_TSE-3: the const event type.
- S2_TSE-4: the census was run for the 4 uncached owners.
- S2_TSE-5: tools02b predicted every move. FILES.tsv column 4 is still fixed by hand.

## Landing
Independent of the other kits; touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_TSE \
      "land: eleven GetEvent / GetPBestThing instances move off the stand-in subclasses onto CTCEntityEvents and CThingSearchTools (PLAN3 kit S2_TSE)" \
      "PLAN3 N2 S2_TSE: 5 objeq_rename + 6 leafeq, 11 tracker moves, no table change; 17 family lines need header declarations first (T3_ADD)."
