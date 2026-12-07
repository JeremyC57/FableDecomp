# Landing BEH42 (2026-12-07): uBA (BanditKingAttack family), uMS (CModeSummonerSummon), uBL (BalverineLungeAttack lead)

Landing order uBA, uMS, uBL. uBL's copy of engine/CCombatAction.h was byte-identical to uBA's.

| record | rows | kind |
|---|---|---|
| this (uBA) | 0x00906C60 / 0x00906E40 (CCombatSequence OnCreate) and 0x008C92C0 (`CCreatureAction_BanditKingGetHit::FinishAction`) call the BanditKingAttack ctor by its PDB spelling; 0x008C9670 `??_G` ported and respelt; 0x008B3350 `vector<CCombatAction>::_M_insert_overflow` onto the new engine/CCombatAction.h (full-self Leaf); deletes the made-up JJ ctor form and `IsHitFromBehind` (a second spelling of 0x008C7E50) | port |
| `..._beh42_uMS` | 0x008CC0B0 CModeSummonerSummon ctor to the PDB reference form on the new engine/NCreatureMode_CModeSummonerSummon.h (173 bytes); 0x008CB060's binding replaced; 0x008D68E0 / 0x008D6900 respelt OnActivate / OnDeactivate (0x008D6900 has its own new test); deletes two made-up CModeStandBase base-call stand-ins (narrows nf303) | port / respell |
| `..._beh42_uBL` | 0x008CCC70 BalverineLungeAttack ctor to the PDB reference form (`_CTOR` opt-in), 0x008CD2A0 `??_G` respelt, 0x00907010 OnCreate onto the CCombatAction route; deletes `??0CCombatAction_008ccc70` | port / respell |

## Rulings
1. **Headers accepted:**
   - The new engine/CCombatAction.h, from Ego_r type 0x25E53 + FableWin 0x2826D: one `CCountedPointer<CCombatActionBase>` member,
     every special member compiler-generated.
   - The new engine/NCreatureMode_CModeSummonerSummon.h.
   - The add-only `FABLE_RETAIL_CCREATUREACTION_BANDITKINGGETHIT_FINISHACTION` declaration (no new slot, 82 entries either way).
   - The add-only `FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_CTOR` declaration, with the VIRTUAL_MODEL sizeof assert pinned at its
     old line (hdrcheck2 `=same` for every macro).
2. **0x008C7E50 keeps `?CompareActorRotations@@YI_NPAVCThingCreatureBase@@PAVCThing@@@Z`.**
   - No PDB set has a name for it: the Ego_r / Ego_d / FableWin sets were searched for Behind / Facing / Rotation helpers.
   - The coordinator added its `descriptive_names.tsv` line, so the address moves to agree_descriptive rather than agree_unverified.
3. **Per-row `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` accepted:** it makes the pick-any ReleaseData copy symeq to its owner 0x0085A640.
   The landed 0x009068A0 still emits the swapped copy (queued for the OnCreate pass).
4. **uMS foreign vtables accepted as listed debt (R27-2):**
   - vtgate2 reads BAD on ??_7CAnimFilterOfGroup slots 0 / 1 and on the CAnimFilterBase `??_E` copy, both emitted from engine/CAnimFilterOfGroup.h.
   - The landed 0x008AC3F0 shows the same. The class's own ??_7 is 12 / 12 OK.
   - The fix is the CAnimFilterOfGroup selves 0x0073E940 / 0x0073E9A0 (queued).
   - uMS pk's three `??_GCAnimFilterBase` findings are EQ_AMBIG: the 31-byte copy is EQ to the one equal-length target 0x00834CD0, so it
     counts as EQ (R-WFB1-AMBIG; `UNEXPECTED_pk.txt`). uMS's witness ran alone.
5. **uMS `??_G` / `??1` recipe:** 0x008CC310 / 0x008CC330 stay held (`held_uMS/`). The made-up base-slot selves their implicit-copy helper
   drags in (CModeStandBase / CModeBase / CBaseIntelligentPointer, and CAnimFilterOfGroup) are respelt first, each as its own run, then
   both rows land.
6. **uBL split state accepted** (uBK precedent): 0x008CCC70 is split_fixable until 0x0094F640 / 0x0094F730 / 0x008CCD70 are ported.
7. **The other 20 local-CCombatAction rows** go to a CCombatSequence OnCreate pass on the uBA route.

## Coordinator checks
Header bases unchanged since the agent's worktree (14c1005e98). land_check pre PASS x3; land 5 + 4 + 3, 0 held. pk 0 NEQ on uBA and uBL;
uMS is under ruling 4. Witness OK.

Derived lines applied (`DERIVED_TABLE_CHANGES_applied.tsv` in uMS / uBL):
- uBL: 1 self binding, 0x00907010's call to 0x008CCC70's new self, plus 6 slot lines.
- uMS: 5 slot lines. The `??_E` and CONFLICT lines were skipped; the CAnimFilterOfGroup Clone CONFLICT at 0x0073E9A0 is a queued lead.

Tracker shows exactly the 8 expected moves before and after the derived lines:
- 0x008C7E50 to agree_descriptive.
- 0x008CCC70 to split_fixable.
- 0x008C9410 / 0x008C9670 / 0x008CC0B0 / 0x008D68E0 / 0x008D6900 / 0x008CD2A0 to agree_pdb.

agree_pdb is now 33,736.

## Open (`PRIORITY beh43`)
- Ruling 5's base-slot respells, then 0x008CC310 / 0x008CC330.
- The Balverine pointer-form ctors 0x008CCB80 / 0x008CCD30, then 0x0094F640 / 0x0094F730 / 0x008CCD70.
- The CCombatSequence OnCreate pass (20 rows, incl. 0x009068A0).
- 0x009624D0, 0x0096FCD0 / 0x0096FF10.
- The public `FinishAction@CCombatActionBase` callers.
- SetKiller + OnDie.
- The pool (57).
