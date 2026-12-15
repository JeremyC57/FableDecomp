# Plan 3 kit S2_01: the S2 pilot, ten owner rows at or above 0x00840000

Staged and gated; nothing landed. This is the PLAN3 N2 pilot: S2 row-range work on owner rows at 0x00840000 and above (no row below it
is edited). It respells landed rows onto their PDB / RTTI spellings in place. One respell exposed a link clash, so one more landed row
(0x0084B7C0) moves to the pick-any owner form. The kit changes 11 landed rows and 1 test, deletes 4 `reloc_bindings.tsv` lines and makes 11
tracker moves. Gated by `land_check.sh` on origin/FullDecomp (`logs/GATED_AT.txt`). A passing run ends with `ADV_S2_01_GATES_PASS`
(`logs/land_check.log`).

## Pilot rate (PILOT.tsv, 16 items)
**10 PASS, 4 HELD, 2 LEFT: 10 / 16 = 62.5 %**, against PLAN3's estimate of 5 to 10 of 16 (30 to 60 %), so at the top of the range.
Without the item that needed an owner port (01275760: 0x00848DB0 plus 0x0084B7C0) the plain respell yield is **9 / 15 = 60 %**.

| kind | pass / items | held / left |
|---|---|---|
| signature | 4 / 6 | 00843840 HELD (needs a CThingAICreature port); 0084ba50 LEFT (STLport, N1) |
| letters_virtual | 4 / 5 | 0084c4e0 HELD (Clone needs the CCreatureActionBase port) |
| vft_std | 2 / 2 | |
| other | 0 / 1 | 005fa740 HELD (a self port onto the shared header) |
| classmove | 0 / 1 | 00845ce0's DropWeapon item HELD (needs an add-only header opt-in first) |
| alias | 0 / 1 | 00841a70 LEFT (STLport, N1) |

| route | pass / items |
|---|---|
| respell_existing_model | 9 / 13 (2 HELD, 2 LEFT) |
| respell_existing_model + owner_port | 1 / 1 (01275760: 0x00848DB0 with the 0x0084B7C0 owner) |
| header_test_first | 0 / 2 (both HELD: each needs a header round first) |

The respell route is cheap and reliable when the row's model already has the class. The failures come from three causes: a missing
shared-header member, a model that lacks the base class, and STLport template arguments.

## Changes
| row | change | proof |
|---|---|---|
| 0x00845CE0 | AddThingNotSolidTo(const CThing*) | OBJEQ_RENAME 1 line |
| 0x00845270 | CEventShownItem(CThing&, CThing&); the call passes `*PCreature, *item`; the test is respelt | OBJEQ_RENAME 1 line |
| 0x00848DB0 | the local CModeSleepBed moves into `namespace NCreatureMode` (RTTI .?AVCModeSleepBed@NCreatureMode@@ at 0x01275760); its in-class ctor takes (CThing&, name, group) in retail's order, and its COMDAT is EQ to retail 0x0084B7C0 | LEAFEQ 343 bytes / 16 relocations (4 map lines + leaf) |
| 0x0084B7C0 (owner port) | the constructor becomes the class's inline on the shared CTCCreatureModeManager::CModeBase (FABLE_RETAIL_CMODEBASE_CTOR; was a local CModeBase(CThing*) stand-in), plus r25's placement-new helper (`Fidelity: scaffolding`); `virtual ~CModeSleepBed();` is declared so the object emits no copy of landed 0x0084B840's destructor | comdat_cmp IDENTICAL with 0x00848DB0's copy; LEAFEQ 59 bytes / 4 relocations v HEAD (map: the CModeBase ctor) |
| 0x0084FC20 | the local CSubComponentBase moves into `namespace NCameraModes` (RTTI); self `??_GCSubComponentBase@NCameraModes@@UAEPAXI@Z` | OBJEQ_RENAME 4 lines |
| 0x008425E0, 0x00842EC0 | constructors and the base-ctor call take references (PDB signatures); 0x00842EC0 also calls the animation lookup 0x006924B0 by its PDB name `CCreatureActionBase::GetRandomAnimFromName` (protected static, the table's spelling; was the free stand-in `GetAnimationEntry`) | OBJEQ_RENAME 2 lines / 3 lines |
| 0x00842BC0, 0x00848730, 0x0084A350, 0x0084A4A0 | `virtual` (RTTI slots; UAE in the PDB sets) | OBJEQ_RENAME 1 line each |

Why 0x0084B7C0 is in the kit: retail 0x00848DB0 never calls 0x0084B7C0. It expands the constructor (direct calls 0x0073EAC0 / 0x0073E8F0 /
0x0099EC30 and the vtable store), so 0x0084B7C0 is the out-of-line copy of an inline. Once 0x00848DB0's class took its RTTI name, both
objects defined `??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@1@Z`: the strong landed one against a pick-any copy, which
is a new LNK2005. Only these two rows emit that symbol (every CModeSleepBed row compiled and checked with defs).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| regrade | 11 / 11 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf). The 10 HDR_AS_HEAD.txt rows gain no warning over a HEAD run of the same verifier (`logs/HDR_AS_HEAD_warnings_head.txt` v `_kit.txt`). The first kit run showed one gained RELOC_NAME on 0x00842EC0 (the GetAnimationEntry stand-in, hidden at HEAD behind its LEAF_MISMATCH), so the callee was respelt to its PDB name |
| rename / leaf equality | OBJEQ_RENAME PASS for 9 rows; LEAFEQ PASS for 0x00848DB0 and 0x0084B7C0 |
| pk_all | 0 NEQ gained |
| vtgate2 | 5 objects with a vftable: 2 OK, 3 as recorded in VT_ACCEPT.tsv (expected files `logs/vt_*.expected`, from the current vtgate2.py) |
| owner link 7b | 11 owner objects + 7 definers: 0 LNK2005 lines (HEAD 0); 0 gained |
| residual-binder census | 0 |
| tracker | 11 moves, all in EXPECTED_MOVES.tsv |

