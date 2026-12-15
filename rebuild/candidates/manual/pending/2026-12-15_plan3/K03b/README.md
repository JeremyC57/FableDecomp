# PLAN3 kit K03b: 0x005806C4 is the two-argument CPersistContext::Transfer<EHeroTrainingStatus>, on the shared header (depends on K03)

Staged and gated; nothing landed. This is the dependent kit for K03 (landed at c355879327) and closes n14 Q5-6. It has one landed row, two
tracker moves and one table delete. The row is below 0x00840000. It uses the stub `land_check.sh` and was built with the applied
`respell_batch.py` (tools02c).

## Change
| row | was | now (Ego_r.pdb; engine/EHeroTrainingStatus.h names the address too) |
|---|---|---|
| 0x005806C4 (self) | `?Transfer_long_@CPersistContext@@QAEXPADPAJ@Z` (made up), on a row-local CPersistContext model | `??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@@Z` |
| its call to 0x00580371 | `_PersistHelper_580371@12` (an extern "C" stand-in) | `??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@ABW41@@Z` (K03's self) |

The row now includes the shared `engine/CPersistContext.h`, whose existing opt-ins already declare the overload. It does not modify the
header:
- `FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS` gives the inline two-argument `Transfer(name, value, GetDefaultVal<T>())`;
- `FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY` gives the protected static `GetDefaultVal<T>()` (Ego_r `KI`), which returns a
  `CPersistTraits<T>` local's zero DefaultVal.

The row explicitly instantiates the EHeroTrainingStatus case. Its leaf is byte-equal to HEAD: LEAFEQ, 27 bytes, 1 relocation. VC7.1 also
emits the inline traits ctor and GetDefaultVal as pick-any COMDATs; pk_all reads both as NOADDR.

`reloc_bindings.tsv` gets **1 delete**, `_PersistHelper_580371@12` at 0x00580371. The two PDB spellings are already bound, at 0x00580371
(K03) and at 0x005806C4 (by 0x0057E2F1). `self_symbols.tsv` gets 1 replaced line.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 1 staged source, 0 gained warnings (the row drops its local CPersistContext model) |
| regrade | 1 / 1 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| leaf equality | LEAFEQ PASS 0x005806C4 (27 bytes, 1 relocation, map 2 lines) |
| pk_all | 0 NEQ gained (NOADDR 2) |
| vtgate2 | no vftable |
| strong-definition pre-check | 0 clashes |
| owner link | 0 LNK2005, 0 gained |
| residual-binder census | 0 |
| tracker | 2 moves = EXPECTED_MOVES: 0x00580371 and 0x005806C4 split_fixable -> agree_pdb |

The gate ran at the commit in `logs/GATED_AT.txt` and ended `KIT_K03B_GATES_PASS`. Findings: K03b-1 (the header already had the opt-ins)
and K03b-2 (the row test still models the old stand-in).

## Landing
After K03, which is landed.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh K03b \
      "land: 0x005806C4 is the two-argument CPersistContext::Transfer<EHeroTrainingStatus> on the shared header, closing 0x00580371 (PLAN3 kit K03b)" \
      "PLAN3 N1 K03b (Codex Q5-6, after K03): LEAFEQ 1 / 1, 1 table delete, 2 tracker moves."
