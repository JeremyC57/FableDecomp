# PLAN3 kit K03: the CPersistContext::Transfer instance at 0x00580371 is EHeroTrainingStatus, with its callee and wrapper vtable (Codex Q5-6)

Staged and gated; nothing landed. This is the N1 identity kit for the Codex Q5 remainder, which n14 verified from the exe and did not build.
It has one landed row, one tracker move and four table lines. Every row is below 0x00840000. It uses the stub `land_check.sh` and was built
with the applied `respell_batch.py`.

## The identity
0x00580371 is the three-argument `CPersistContext::Transfer<T>(const char*, T&, const T&)` for **T = EHeroTrainingStatus**. The landed row
had it as the CDefIndex instance, which is 0x005CC1E8, a byte-identical body in another module. The evidence:
- **RTTI of the stored table.** n14 read retail's RTTI for 0x0124F2F4, the wrapper vtable this row stores: it is
  `.?AV?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@`. The CDefIndex wrapper vtable is 0x01253F18.
- **vtgate2.** The new object resolves its `??_7` to 0x0124F2F4, whose slot 0x0057F95E sits beside this row. HEAD resolved 0x01253F18,
  whose slot 0x005CBEBA sits beside 0x005CC1E8.
- **PDB names.** Ego_r.pdb has `??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@ABW41@@Z` and
  `?TransferBinaryIn@?$CPersistTraits@W4EHeroTrainingStatus@@@@QAEXAAVCMemoryDataInputStream@@AAW4EHeroTrainingStatus@@@Z`. The second is
  already bound at 0x004DDF0C by 0x004DDECB. `engine/EHeroTrainingStatus.h` names the two-argument overload at 0x005806C4.

| address | was | now |
|---|---|---|
| 0x00580371 (self) | `??$Transfer@VCDefIndex@@@CPersistContext@@QAEXPBDAAVCDefIndex@@ABV1@@Z` | `??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@ABW41@@Z` |
| 0x004DDF0C (callee) | `?TransferBinaryIn_004ddf0c@?$CPersistTraits@VCDefIndex@@@@QAEXPAVCDataInputStream@@AAVCDefIndex@@@Z` (made up) | `?TransferBinaryIn@?$CPersistTraits@W4EHeroTrainingStatus@@@@QAEXAAVCMemoryDataInputStream@@AAW4EHeroTrainingStatus@@@Z` |
| 0x0124F2F4 (vtable) | `??_7?$CPersistContext_TransferableComponent@VCDefIndex@@@@6B@` | `??_7?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@6B@` |

The row keeps its own CPersistContext model and only changes existing members:
- the load stream is the PDB `CMemoryDataInputStream* PLoadStream`, and the save stream is named `PSaveStream`;
- the traits callee takes its PDB arguments;
- `T` comes from the shared `engine/EHeroTrainingStatus.h`.

The inline wrapper ctor and the `TransferIn` slot reference follow the template argument. They are HAND map-only lines with no retail target.

## Not in this kit (`FINDINGS.tsv`, `T3_ADD.tsv`)
- **0x005806C4**, the two-argument overload, now the made-up `?Transfer_long_` calling a `_PersistHelper_580371@12` stand-in. It needs
  the two-argument template and `GetDefaultVal` declared, and its local CPersistContext model has neither. Adding them there is the n13
  shape, so it waits for a `engine/CPersistContext.h` opt-in (T3). The proposed source is in `logs/005806c4.proposed.cpp`; it is
  LEAFEQ-equal to HEAD.
  - Until then 0x00580371 stays split_fixable: the right self, plus that binder's placeholder.
  - With the opt-in, 0x00580371 and 0x005806C4 both move to agree_pdb.
- **Q5-7** (0x006F9240 self on NAnimationEvents::CManager; 0x006F9820 STLport vector) and **Q5-2** (0x004B1720 nested
  CQuestManager::CBoast): header or STL ports (T3).
- **Q5-1** (for_each STLport spelling), **Q5-3** (CCountedPointer model), **Q5-4** (no-RTTI libpk class) and **Q5-5** (temporary still
  unlocated): findings only, each with its next step.
- **K03-2:** the tracker read 0x0124F2F4 as agree_pdb under the wrong `??_7`, because the CDefIndex table name is a PDB name too.

## Gates (`logs/land_check.log`, shared kit gate)
| gate | result |
|---|---|
| header policy | 1 staged source, 0 gained warnings, 0 notes |
| regrade | 1 / 1 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 0x00580371 (5 map lines) |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 object, BAD as at HEAD; it differs only by the table it resolves (VT_ACCEPT.tsv, `logs/vt_00580371.expected`; HEAD's in `logs/vt_00580371.head.txt`) |
| strong-definition pre-check | 0 clashes |
| owner link | 0 LNK2005, 0 gained |
| residual-binder census | 0 |
| tracker | 1 move = EXPECTED_MOVES: 0x004DDF0C split_fixable -> agree_pdb |
| T3 | 4 lines (T3_ADD.tsv) |

`reloc_bindings.tsv` changes:
- 2 deletes: the CDefIndex vtable at 0x0124F2F4 and the made-up TransferBinaryIn at 0x004DDF0C;
- 2 adds: the EHeroTrainingStatus self at 0x00580371 and its vtable at 0x0124F2F4.

`self_symbols.tsv` gets 1 replaced line. The gate ran at the commit in `logs/GATED_AT.txt` and ended `KIT_K03_GATES_PASS`.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh K03 \
      "land: the CPersistContext::Transfer instance 0x00580371 takes its EHeroTrainingStatus identity, with its binary-read callee and wrapper vtable (PLAN3 kit K03)" \
      "PLAN3 N1 K03 (Codex Q5-6): objeq_rename 1 / 1, 2 table deletes + 2 adds, 1 tracker move; 0x005806C4 and the other Q5 lines booked."
