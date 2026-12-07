# Landing BEH51 (2026-12-07): the 62 CCombatSequence `Create` factories (uCS); uLU held

uCS lands (63 rows). BEH51's second run, uLU, is held (R51-A); its README and table are in `held_uLU/`.

| record | rows | kind |
|---|---|---|
| this (uCS) | the 62 combat-sequence factories, from the made-up `?Alloc_CCombatSequence_<X>` selves (binder spelling `?CreateSeq<X>`) to `?Create@<class>@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z` (Ego_r + FableWin for all 62), plus their binder 0x008B0D10, on the landing beh50 uFC form; a declaration-only `_CREATE` opt-in inside each sequence header's `_VIRTUAL_MODEL`; `_INLINE_CTOR` for WillPhysicalShieldNonMelee (FableWin, one PDB); 62 replace lines; relabel | port |

For 22 factories the made-up name was not the class: BanditAttackShort is `CCombatSequence_BanditAttackNear`, WhisperLunge is
`CCombatSequenceWhisperLunge`, TwoStrike is `CCombatSequence2StrikeCombo`. The agent read each class from the RTTI of the vftable the factory
stores (`evidence/class_from_vftable.tsv`, 62 OK).

## Rulings
1. **R51-A, uLU held.** To byte-match 0x00525CD0 OnLevelsUnload, its TU needs a body for SaveThingsOnLevelReadyForUnloading; without one the
   frame grows by 8 and the vector reloads after every call. The real body sits behind a stand-in chain (0x005252B0 → 0x005239C0 →
   0x00521EB0 / 0x00522160), so uLU keeps a 76-byte stand-in under the PDB spelling. Copies of that stand-in at the table address
   0x005252B0:
   - In 0x00525CD0 and 0x00525D90 they replace copies that were already NEQ (R42-2 shape), and R37-4's NEQ OnLevelsUnload copy turns EQ.
   - In the vcall-thunk row 0x005271B0 the object is clean at HEAD and NEQ afterwards. That is a newly NEQ object, the shape held for vg
     (R41-1), and it is not a byte-identical copy (R50-4).

   BEH52 checks first whether the thunk row needs 0x00525CD0's source at all: a vcall thunk's bytes do not depend on the SaveThings body. If
   it does not, uLU lands with no newly NEQ object.
2. **R51-B / R51-C / R51-D, accepted for uLU's re-hand-back:**
   - B: the new `FABLE_RETAIL_CTHINGMANAGER_LEVELSUNLOAD` reads DIFF on its own (the R50-2 case).
   - C: 0x005252B0 / 0x004FEEC0 are narrow ports on R37-2 terms (strict headers failing as at HEAD), not renames.
   - D: nf310's line protected 0x004FEEC0 as a witness. Its bytes are unchanged and its two other witness lines stay relocations of the new
     object, so the line is pulled when uLU lands.

## Coordinator checks
62 sequence headers, all add-only, each unchanged since the agent's worktree; the one removed line is a static assert re-pinned with `_AT`.
land_check pre PASS; land 63, 0 held. pk 0 NEQ in all 63 objects. Witness OK: 127 of 127 control lines reproduced.

Derived slot lines: 73.
- 62 are `??_E` CONFLICT lines, skipped.
- 2 CONFLICT lines meet stand-in `_Retail` self spellings at 0x00907670 (TrollOpeningGroundPound OnStart) and 0x00908DA0 (BattleCharge
  IsValid). They were skipped and queued (`DERIVED_skipped_conflict.txt`).
- The other 9, WillPhysicalShieldNonMelee's slots, were applied (`DERIVED_TABLE_CHANGES_applied.tsv`) with no new multi-target symbol.

Tracker: exactly the 62 expected moves, split_unknown to agree_pdb, before and after the derived lines. agree_pdb is now 34,018.

## Open (`PRIORITY beh52`)
- uLU (R51-A).
- 0x00907670 / 0x00908DA0's stand-in selves.
- BEH50's NAME_FIXES leads.
- The 0x00859A20 FinishAction callers.
- The older queue lines.
- The scope-4 leads.
- The pool (57).
