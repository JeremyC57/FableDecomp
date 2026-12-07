# Landing BEH45 (2026-12-07): uLC (CCombatSequenceBase lifecycle + 15 base slots), uSF (STLport helper selves), uCT (ctor COMDAT copies, four `??_G`)

Landing order uLC, uSF, uCT. uLC2 is held (`held_uLC2/`).

| record | rows | kind |
|---|---|---|
| this (uLC) | ~CCombatSequenceBase 0x008B0A60, its `??_G` 0x008B3430 (full-self Leaf) and CCombatSequenceGeneric::OnCreateSpecial 0x008B0B60 onto CCombatSequenceBase.h / CCombatAction.h (existing fable_containers.h opt-ins only; new add-only `_CTOR` / `_CLONEACTIONS`); 15 base slot selves 0x008B3290 / 0x008B32A0 / 0x006F06E0-0x006F0740 / 0x008B32B0-0x008B3300 from free stand-ins to the PDB members (15 nf324 T3 lines retired, `T3_PULL.tsv`); 0x008B0650 catalog relabelled CCombatSequenceBase::OnCreate; deletes the made-up `?DestroyRange@@` line at 0x008B3010 | port |
| `..._beh45_uSF` | 0x008B3010 / 0x008B25C0 from made-up free selves to the STLport `??$__destroy_aux@` / `??$__copy@` spellings (explicit instantiations); 0x006926B0's stale self line replaced by IsPartOfComboChain | port / respell |
| `..._beh45_uCT` | ctor COMDAT copies 0x00906A80 (LeapBack) / 0x009081F0 (TrollSwipe) to the PDB reference form (declaration-only `_CTOR`); `??_G` selves 0x006F7FD0 / 0x006F8030 / 0x006F7FB0 / 0x009084F0 | port |

## Rulings
1. **uLC2 (ctor 0x008B0AB0, PushAction 0x008B0B10) held.**
   - nf293 marks the CCombatSequenceBase family as all-or-nothing.
   - nf303's 0x008B0B10 line is about the made-up AddAction binder spellings of PushAction, which a self-unchanged port does not fix.
   - BEH46 lands uLC2 together with the five AddAction -> PushAction caller respells and the made-up OnCreate / `?Dtor@` binder lines, which
     closes nf303's line.
   - uLC's `_CTOR` opt-in sits unused until then. It is inside an `#ifdef` nothing defines.
2. **0x0097CF90 (VillagerAttackKnockdown ctor) takes a `_NATURAL_TAIL`-style opt-in** that drops `_pad_0x115[3]` with no offset change
   (BEH41 ruling 2 precedent), so Clone 0x0097D1C0 copies only Blockable as retail does. The held sources are in `held_vk/`, and BEH46 lands it.

## Coordinator checks
Header bases unchanged since the agent's worktree (ef874cbf5d). land_check pre PASS x3; land 19 + 3 + 6, 0 held.

**pk:** 0 NEQ on uSF / uCT. On uLC, 2 NEQ debt lines (ReleaseData and `_M_insert_overflow` in 0x008B0B60's object), each also NEQ in
HEAD's object, so neither is new (`UNEXPECTED_pk.txt`). 0x008B3350's own `_M_insert_overflow` waits on a fable_containers.h opt-in from
the def lane (`HEADER_REQUESTS.tsv`).

**Witness:** OK on all three. Derived slot lines: uLC 16 and uCT 2. slotscreen kept 15; the three `??_E` CONFLICTs at 0x008B3430 /
0x006F7FD0 / 0x009084F0 were skipped. The 15 were applied (`DERIVED_TABLE_CHANGES_applied.tsv`).

**Tracker:** exactly the 23 expected moves before and after the derived lines (`EXPECTED_MOVES_ALL.tsv`): 21 to agree_pdb, and 0x008B3010
/ 0x008B25C0 to agree_std. agree_pdb is now 33,775.

## Open (`PRIORITY beh46`)
- uLC2 with its binders (ruling 1).
- 0x0097CF90 (ruling 2).
- 0x00693B30 / 0x00693C70.
- 0x008CCD70 + 0x008CCC10.
- 0x00C26240.
- 0x009624D0 / 0x0096FCD0 / 0x0096FF10.
- The public FinishAction callers.
- SetKiller + OnDie.
- The pool (57).
- 0x008B3350 (def lane header request).