`reloc_bindings.tsv`: 4 deletes, all stand-in spellings whose only binder is respelt here:
- `?AddThingNotSolidTo@CTCSolidToThing@@QAEXPAVCThing@@@Z` 0x00770FA0
- `??0CEventShownItem@NEntityEvents@@QAE@PAVCThing@@0@Z` 0x0084AEE0
- `??_7CModeSleepBed@@6B@` 0x01275760
- `??_7CSubComponentBase@@6B@` 0x012758F4

The old pointer spelling of the CModeBase constructor (0x0073EAC0) keeps its line, because 12 other rows still bind it.

## Findings
- S2_01-1: respelling a local class to its RTTI name exposes a strong-v-pick-any LNK2005 wherever retail inlines a constructor that also
  has a landed out-of-line owner (0x00848DB0 / 0x0084B7C0). Cheap pre-check for later S2 kits: run defs.sh on each new object and
  intersect it with the landed strong definitions.
- S2_01-2: the two CModeSleepBed models still disagree at +0x2C: 0x00848DB0 has two longs, while the PDB and 0x0084B7C0 have
  `CCountedPointer<CCreatureActionBase> PRemoveAction`. The bytes are the same (both zero two words); this is model debt, not fixed here.
- S2_01-3: vtgate2 debts for 0x00848DB0 and 0x0084FC20 (RETAIL_LONGER, RTTI_SLOTS, a ??_E copy) were revealed by the rename; at HEAD
  the stand-in names hid them. For 0x0084B7C0 the verdict improves: slot 0's ??_G bytes are now EQ retail. Its table is still short.
- S2_01-4: 0x0084FC20's RTTI slot 3 is named as the ??_G the row emits; the rest of its vftable is not modelled.
- S2_01-5: the 4 HELD and 2 LEFT items are listed with their reasons in PILOT.tsv.
- S2_01-6: 0x006924B0 (CCreatureActionBase::GetRandomAnimFromName) is bound under 7 spellings (GetAnimationEntry, GetAnimationFromName,
  GetRandomLoadedAnim, GetRandomLoadedAnimation, GetTableAnimation x2 and the PDB name). 0x00842EC0 moves to the PDB name here; the
  other rows below and above 0x00840000 are naming-queue work.
- S2_01-7: ~CScriptThing 0x004AA840 is bound under 6 spellings (PDB ??1CScriptThing@@UAE@XZ; also QAE, ScriptThingCopy QAE,
  CScriptThingCopy, CScriptThingRuntime, CScriptThingParam); 0x00D408B0 binds ??1ScriptThingCopy@@QAE@XZ (found by the 0x00EF7AB0 check).

## Landing
Independent of o01 to o04. Touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_01 \
      "land: ten creature-action and camera rows take their PDB / RTTI spellings in place, and the CModeSleepBed constructor owner 0x0084B7C0 moves to the pick-any form (plan 3 kit S2_01)" \
      "PLAN3 N2 pilot: 10 / 16 items pass; objeq_rename / LEAFEQ proofs, 0 LNK2005 gained, 4 stand-in table lines deleted."
