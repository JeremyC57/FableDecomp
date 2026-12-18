# CXD_C8_Coda3DSource_1

Base: a78fbce8c929168eb02719513df3b2e7774babb8

## Scope

Seven CODEX naming decisions cover six split_unknown records and one standin. Three more records remain unnamed. LEFT.tsv also records the three names that failed a linker precheck. The pending check passed for seven decisions against 27 ledger lines. The reservation check returned RESERVED_OK. No staged files or header claims.

## Evidence

GameCODA 2.10 CODAApi.lib, Release/Coda3DSource.obj, matches the following retail Fable.exe functions. For the static gain conversion I checked the two relocation targets separately. The member functions have no relocation differences. DECISIONS.tsv records the exact names and arguments.

| Address | Section | Bytes | Function |
|---|---|---|---|
| 00c40f50 | 22 | 64 | sal_gainToLevel |
| 00c41440 | 93 | 42 | CCoda3DSource::SetMaxDistance |
| 00c41530 | 103 | 31 | CCoda3DSource::SetConeInner |
| 00c415a0 | 109 | 31 | CCoda3DSource::SetDirect |
| 00c415c0 | 111 | 31 | CCoda3DSource::SetDirectHF |
| 00c41e40 | 166 | 368 | CCoda3DSource::SetEnvFxParams |

RandomBelow at 00c42a20 is a descriptive name. The shuffle bag at 00c42a70 calls the scaler with a half-open upper bound. That caller is in B's PILOT_CGROUPS.part2.tsv and needs a coordinated respell.

## Application limits

A scratch trial of the five names other than SetMaxDistance and RandomBelow passed six whole-object comparisons at catalog flags. The remaining caller at 00c4ea30 passed leaf equality for 1,182 bytes and 35 relocations. The five portable tests passed.

The outside-emitter census examined 24 objects. The landed 00c41c40 object already emits SetConeInner, SetDirect and SetDirectHF from engine/CCoda3DSource.h. For each member comdat_cmp showed identical bytes and no relocations, with COMDAT selection 1 for the trial and 2 for the landed inline. These three would violate step 6b. They leave only two unaffected changes, below the five-move threshold. The sal_gainToLevel duplicate in 00c41fb0 is file-local (COFF storage class 3).

The 00c34050 wrapper currently passes a Boolean to SetMaxDistance. Reconcile its complete signature with the float API before changing that call. The two level-to-gain copies already have homonyms elsewhere, and the array access at 00c42ac0 has incompatible apparent template arguments.
