# C_FOREACH_1: 12 landed rows use the real list iterator in their `for_each` names

Account C kit (builder CB4), built from the edits of reader R2 (sheet R2_PLAIN_1). Built at 56f2267e72. Gated at 46783a9eab. No shared header changes.

**Problem.** Six instances of `std::for_each` had a made-up class `CListIterator` in their names. Their callers had other stand-ins, so every one of these links stayed open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Not a plain rename: 0x0071B2A0 and 0x0071B2D0 had the two functors exchanged.** `CTCThingOwner::OnSetInLimbo` (0x0071B2A0) calls 0x0071B690, whose body calls `CThing::SetInLimbo` 0x004C8CF0. `CTCThingOwner::SetAsDrawable` (0x0071B2D0) calls 0x0071B700, whose body calls the virtual slot 28 (+0x70), `SetAsDrawable`. At HEAD the first row called a `ForEachSetThingAsDrawable` and the second a `ForEachSetThingInLimbo`. The two homes had the right functors. The bytes of all four rows stay equal.

2. **The six homes** take `std::_List_iterator<T, _Nonconst_traits<T> >`, the iterator of STLport 4.6 in stlport/fable_containers.h, and the `for_each` body of stlport/fable_algorithm.h. FableWin.pdb has each instance with the same list and the same functor. Its iterator type is that of another STL, so the full spelling stands in no PDB.

| Home | Functor | FableWin.pdb | Caller in Fable.exe |
|---|---|---|---|
| 0x0065F5D2 | `CNearestBuildingWithProperty` | 0x02174C16 | 0x00658E38 |
| 0x007100A0 | `CMultiplyAnimSetAlphaBy` | 0x01EA4EA0 | 0x0070D580 |
| 0x0071B590 | `CKillThing` | 0x025744F0 | 0x0071B200 |
| 0x0071B690 | `CSetThingInLimbo` | 0x02574250 | 0x0071B2A0 |
| 0x0071B700 | `CSetThingAsDrawable` | 0x025743A0 | 0x0071B2D0 |
| 0x0085A9C0 | `CGetActiveStrikeEventThatIsFirstToFinish` | 0x0282EFA0 | 0x00856E50 |

Each home has one caller. 0x0070D580 has the right name already, so it is not in the kit.

3. **Two functors are in an anonymous namespace** in the PDBs: those of 0x007100A0 and 0x0085A9C0. They are now, in the homes and in 0x00856E50.

4. **0x0065F056 `CNearestBuildingWithProperty::operator()` takes `const CIntelligentPointer<CThingBuilding>&`** (Ego_r.pdb 0x0069F935, FableWin.pdb 0x0217DF60). The landed row had `CThing`. Its only caller is 0x0065F5D2. In 0x0065F5D2 the size pragma stands after the containers header now: before it, the pick-any copy of `_List_iterator_base::_M_incr` was compiled for size and differed from 0x0041C7A0.

5. **Local stand-ins removed.** The rows lose their own list node, iterator and `for_each` texts and use the shared STLport headers. 0x0071B2A0 and 0x0071B2D0 also use engine/CIntelligentPointer.h, 0x0085A9C0 engine/CCountedPointer.h. The pointer and `CThing` models of 0x0071B590, 0x0071B690 and 0x0071B700 stay as they were. 0x0071B2A0 and 0x0071B2D0 now define the functor that they pass, `CSetThingInLimbo` and `CSetThingAsDrawable`: no shared header has it, and it has the layout of the one in the home.

6. **11 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| stlport/fable_algorithm.h, stlport/fable_containers.h | 7: 0x00658E38 0x0065F5D2 0x007100A0 0x0071B590 0x0071B690 0x0071B700 0x00856E50 |
| engine/CIntelligentPointer.h, stlport/fable_algorithm.h, stlport/fable_containers.h | 2: 0x0071B2A0 0x0071B2D0 |
| stlport/fable_algorithm.h | 1: 0x0071B200 |
| engine/CCountedPointer.h, stlport/fable_algorithm.h, stlport/fable_containers.h | 1: 0x0085A9C0 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name stands in a PDB where the new one does not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. No PDB has a function of the same name and class with another signature, except for the iterator type of the six homes (item 2).

