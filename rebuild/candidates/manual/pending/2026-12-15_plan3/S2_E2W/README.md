# Plan 3 kit S2_E2W: thirteen RTTI-named virtual members take their PDB selves in place, and 0x00859D80 loses its last wrong binder (E2 rows from S2_08 to S2_34)

Staged and gated; nothing landed. N2 round 12, PLAN3 family E2, fourth cross-kit batch after S2_E2T / S2_E2U / S2_E2V (KIT_LINES.tsv). Built with
`naming_batch/respell_batch.py` (prep, scripted edits, build) and gated by the shared kit gate (stub `land_check.sh`).
- 13 landed rows change, all at or above 0x00840000. No test changes. No shared header changes (three rows opt into an existing header branch).
- `reloc_bindings.tsv`: 13 adds (each row's PDB self, witnessed by the row) and 1 delete (`?FrameUpdate@CCombatActionBase@@QAEXXZ` at 0x00859D80,
  whose only binder was 0x008F2E00). 14 tracker moves.
- No catalog or label change.
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row is touched. No other pending kit's FILES.tsv
  names these rows (S2_FC8S and S2_MBC checked; both have since landed).
- Gated on origin/FullDecomp b4e363f4de (`logs/GATED_AT.txt`). The run ends with `KIT_S2_E2W_GATES_PASS` (`logs/land_check.log`).

## The change (each row's self, Ego_r.pdb + FableWin.pdb spelling at the RTTI vftable slot; egod_carved has none of them)
As in S2_E2T: the row-local model declares the member virtual with the PDB's access letter. Where the local base model carried a `void* __vftable`
/ `_vptr` word, that word gives way to the implicit vptr (same layout). Bytes and relocations are unchanged (OBJEQ_RENAME, 1 map line per row; 2
for 0x008F2E00; LEAFEQ for 0x00A5B260, whose class model drops its `_vptr` word).

| row | was | now | how |
|---|---|---|---|
| 0x008F2E00 CCreatureAction_DragonFlight::FrameUpdate | `QAEXXZ` | `UAEXXZ` | the local CCombatActionBase's FrameUpdate is declared virtual (its PDB `UAEXXZ`) in place of the `void* __vftable` word; the qualified base call binds `?FrameUpdate@CCombatActionBase@@UAEXXZ` (0x00859D80, PDB) |
| 0x00941550 CAIStateGroup_KidPlayHopscotch::OnActivate | `QAEXXZ` | `MAEXXZ` | the local base declares its virtual destructor in place of `void* __vftable` |
| 0x00927C80 CAIStateGroup_ShopkeeperWatchPlayer::IsRunnable | `QAE_NXZ` | `UAE_NXZ` | `#define FABLE_RETAIL_CAISTATEGROUPBASE` (the header's polymorphic PDB base; the flat view's `__vftable` word would shift the members) |
| 0x00945620 CAIStateGroup_SitForMeal::Cleanup | `QAEXXZ` | `UAEXXZ` | base model already polymorphic |
| 0x00941210 CAIStateGroup_KidWatchHopscotch::IsRunnable | `QAE_NXZ` | `MAE_NXZ` | base model already polymorphic |
| 0x0096A7A0 CAIStateGroup_WhisperRetreat::IsRunnableLeaf | `QAE_NXZ` | `MAE_NXZ` | base model already polymorphic |
| 0x0093AFC0 CAIStateGroup_BanditSitRoundCampfire::OnReplace | `QAEXXZ` | `UAEXXZ` | base model already polymorphic |
| 0x0092A8A0 CAIStateGroup_ApprenticeHero::PracticeSkills | `QAE_NXZ` | `MAE_NXZ` | base model already polymorphic; the members after it stay public |
| 0x009624D0 CAIStateGroup_IceTrollPoundGroundAttack::Update | `QAEXXZ` | `MAEXXZ` | base model already polymorphic |
| 0x00A5B260 CCachedFile::Open | `QAEXABVCWideString@@W4FileAccessType@@K@Z` | `UAE...` | the implicit vptr replaces the `void* _vptr` word at +0x00 |
| 0x009CBC50 CBankFile::GetLastModifiedTime | `QAE?AVCDateAndTime@@ABVCCharString@@@Z` | `MAE...` | the model has no data and `this` is unused |
| 0x00BAD8A0 CEngineInternalPrimitive2DSprite::Update | `QAEXABVCEnginePrimitive@@K@Z` | `UAE...` | `#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED` (the header's polymorphic base, whose Update slot the shell overrides); InterpolationSet is stored as its PDB EEngineInterpolationSet |
| 0x00BCBC00 CEngineInternalPrimitiveSpriteTrail::Update | `QAEXABVCEnginePrimitive@@K@Z` | `UAE...` | the same opt-in |

Each row's `// Leaf:` line is now its full PDB self (five were bare or truncated: 0x00BAD8A0, 0x00BCBC00, 0x0096A7A0, 0x00A5B260, 0x009CBC50; two had
none: 0x008F2E00, 0x0092A8A0), with a `Name fix (PLAN3 S2_E2W ...)` note.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 13 staged sources, 0 gained warnings |
| regrade | 13 / 13 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 12 / 12 (1 map line each, 2 for 0x008F2E00); LEAFEQ PASS 0x00A5B260 (265 bytes, 22 relocations) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained (8 NEQ copies the owners' HEAD objects also have); 0 NEQ_AMBIG in the pk logs |
| vtgate2 | 6 objects with a vftable, 6 OK |
| 6b | 13 row objects, 0 clashes, 0 HEAD debt; no selection change; new-self check: 156 candidate objects read, none defines a new self |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 14 moves, all in EXPECTED_MOVES: 13 rtti_identified -> agree_pdb, 0x00859D80 split_fixable -> agree_pdb; 0 addresses gain a spelling outside it |

Multi-target before/after: no self of the kit is bound at a second address (respell_batch's second-target refusal; 6b's new-self check read 156
objects, 0 definers). 0x00859D80 goes from two spellings (the wrong `QAEXXZ` from 0x008F2E00, the PDB `UAEXXZ` from its self and 0x00865C20) to one.
LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 self-check (not applied at this tip; done by hand)
- NEQ_AMBIG: 0 lines in the 39 pk logs.
- Removed symbols (the 13 old self spellings and `?FrameUpdate@CCombatActionBase@@QAEXXZ`): the census pairs at 0892fbdc83 (respell_batch prep's
  `head_pairs.json`) have no landed object outside the kit that defines or binds any of them; the 93 rows changed since that census (no cache entry)
  include none whose source names both the class and the member; the two commits after the prep base (S2_FC8S, S2_MBC) touch neither. Only the one
  reloc_bindings line the kit deletes held any of them.
- HEAD-debt copies and no-home pick-any copies: 6b reads 0 HEAD debt; pk_all gains no copy.

## T3
- Fixes no T3 line. Adds none (T3_ADD.tsv has only its header).
- Left out, see FINDINGS: 0x0094B740 (S2_E2W-3, needs the next census). The polymorphic-branch route (S2_E2W-1) is the new route for S2_E2V-3 0x00A25470.

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits. It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_E2W \
      "land: thirteen RTTI-named virtual members take their PDB selves in place, and 0x00859D80 loses its last wrong binder (PLAN3 kit S2_E2W)" \
      "PLAN3 N2 S2_E2W: objeq_rename 12 / 12 + leafeq 1, 0 LNK2005, 14 tracker moves (13 rtti_identified -> agree_pdb, 1 split_fixable -> agree_pdb), 13 table adds, 1 delete; no header."
