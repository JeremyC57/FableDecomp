# B_CAMERA_ANIMENTRY_1: animation entry vectors, the camera manager unit and callers with made-up names

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_CAMERA_ANIMENTRY_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 52c1dbd777. Gated at 4b46102a5a. It needs no other open kit. One shared header gets an add-only opt-in, off by default; no compiler flag changes.

Homes: 0x00419650, 0x0056D0C0, 0x005E10B0, 0x005E2770, 0x005E2E50, 0x005E34B0, 0x005E3620, 0x005E3CD0, 0x00655A2E, 0x0069CE80, 0x0069D2B0 (strong at HEAD, pick-any here).

| Home | Kind at HEAD | Kind now | Landed objects outside the kit that hold the new name | Rows that still call the old name |
|---|---|---|---|---|
| 0x00419650 | strong | pick-any | 18, all equal | none: the name does not change |
| 0x0056D0C0 | strong | pick-any | none that differs (outdiff) | none |
| 0x005E10B0 | strong | pick-any | none that differs (outdiff) | none |
| 0x005E2770 | strong | pick-any | none that differs (outdiff) | none |
| 0x005E2E50 | strong | pick-any | none that differs (outdiff) | none |
| 0x005E34B0 | strong | pick-any | none that differs (outdiff) | none |
| 0x005E3620 | strong | pick-any | 17, all equal | none |
| 0x005E3CD0 | strong | pick-any | none that differs (outdiff) | none (0x005DEDC0, 0x005E3D50 and 0x005E3D70 call it under names of their own, as at HEAD) |
| 0x00655A2E | strong | pick-any | 0x00683770 equal; 0x00AC8170: an unused copy that differs (part 2) | none (0x006463F0 calls it under a third name, as at HEAD) |
| 0x0069CE80 | strong | pick-any | none that differs (outdiff) | none |
| 0x0069D2B0 | strong | pick-any | none that differs (outdiff) | none |

## 1. What changes

**Problem.** The homes below are right, but their rows or the callers wrote the containers, elements and classes out themselves, so one function had several names and a link had open names. The rows now take the real classes and STLport from the shared headers.

**Names closed: 32, 17 of them on the original list.** Every landed row binds one spelling, and no landed object uses a copy under it that differs from the home.

| Group | Homes |
|---|---|
| CAnimationSet's vector<pair<unsigned long, CAnimationEntry> > | 0x00454404 __destroy_aux, 0x005E0E70 __copy_backward, 0x005E16F0 __uninitialized_copy, 0x005E31F0 _M_insert_overflow |
| CAnimationEntry's vector<pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > > | 0x005E29D0 _M_insert_overflow |
| CDefinitionManager::GetDef | 0x0056D0C0 <CCameraModeDef>, 0x0069CE80 <CCameraManagerDef> |
| CGameCameraManager | 0x0069A850 SetCameraManagerDef, 0x0069AC90 SetCameraManagerSetDef |
| CDefClassBase::GetSubDef | 0x0065F604 <CEntitySoundDef>, 0x0065F7B4 <CCrateStackDef> |
| STLport members | 0x00429B02 list<long>::erase, 0x0045322C ~vector<NSpeechGainManager::CDialogueLayerDef>, 0x004543AF ~_Rb_tree of map<long, CCharString>, 0x0042D5B1 map<unsigned long, CUIState>::operator[], 0x004D1250 vector<pair<float, EConversationAttitude> >::_M_insert_overflow |
| Others | 0x0040FE60 CPersistTraits<long>::TransferBinaryIn |

**Names that stay open** although a row of the kit binds or defines them. The other callers are outside the kit.

