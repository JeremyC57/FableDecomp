TITLE='NROWS landed rows use the real list iterator in their `for_each` names'
PROBLEM='Six instances of `std::for_each` had a made-up class `CListIterator` in their names. Their callers had other stand-ins, so every one of these links stayed open.'
ITEMS=['**Not a plain rename: 0x0071B2A0 and 0x0071B2D0 had the two functors exchanged.** `CTCThingOwner::OnSetInLimbo` (0x0071B2A0) calls 0x0071B690, whose body calls `CThing::SetInLimbo` 0x004C8CF0. `CTCThingOwner::SetAsDrawable` (0x0071B2D0) calls 0x0071B700, whose body calls the virtual slot 28 (+0x70), `SetAsDrawable`. At HEAD the first row called a `ForEachSetThingAsDrawable` and the second a `ForEachSetThingInLimbo`. The two homes had the right functors. The bytes of all four rows stay equal.',
'''**The six homes** take `std::_List_iterator<T, _Nonconst_traits<T> >`, the iterator of STLport 4.6 in stlport/fable_containers.h, and the `for_each` body of stlport/fable_algorithm.h. FableWin.pdb has each instance with the same list and the same functor. Its iterator type is that of another STL, so the full spelling stands in no PDB.

| Home | Functor | FableWin.pdb | Caller in Fable.exe |
|---|---|---|---|
| 0x0065F5D2 | `CNearestBuildingWithProperty` | 0x02174C16 | 0x00658E38 |
| 0x007100A0 | `CMultiplyAnimSetAlphaBy` | 0x01EA4EA0 | 0x0070D580 |
| 0x0071B590 | `CKillThing` | 0x025744F0 | 0x0071B200 |
| 0x0071B690 | `CSetThingInLimbo` | 0x02574250 | 0x0071B2A0 |
| 0x0071B700 | `CSetThingAsDrawable` | 0x025743A0 | 0x0071B2D0 |
| 0x0085A9C0 | `CGetActiveStrikeEventThatIsFirstToFinish` | 0x0282EFA0 | 0x00856E50 |

Each home has one caller. 0x0070D580 has the right name already, so it is not in the kit.''',
'**Two functors are in an anonymous namespace** in the PDBs: those of 0x007100A0 and 0x0085A9C0. They are now, in the homes and in 0x00856E50.',
'**0x0065F056 `CNearestBuildingWithProperty::operator()` takes `const CIntelligentPointer<CThingBuilding>&`** (Ego_r.pdb 0x0069F935, FableWin.pdb 0x0217DF60). The landed row had `CThing`. Its only caller is 0x0065F5D2.',
'**Local stand-ins removed.** The rows lose their own list node, iterator and `for_each` texts and use the shared STLport headers. 0x0071B2A0 and 0x0071B2D0 also use engine/CIntelligentPointer.h, 0x0085A9C0 engine/CCountedPointer.h. The pointer and `CThing` models of 0x0071B590, 0x0071B690 and 0x0071B700 stay as they were. 0x0071B2A0 and 0x0071B2D0 now define the functor that they pass, `CSetThingInLimbo` and `CSetThingAsDrawable`: no shared header has it, and it has the layout of the one in the home.']
DIRECTION='There is none.'
SIGS='There is none beyond the iterator type of the six homes (item 2).'
OPEN='None in these rows.'
SUBJECT='NROWS rows use the real list iterator in their for_each names'
BODY='Six instances of std::for_each had a made-up iterator class in their names, and their callers had other stand-ins. They use the STLport list iterator of the shared headers. OnSetInLimbo and SetAsDrawable of CTCThingOwner had their two functors exchanged. No shared header changes.'
