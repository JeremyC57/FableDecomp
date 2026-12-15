# PLAN3 kit V01: twelve rtti_conflict vftables take their RTTI / PDB class in place, with eight NCreatureMode constructors and their factories

Staged and gated on e69ec8da94 (tools02h applied; `logs/GATED_AT.txt`): `KIT_V01_GATES_PASS`. Nothing landed. This is the clean bucket of the `??_7` rtti_conflict family that the 3d3ab88ad4 census (1b4593eee4)
moved out of agree_std. No class here has a shared header, so each row-local model is respelt in place onto the class its RTTI type
descriptor names, in the exact Ego_r.pdb / FableWin.pdb spelling. No row gains a local model.

The whole family is bucketed in `TRIAGE_VFT.tsv`: 62 rtti_conflict, 59 agree_unverified and 11 standin vftables.

The kit was built with `respell_batch.py prep/build` (`KIT.tsv`, plus `HAND.tsv` for the in-object inline ctor and placeholder renames)
in the worktree, with tools02h applied and `FABLE_ROOT` exported after `env.sh` (V01-2). Its tracker cross-check matches (29 moves), and
the shared table's sha1 is unchanged (`logs/respell_batch_build.log`). The gate log starts with the `FABLE_ROOT` echo
(`logs/land_check.log`).

## Rows (20, in place)
| vftable | RTTI class (was) | rows |
|---|---|---|
| 0x012398F8 | `NTCMessages::CMessageBase` (was global `CMessageBase`) | 0x004C6FB0, the ctor `??0CMessageBase@NTCMessages@@QAE@XZ` |
| 0x01267758, 0x012677CC, 0x01267908, 0x01267A14, 0x01268064, 0x0126816C, 0x01268270, 0x012682EC | `NCreatureMode::CModeAttracted / CModeCheering / CModeCook / CModeUnderwater / CModeEatingAtTable / CModeDrunk / CModeRollAround / CModeSummonerDie` (was global, ctor `(CThing*)`) | the ctors 0x0073F170, 0x0073F310, 0x0073F720, 0x0073FA60, 0x00740DD0, 0x00741110, 0x007414C0, 0x00741660 take `??0CModeX@NCreatureMode@@QAE@AAVCThing@@@Z` |
| (factories) | | 0x00742550, 0x00742590, 0x00742630, 0x007426B0, 0x00742B20, 0x00742BA0, 0x00742C40, 0x00742C80 take `?Alloc@CModeX@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` |
| 0x0122ED8C | `CParticleEnvironmentInteraction` (was the made-up `CGameEnvironmentInteraction`) | 0x004174F1 `CMainGameComponent::InitParticleEngine` (inline ctor `(const CWorld&)`, member `PWorld`) |
| 0x0125C1CC | `NEntityEvents::CEventCutSceneAnimEvent` (was the made-up `CEventCutScene`) | 0x00694020 `CCreatureActionBase::FrameUpdate` (member `EventName`) |
| 0x01277874 | `NEntityEvents::CEventAttackedWithFlourishWithoutHittingAnything` (was the made-up `CEventMissedStrike`) | 0x0087CB10 |

**Evidence per class.** Two sources each: the RTTI type descriptor at the vftable (`rebuild/manifest/rtti-vtables.tsv`), and the
`??_7` / `??0` names in Ego_r.pdb and FableWin.pdb.

**Evidence for the factories.** The PDB static member, which RegisterModes 0x0073B130 (landed) already binds. The factories take the
NF462 form of the landed precedents 0x0073EBE0 / 0x0073A130: the class derives from its RTTI direct base `CModeStandBase`
(`rtti_bases.tsv`), on the shared `engine/CModeStandBase.h` over the containers-free `engine/CTCCreatureModeManager.h`.

**Left out on purpose:**
- the RTTI classes that a shared header defines (bucket A_header, 22): these need header ports;
- the anonymous-namespace Kraken / Summoner family (11): the callers carry three different `?A0x` hashes, so it needs a one-TU family kit
  with a two-root gate;
- CModeBerserk, which is in `CModeStandBase.h`;
- CModeCarryingWeaponStand, whose base `CModeCarryingStandBase` has no header yet;
- the NTCMessages::CMessageOnMorphChanged pair 0x0071B800 / 0x0071E130 (vftable 0x01265BB0). Its rename turns a strong-v-pick-any
  ctor pair into a new 6b self clash (V01-5). It is booked in T3_ADD for a kit that also fixes 0x0071B800's selection.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 20 sources, 0 gained warnings (11 rows HDR_AS_HEAD; 3 notes in HDR_GATE.txt) |
| rename / leaf equality | OBJEQ_RENAME for 11 rows, LEAFEQ for 9 (the self plus its vftable map line) |
| regrade | 20 / 20 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained |
| vtgate2 | 12 owners as recorded in VT_ACCEPT.tsv (`logs/vt_*.expected`). At HEAD they were BAD with "retail vftable not found", because of the stand-in name. Now they are BAD against the retail table (short tables, placeholder `v00` slots). The rename reveals this debt; it does not add it |
| 6b | 0 clashes |
| owner link 7b | 20 owner objects: 0 LNK2005 lines (HEAD 0), 0 gained |
| residual census | 0 |
| tracker | 29 moves = EXPECTED_MOVES.tsv (12 rtti_conflict -> agree_pdb, 8 agree_unverified -> agree_pdb, 1 agree_descriptive -> agree_pdb, 8 split_fixable -> agree_pdb) |

**Tables.** 41 `reloc_bindings.tsv` lines:
- 20 deletes: every binder of the old spelling is respelt;
- 21 adds: the PDB spellings.

The factory selves need no add, because 0x0073B130 already binds them.

## T3 (T3_ADD.tsv, 10 lines)
- The eight constructor rows keep their local stand-in base `CBase_00861e00` (CModeStandBase). They also keep local CAnimFilterOfGroup /
  CCRC / CCharString models where shared headers exist. Each needs a header port.
- 0x0071B800 needs the selection fix (with the CMessageOnMorphChanged respell; it must pass tools02g's 6b).
- 0x0071E130 needs its CTCHeroMorph / CThing header port.

## Findings (FINDINGS.tsv)
- V01-1: 0x00419300 is slot 0 of CParticleEnvironmentInteraction's vftable but is named `??_GCAEnvironmentInteraction@@UAEPAXI@Z`,
  the same name as 0x00415D10.
- V01-2: the env.sh `FABLE_ROOT` trap (tools02h).
- V01-3: the family triage (TRIAGE_VFT.tsv).
- V01-4: the other Alloc stand-ins of the 18-body batch.
- V01-5: why the CMessageOnMorphChanged pair is left out.

## Landing
Independent of the other pending kits. It touches no GetSubDef / GetDef row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh V01 \
      "land: twelve vftables, eight NCreatureMode constructors and their factories take their RTTI / PDB class spellings in place (plan 3 kit V01)" \
      "PLAN3 V01: 20 rows, objeq_rename / LEAFEQ proofs, 0 LNK2005 gained, 41 table lines, 29 tracker moves."