| Name's address | Why |
|---|---|
| 0x005E18B0 (__copy of the same vector) | 0x005DCF70 binds it under a name of its own. Its cure needs 0x00471A09, CAnimationEntry::operator=, as a pick-any member, and ten landed rows hold unused copies of that which differ. A later kit |
| 0x004B7980, 0x013CA828, 0x0129AAF4, 0x009D49B0, 0x0099EC30, 0x0099EAE0 | 0x005DCF70 and other callers with string classes of their own |
| 0x00471865 | 0x00471832 binds the old name |
| 0x00471A4F | the function is _M_clear of the vector in the first group. 0x005E2B30, 0x005E2C20 and 0x005E31F0 hold copies of that member that are compiled for speed and differ from this size-mode body, and none matches without its copy. The row therefore keeps its generated name; only its call of 0x00454404 takes the right name |
| 0x004507A1 (_M_erase of map<unsigned long, long>) | 0x00ADA240 and 0x00ADCB90 keep unused inline copies that name it through classes of their own |
| 0x005E0E20 | 0x005E1020 |
| 0x005E3920 | 0x005DEDC0 |
| 0x005E3CD0 | 0x005DEDC0, 0x005E3D50, 0x005E3D70 |
| 0x00655A2E | 0x006463F0 |
| 0x00698A30 | 0x00698B20, 0x00699090 |
| 0x0084D270 | its own row |
| 0x00414EA0 | 0x005F05E5, 0x004E32F9, 0x004E241C, 0x00456531 |
| 0x00458A4F, 0x00463732, 0x0046C3B9, 0x006DBA50, 0x00ADC250 | 0x00458A33; 0x00463334; 0x0046C31C; 0x006D8F10; 0x00ADA240, 0x00ADC830 and 0x00ADC950 |

**Left for the next kit.** 0x005F89F2 GetDef<CHeroAbilityDef> and its holders 0x005EEDE2, 0x008111F0 and 0x00811830: the constructor 0x00811830 stores the class table of CEventHitBySpecialAbility, and the full table needs a header that B_UIQUEST_1 edits.

**Rows (51).** 0x00471865 0x00471A4F 0x0056D0C0 0x005E10B0 0x005E2770 0x005E2E50 0x005E3110 0x005E3170 0x005E31F0 0x005E34B0 0x005E3620 0x005E38C0 0x005E3920 0x005E3CD0 0x00698840 0x006988B0 0x00698C30 0x00698E40 0x0069A010 0x0069A1A0 0x0069A850 0x0069A8B0 0x0069A920 0x0069AC90 0x0069ADC0 0x0069AE80 0x0069B610 0x0069CE80 0x0069D2B0 0x005DD670 0x00655A2E 0x00458A4F 0x0066B1D0 0x006594BB 0x00AD90C0 0x00AD9B20 0x00ADC190 0x00ADC250 0x00ADC4E0 0x00545B10 0x00427F31 0x00555440 0x0042819A 0x005556F0 0x007B7140 0x004D1E20 0x0046C3B9 0x006DBA50 0x00463732 0x00419650 0x006C9E40

**Names of the rows' own functions.** SELF_SYMBOLS.tsv lists the new ones (20 rows change); the old ones are in `logs/HAND.tsv`. The points to look at:

- 0x00419650: the name CRegion::GetPRegionDef stays, but the row is now an inline member of engine/CRegion.h in place of a class written in the row. Retail also expands it in place (0x0069ADEE, 0x00930170), so the copy is pick-any. An anonymous-namespace helper makes the compiler emit it (scaffolding, marked).
- 0x00AD90C0 is CVertexGroupBlock::Clear (Ego_r.pdb, FableWin.pdb), not a member of a made-up pair class.
- 0x005E3620 is CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::Insert, and 0x005E3110 the push_back of its vector.
- 0x005E10B0, 0x005E2770, 0x005E2E50, 0x005E34B0 and 0x005E3CD0 are STLport's sort helpers from __unguarded_linear_insert up to sort. Both PDBs are Dinkumware builds, so STLport 4.6 gives the names.
- 0x00698840 (private, by value) and 0x0069A850 (private) take the PDBs' access and the const handle.

**Header.** engine/CVertexGroupBlock.h: FABLE_RETAIL_CVERTEXGROUPBLOCK_CLEAR_DECL declares CVertexGroupBlock::Clear 0x00AD90C0 (declaration only). Its only user is 0x00AD90C0. The static assertion below the insertion keeps its line through FABLE_STATIC_ASSERT_AT.

