# Plan 3 kit S2_SIG2: the CV_ChickenKickingScript constructor takes its PDB signature (the row S2_SIG1 held out)

Staged and gated; nothing landed. N2 round 15, kind `signature`. One row, 0x00E62830. It proved in S2_SIG1's build but was held out of that kit
because gate step 7c compared the owner addresses 00e54310 / 00e62830 as numbers (S2_SIG1 FINDINGS S2_SIG1-1). The gate is fixed at c85d4c8b64.
As the coordinator ruled, this gate on the fixed tip counts as the row's one build round.
- 1 landed row changes (0x00E62830, at or above 0x00840000). No header, test, catalog, label or `reloc_bindings.tsv` change. `self_symbols.tsv`: 1 replaced in place.
- No excl10 / K04-K07 / TWO_HOMES address. No other pending kit names this row. No staged `__asm` text.
- Gated on origin/FullDecomp b77b88cdbf, which contains c85d4c8b64 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SIG2_GATES_PASS` (`logs/land_check.log`).

## The change
| row | was | now | evidence |
|---|---|---|---|
| self 0x00E62830 NScript::CV_ChickenKickingScript ctor | `??0CV_ChickenKickingScript@NScript@@QAE@PAXPAVCGameScriptInterface@@@Z` | `??0CV_ChickenKickingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` | Ego_r + FableWin (the same shape as the landed 0x00D006A0 CQ_BanditCampScript ctor) |

The row-local intermediate base's inline constructor takes the same types: `CScriptDataBase* data`, `CGameScriptInterfaceBase& game`, with
`Game(&game)`. Its address-less pick-any copy is emitted under the new parameter types (map-only HAND line; unreached). Bytes are unchanged
(OBJEQ_RENAME, 2 map lines).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 1 staged source, 0 gained warnings |
| tables | none |
| 3d (orphan census) | 1 symbol (the old self), 737 candidate objects, 0 define or reference it |
| 3b (residual binders) | 0 |
| regrade | 1 / 1 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | EQ 5, NOADDR 9, 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 stopping, 1 listed (the address-less CQuestScriptObject ctor copy, unreached), 0 booked |
| vtgate2 | 1 object with a vftable, 1 OK (unchanged) |
| 6b | 0 clashes, 0 HEAD debt; new-self check: 1 new self, 0 definers elsewhere |
| rename equality (7c, fixed tip) | OBJEQ_RENAME PASS (2 map lines) |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0 |
| tracker | 1 move = EXPECTED_MOVES; 0 addresses gain a spelling outside it |

**Tracker moves (1):** 0x00E62830 split_fixable -> agree_pdb.

**Per kind (signature):** this kit passes 1 line, the line S2_SIG1 held. With S2_SIG1 the signature totals are passed 29, failed 10, unopened 54.

Multi-target before/after: 0x00E62830 2 -> 1. LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 1 listed (unreached), 0 booked.
- Orphan census: 1 symbol, 737 candidate objects, 0 definers or referrers.

## T3
Fixes none. Adds none.

No S kit follows: no COMDAT selection changes and no GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits (S2_SIG1 touches different rows).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SIG2 \
      "land: the CV_ChickenKickingScript constructor takes its PDB signature (PLAN3 kit S2_SIG2)" \
      "PLAN3 N2 S2_SIG2: objeq_rename 1, 0 LNK2005, 1 tracker move; no table, header or T3 change."