**Rows (12)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x00658E38 | (caller) | own name unchanged; new callee names: 0x0065F5D2 | |
| 0x0065F056 | `CNearestBuildingWithProperty::operator()(CIntelligentPointer<CThing> const &)` | `CNearestBuildingWithProperty::operator()(CIntelligentPointer<CThingBuilding> const &)` | Ego_r.pdb and FableWin.pdb |
| 0x0065F5D2 | `std::for_each<CListIterator<CIntelligentPointer<CThingBuilding>>, CNearestBuildingWithProperty>(CListIterator<` | `std::for_each<std::_List_iterator<CIntelligentPointer<CThingBuilding>, _Nonconst_traits<CIntelligentPointer<CThingBuilding>>>, CNearestBuildingWithProperty>(std::_List_iterator<CIntelligentPointer<CThingBuilding>, _Nonconst_traits<CIntelligentPointer<CThingBuilding>>>, std::_List_iterator<CIntelligentPointer<CThingBuilding>, _Nonconst_traits<CIntelligentPointer<CThingBuilding>>>, CNearestBuildingWithProperty)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x007100A0 | `std::for_each<CListIterator<CAnimSet>, CMultiplyAnimSetAlphaBy>(CListIterator<CAnimSet>, CListIterator<CAnimSe` | `std::for_each<std::_List_iterator<CAnimSet, _Nonconst_traits<CAnimSet>>, (anonymous namespace)::CMultiplyAnimSetAlphaBy>(std::_List_iterator<CAnimSet, _Nonconst_traits<CAnimSet>>, std::_List_iterator<CAnimSet, _Nonconst_traits<CAnimSet>>, (anonymous namespace)::CMultiplyAnimSetAlphaBy)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0071B200 | (caller) | own name unchanged; new callee names: 0x0071B590 | |
| 0x0071B2A0 | (caller) | own name unchanged; new callee names: 0x0071B690 | |
| 0x0071B2D0 | (caller) | own name unchanged; new callee names: 0x0071B700 | |
| 0x0071B590 | `std::for_each<CListIterator<CIntelligentPointer<CThing>>, CKillThing>(CListIterator<CIntelligentPointer<CThing` | `std::for_each<std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, CKillThing>(std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, CKillThing)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0071B690 | `std::for_each<CListIterator<CIntelligentPointer<CThing>>, CSetThingInLimbo>(CListIterator<CIntelligentPointer<` | `std::for_each<std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, CSetThingInLimbo>(std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, CSetThingInLimbo)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0071B700 | `std::for_each<CListIterator<CIntelligentPointer<CThing>>, CSetThingAsDrawable>(CListIterator<CIntelligentPoint` | `std::for_each<std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, CSetThingAsDrawable>(std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, std::_List_iterator<CIntelligentPointer<CThing>, _Nonconst_traits<CIntelligentPointer<CThing>>>, CSetThingAsDrawable)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00856E50 | (caller) | own name unchanged; new callee names: `std::for_each<std::_List_iterator<CCountedPointer<CCombatAct` | |
| 0x0085A9C0 | `std::for_each<CListIterator<CCountedPointer<CCombatActionBase::CStrikeEvent>>, CGetActiveStrikeEventThatIsFirs` | `std::for_each<std::_List_iterator<CCountedPointer<CCombatActionBase::CStrikeEvent>, _Nonconst_traits<CCountedPointer<CCombatActionBase::CStrikeEvent>>>, (anonymous namespace)::CGetActiveStrikeEventThatIsFirstToFinish>(std::_List_iterator<CCountedPointer<CCombatActionBase::CStrikeEvent>, _Nonconst_traits<CCountedPointer<CCombatActionBase::CStrikeEvent>>>, std::_List_iterator<CCountedPointer<CCombatActionBase::CStrikeEvent>, _Nonconst_traits<CCountedPointer<CCombatActionBase::CStrikeEvent>>>, (anonymous namespace)::CGetActiveStrikeEventThatIsFirstToFinish)` | no PDB; see `DESCRIPTIVE.tsv` |

A name with "no PDB" is a function of STLport 4.6; the PDB builds use another STL. `DESCRIPTIVE.tsv` gives for each the element type and the caller that proves it.

**Own functions.** All 12 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at 711bf347fa: pre-check PASS; step 4: 12 of 12 rows; step 4c: 28 references, 0 BAD, 1 stand-in names as at HEAD; step 4d: 12 rows, 0 differ; step 6b: exit code 0, 0 clashes, 1 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 12 OK. Behaviour tests, `logs/kit_tests.log`: 12 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

| Rows | Predicted | Now | Cause |
|---|---|---|---|
| 0x0065F5D2 0x0071B590 0x0071B690 0x0071B700 | split_unknown->agree_std | split_unknown->agree_descriptive | the new name stands in no PDB; it has a line in `DESCRIPTIVE.tsv` or in the registry |

**Open, as at HEAD.** None in these rows.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 4 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. None of them is used: no class table and no function of the same object refers to one.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?SetAlpha@CAnimSet@@QAEXM@Z` | 0x0070BFC0 | 1: 0x007100A0 | none |
| `?GetPItem@?$CIntelligentPointer@VCThing@@@@QBEPAVCThing@@XZ` | 0x00A01B50 | 3: 0x0071B590 0x0071B690 0x0071B700 | none |

**Rows outside the kit.** Seven old names lose their address. The symbol cache of the landed objects was searched for them and for the seven new ones: no landed object outside the kit defines or refers to one of them. About 9,560 landed rows have no entry in that cache; their sources were searched for the function names, and the two that use `std::for_each` (0x0043E420, 0x008E2F10) have other element types. The gate's step 3d decides. usedcopies.py prints no line for the 12 rows.

## Landing

- Queue subject: `land: 12 rows use the real list iterator in their for_each names (C_FOREACH_1)`
- Body: `Six instances of std::for_each had a made-up iterator class in their names, and their callers had other stand-ins. They use the STLport list iterator of the shared headers. OnSetInLimbo and SetAsDrawable of CTCThingOwner had their two functors exchanged. No shared header changes.`