**Thin rows.** 0x0069A850, 0x0069A8B0, 0x0069A920, 0x0069AC90 and 0x0069ADC0 are parts of the camera manager's unit and include the source of its constructor 0x0069AE80. Only the constructor stores class tables. The five rows therefore set FABLE_CAMERA_MANAGER_UNIT_WITHOUT_CTOR, which leaves it out of their objects, so they write out no class table, as at HEAD. 0x005E36B0 includes 0x005E38C0, and 0x005DFEF0 with its sisters includes 0x005DD670: these keep their texts and are graded again.

**Models that stay in a row.**

- 0x005E3170: random_access_iterator_tag. engine/CAnimationEntry.h brings engine/CArray.h in, and its CArray and the row's own class of this name do not fit together.
- 0x005E3920: vector, for the same reason.
- 0x00AD9B20: CGroupToIndexMapAccess and _Rb_tree, both at HEAD. With the shared std::map the row does not match (532 bytes against 494).

## 2. Copies, tests, checks

**An unused copy that differs beside one of the homes (owner's rule of 2026-12-23, DIFFCOPY_OK.txt).** Home 0x00655A2E, list<long>::pop_front; copy in the landed row 0x00AC8170 (COptimisedPrimitive::PaintSegment); 22 bytes each, but other bytes.

- (a) Nothing refers to the copy. The one relocation against its symbol is the .debug$F record of its own section; the .text relocations of the object go to malloc, free and ~_List_base<long>.
- (b) The copy stands there at HEAD under exactly the name that the home takes. The kit does not edit the row, and the row does not include the edited header.
- (c) The same source, erase(begin()): the copy has erase expanded, the home calls erase 0x00429B02.
- (d) The home comes first in link order: catalog entry 13452, the copy's row 52885.
- (e) Removing it was tried: with the member declared only the row has 338 bytes against 295 and does not match. On the shared std::list the copy is the same.

**Copies that differ from a home that the kit does not change (NEQ).** None of these homes changes its kind or its name here.

| Row | Copy | Home | State |
|---|---|---|---|
| 0x005E10B0, 0x005E2770, 0x005E2E50, 0x005E38C0, 0x005E36B0 | ~CAnimationEntry | 0x00450BBA | unused, at HEAD |
| 0x005E3920 | reserve of the row's own CArray class | 0x005E2B30 | unused, new |
| 0x006594BB | bitset<290>::test | 0x00410DE0 | used, at HEAD |
| 0x006C9E40 | CPersistTraits<COpinionDeed*>::TransferBinaryIn | 0x006C88D0 | used, at HEAD |
| 0x00545B10 | twelve copies, among them ~_List_base<CComponent*> 0x0042ABCA, 0x0042B4C3 and 0x0042CD84 (used) | several | all at HEAD |
| 0x007B7140 | vector<CIntelligentPointer<CThingMarker> >::_M_insert_overflow | 0x007B6EF0 | used, at HEAD |
| 0x007B7140 | CIntelligentPointer<CThingMarker>'s deleting destructor | 0x0065D863 | unused, at HEAD |
| 0x007B7140 | CDefPointer<CDefClassBase>::Release and its destructor | 0x00485033, 0x0048550C | unused, new; byte for byte the copies of the landed row 0x0087F3A0 (PK_DEBT.tsv) |

Every differing copy was compared with HEAD's byte for byte and by relocation: the ones marked at HEAD are the same, and no used one is new or changed.

Used copies that differed at HEAD and are gone: _M_insert_overflow in 0x005E38C0 and 0x005E36B0 (home 0x005E31F0), ~CDefPointer in 0x00698840, the vector's growth 0x005E29D0 in 0x005DD670, CPersistTraits<long>::TransferBinaryIn in 0x00463732 and 0x006C9E40.

**Tests.** 0x00458A4F has a new test (its old one defined four callees under their old names); its pass line is unchanged. All others keep theirs. `logs/kit_tests.log`.

**Call targets.** Every call and data reference of the 51 functions was compared with retail before the build: 705 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_CAMERA_ANIMENTRY_1, animation entry vectors, camera manager unit and callers use the homes' names
- Body: 51 rows. The vector and sort helpers of pair<unsigned long, CAnimationEntry>, two GetDef instances, the camera manager's unit and the callers of nine more homes use the shared STLport and engine headers, so seventeen names have one spelling. 0x00AD90C0 is CVertexGroupBlock::Clear (Ego_r.pdb, FableWin.pdb).
