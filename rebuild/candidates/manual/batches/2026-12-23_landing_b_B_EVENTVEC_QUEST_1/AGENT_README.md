# B_EVENTVEC_QUEST_1: animation event vectors, combat rings, quest region lists and callers with made-up names

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_EVENTVEC_QUEST_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 425a11bae8. Gated at 7372b013bf. It needs no other open kit. Two shared headers get an add-only opt-in each, off by default; no compiler flag changes to or from /Gr.

Homes: 0x0042A1E3, 0x0042AC25, 0x0042BEC0, 0x004AFD80, 0x004B74E0, 0x004B7550, 0x004B8050, 0x006F44E0, 0x006FB830, 0x006FB8A0, 0x006FBAE0, 0x006FBB30, 0x006FBC50, 0x006FCF40, 0x006FD0B0, 0x00721F70 (strong at HEAD, pick-any here).

No landed object outside the kit holds a used copy under one of these names that differs from its home (outdiff, old and new names).

## 1. What changes

**Problem.** The homes below are right, but their rows or the callers wrote the containers, elements and classes out themselves, so one function had several names and a link had open names. The rows now take the real classes and STLport from the shared headers.

**Names closed: 30, 19 of them on the original list.** Every landed row binds one spelling, and no landed object uses a copy under it that differs from the home.

| Group | Homes |
|---|---|
| NAnimationEvents::CManager's vector<pair<unsigned long, CSmallVector<CEvent, 32> > > | 0x006FB830 __copy_backward, 0x006FB8A0 __destroy_aux, 0x006FBAE0 __uninitialized_copy, 0x006FBC50 __copy, 0x006FC6A0 _M_insert_overflow |
| CDefendingCombatantInfo | 0x006F40A0 __uninitialized_copy and 0x006F44E0 __destroy_aux of CCombatRing, 0x006F3260 vector<pair<C3DVector, bool> >::_M_insert_overflow |
| Vectors of definition handles | 0x007CA250 vector<CDefPointer<const CCreatureGenerationFamilyDef> >::_M_insert_overflow, 0x00721F70 __copy into a back_insert_iterator of vector<CDefPointer<const CThingBaseDef> >, 0x005B3275 _M_insert_overflow of the same vector |
| Quest manager's region and name lists | 0x004B74E0 and 0x004B7550 __find of CRegion pointers (const and not), 0x004BA640 vector<const CRegion*>::_M_insert_overflow, 0x004B8770 vector<CCharString>::erase, 0x004B8E40 __find<CCharString*> |
| Lists | 0x0042AC25 ~_List_base<NUISystem::CObserver*>, 0x0055CE90 list<NUISystem::CObserver*>::_M_insert_dispatch, 0x00618DA0 the copy constructor of list<CIntelligentPointer<CThing> > |

**Names that stay open** although a row of the kit binds or defines them. The other callers are outside the kit.

| Name's address | Why |
|---|---|
| 0x004B7980 | 0x005DCF70 calls it through a string class of its own |
| 0x004B8050 | the unwind code of 0x01229E40, 0x01229E60 and 0x01229EF0 keeps a retail list class of its own |
| 0x006FADE0, 0x006FB5C0 | 0x006F9820; 0x006FBD60, 0x006FB9C0, 0x006FB960 |
| 0x006FCB30, 0x006FD1E0, 0x006FD380 | 0x006FCE50; 0x006FD380 and its own row |
| 0x006EFC70, 0x006F4930 | 0x006F1BF0; 0x006EC7D0 |
| 0x0076BD70, 0x0076BDD0 | Their rows, 0x007674A0 and 0x007677E0 are left at HEAD. 0x007677E0 expands 0x0076BD70 and matches without its copy, but another copy in it then changes; it also uses a copy of 0x0076BDD0 (59 bytes) that differs from the home. They need a text of 0x007677E0 without these copies |

**Rows (66).** 0x006FB830 0x006FB8A0 0x006FBAE0 0x006FBB30 0x006FBC50 0x006FC6A0 0x006FC2D0 0x006FC7A0 0x006FC620 0x006FD0B0 0x006FD330 0x006FCD90 0x006FCF40 0x006FA3F0 0x006FB5C0 0x006FAFE0 0x006FC950 0x006FB8F0 0x006FBBD0 0x006FBEE0 0x006FBFD0 0x006FC070 0x006FCB30 0x006FCB90 0x006FCEA0 0x006FD1E0 0x006FC3E0 0x006F44E0 0x006F4750 0x006F4930 0x006F48A0 0x006F3260 0x006EB8A0 0x007CA350 0x00721F70 0x00768210 0x0076BA70 0x0076BAC0 0x006F4D00 0x006F40F0 0x004B74E0 0x004AFDD0 0x004B7550 0x004B3860 0x004B8770 0x004B0160 0x00AEBC90 0x004B2FE0 0x004B3810 0x00AEBAF0 0x006A7C00 0x004B8050 0x006D4D40 0x007223D0 0x0074AB00 0x007FC8E0 0x00944E80 0x0071B200 0x007E92D0 0x0042AC25 0x0055CB10 0x0042BEC0 0x0055CBE0 0x004B01B0 0x004AFD80 0x0042A1E3

**Names of the rows' own functions.** SELF_SYMBOLS.tsv lists the new ones; the old ones are in `logs/HAND.tsv`. The points to look at:

- 0x006F40F0 is __uninitialized_fill_n with the real template arguments. HEAD's descriptive name had the element where the iterator stands.
- 0x006FD330 is the scalar deleting destructor of NAnimationEvents::CManager, and 0x006F48A0 has STLport's name. A helper in an anonymous namespace makes the compiler emit each (scaffolding, marked).
- 0x0042BEC0 is the implicit ~CObservable (HEAD: a member of a class made up in the row). It meets the four conditions of 2026-12-19 for a compiler-generated destructor: (1) flag: Ego_r.pdb and FableWin.pdb both carry `~CObservable void ()` with the compiler-generated bit, while its constructor is user-written; (2) retail bytes: the 20-byte body stores no class table, although the class has one, and only destroys the two lists (+0x0C, then +0x04); (3) match: the implicit form is a RELOCATION_MATCH; (4) name: both PDBs give ??1CObservable@NUISystem@@QAE@XZ, and ~CManager 0x0041E641 ends in a jump to it for its base. Fable.exe has it inline nowhere (that jump is the only reference); it turns pick-any because the compiler always emits such a function that way. `extern template` of ~_List_base keeps the two calls to 0x0042AC25 in this /O2 row, as in retail.
- 0x0042A1E3 and 0x006FC620 lose their generated names (DESCRIPTIVE.tsv).
- 0x006FB960 stays outside; its binding of 0x006FB5C0 under the old name stays too. Only the witness 0x006FBC50 goes.

**Home changes (HOME_CHANGE.tsv).** Two of the homes are neither template functions, members of a class template nor deleting destructors:

- 0x0042BEC0 ~CObservable: compiler-generated, by the flag in the class's own record of both PDBs (the four conditions stand under "Names of the rows' own functions").
- 0x004AFD80 CQuestManager::CActiveQuest::ContainsRegion: inline function of the shared header. The rows 0x004AFDD0 and 0x004B01B0 match retail with it inline: Fable.exe calls __find 0x004B74E0 there itself and compares the result with the end of the list, and has no call of 0x004AFD80 (`inline_places.py`: FOUND, both).

**Headers.**

| Header | Opt-in | User |
|---|---|---|
| engine/CSmallVector.h | FABLE_RETAIL_CSMALLVECTOR_PUSH_BACK: the (n, value) constructor, push_back, and the declarations of Allocate 0x006FAFE0 and resize 0x006FADE0. One existing #ifdef line (FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE) also lists the new macro | 0x006FA3F0 |
| engine/CDefendingCombatantInfo.h | FABLE_RETAIL_CCOMBATRING_DEBUGPRONGVECTORS: declares CCombatRing::DebugGetAllProngVectors 0x006EB8A0 (Ego_r.pdb, FableWin.pdb) | 0x006EB8A0 |

**Thin rows.** 0x0076BA70 and 0x0076BAC0 include that of 0x00768210. The last two are landed rows whose own text does not change; OPTION_S.tsv has a line for each by hand, so that the link check counts the three objects as one unit.

**Three specializations in a row: 0x0055CBE0** (NUISystem::CObservable::SetOwnedEvent). The /O2 row expands _List_base<CObserver*>::clear and ~_List_base and keeps unused copies of 47 and 62 bytes; the homes 0x0042A1E3 and 0x0042AC25 are size-mode bodies of 39 and 23 bytes. Its unused copy of ~list, which expands both, had 62 bytes too; the landed copies of ~list (0x0041E3F6, 0x0041E641, 0x0042BE7B) are a 5-byte jump to ~_List_base. No retail address is known for ~list itself.

1. All three are inline, so pick-any.
2. The bodies are the shared header's, token for token, with the same callees.
3. The first two copies are IDENTICAL to the homes, the copy of ~list to the three landed ones (comdat_cmp).
4. They are marked as scaffolding, not retail, in the row. optimize("s") stands around them, at their point in the row.
5. The forms that failed: extern template on the list or on _List_base (the copies stay), on both members (130 bytes against 141), on clear alone (147).

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).** None of these homes changes its kind or its name here.

| Row | Copy | Home | State |
|---|---|---|---|
| 0x0055CB10 | constructor of _List_base<NUISystem::CObserver*> | 0x0042AC0A | unused, at HEAD |
| 0x0055CBE0 | the same | 0x0042AC0A | unused, new; byte for byte the copy of the landed row 0x0055CB10 (PK_DEBT.tsv) |
| 0x0055CBE0 | ~list<NUISystem::CObserver*> | 0x0042AC25 | unused, new; byte for byte the copy of the landed row 0x0041E3F6 (PK_DEBT.tsv) |
| 0x0055CB10 | ~list<NUISystem::CObserver*> | 0x0042AC25 | unused, changed: 45 bytes with ~_List_base expanded at HEAD, now the 5-byte jump to the home 0x0042AC25; byte for byte the copy of the landed row 0x0041E3F6 (PK_DEBT.tsv) |
| 0x0042BEC0 | ~list<NUISystem::CObserver*> | 0x0042AC25 | unused, new; byte for byte the copy of the landed row 0x0041E3F6 (PK_DEBT.tsv) |
| 0x007FC8E0 | ~CDefPointer<CDefClassBase> | 0x0048550C | unused, at HEAD |
| 0x00AEBC90, 0x00AEBAF0 | vector<long>::push_back | 0x00485FF3 | unused, at HEAD |
| 0x00768210 | __destroy_aux and __copy of CDefPointer<const CThingBaseDef> | 0x005B26E9, 0x0071FA60 | used, at HEAD |
| 0x00768210, 0x0076BA70, 0x0076BAC0 | CDefPointer<const CThingBaseDef>'s deleting destructor | 0x005B1B5E | unused, at HEAD |
| 0x0076BA70, 0x0076BAC0 | the two of 0x00768210 | 0x005B26E9, 0x0071FA60 | unused, at HEAD |
| 0x006FB8F0, 0x006FBFD0, 0x006FC070, 0x006FCEA0 | ~CSmallVector<CEvent, 32> | 0x0066C000 | unused, at HEAD |
| 0x0074AB00 | CIntelligentPointer<CThing>::GetPItem | 0x00A01B50 | unused, at HEAD |

Every differing copy was compared with HEAD's byte for byte and by relocation: the ones marked at HEAD are the same, and no used one is new or changed.

**Held rows.** 0x0095D310, 0x0095D4C0 and 0x0095D590 (CAIStateGroup_RangedCombatUsePreferredFirePoint) stay at HEAD. With the shared headers, 0x0095D4C0 and 0x0095D590 write the class table of CIntelligentPointer<CThingCreatureBase> and with it its deleting destructor in the /O2 form (30 bytes). Retail's home 0x004D6915 is the size form (28 bytes), and the table refers to the copy, so it would be a used differing one. 0x0095D590 therefore keeps its own name for std::sort<CThing**, CThingCompare_Nearest> 0x0095E010, which stays split until these rows land (B_CONSTRUCT_2).

**Copies outside the kit.** 0x004B3810 binds 0x0044BFF0 under its STLport name. 0x004B3810 itself holds no copy: its new text only declares push_back (FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE), and HEAD's row-local body of it is gone. Ten landed rows hold copies under that name; they stay as at HEAD, and the home keeps its name and kind.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. New against HEAD: __false_type in 0x0055CB10, vector in 0x00721F70. All others are at HEAD.

| Models | Rows |
|---|---|
| CCharString | 0x004B8770 |
| __false_type | 0x004B8770 0x0055CB10 0x006F3260 0x006FC3E0 0x00721F70 0x00768210 |
| vector | 0x004B8770 0x006F3260 0x00721F70 0x00768210 |
| CObservable, CObserver, _Alloc_traits, _Const_traits, _Identity, _List_base, _List_iterator, _List_iterator_base, _List_node, _List_node_base, _Nonconst_traits, _Rb_global, _Rb_tree, _Rb_tree_base, _Rb_tree_base_iterator, _Rb_tree_iterator, _Rb_tree_node, _Rb_tree_node_base, _Select1st, binary_function, less, list, map, rebind, set, unary_function | 0x0055CB10 |
| pair | 0x0055CB10 0x006F3260 0x006FB8F0 0x006FBBD0 0x006FBEE0 0x006FBFD0 0x006FC070 0x006FC3E0 0x006FCB30 0x006FCB90 0x006FCEA0 0x006FD1E0 0x00768210 |
| allocator | 0x0055CB10 0x006F3260 0x00768210 |
| bidirectional_iterator_tag, forward_iterator_tag, input_iterator_tag | 0x0055CB10 0x006FC3E0 0x00768210 |
| _STLP_alloc_proxy | 0x0055CB10 0x00768210 |
| CAIFollowerList, CPlayerGui, CTBaseSingletonNoDefaultAlloc, CTCFollowed | 0x006D4D40 |
| CSmallVector | 0x006FAFE0 0x006FB5C0 0x006FB8F0 0x006FBBD0 0x006FBEE0 0x006FBFD0 0x006FC070 0x006FC3E0 0x006FCB30 0x006FCB90 0x006FCEA0 0x006FD1E0 |
| CEvent | 0x006FAFE0 0x006FB5C0 0x006FB8F0 0x006FBEE0 0x006FBFD0 0x006FC070 0x006FC3E0 0x006FCB30 0x006FCB90 0x006FCEA0 0x006FD1E0 |
| CKeyPairCompareLess | 0x006FBEE0 0x006FBFD0 0x006FC070 0x006FC3E0 0x006FCB30 0x006FCB90 0x006FCEA0 0x006FD1E0 |
| random_access_iterator_tag | 0x006FC3E0 0x00721F70 0x00768210 |
| CKillThing, CThingListIterator, SThingNode | 0x0071B200 |
| CThingList | 0x0071B200 0x007E92D0 |
| CTCThingOwner | 0x0071B200 0x00944E80 |
| CDefPointeeBase, back_insert_iterator | 0x00721F70 0x00768210 |
| CDefPointer | 0x00721F70 0x00768210 0x007FC8E0 |
| CCountedItem, CTCHeroMorph, CThingBaseDefPointerVector | 0x007223D0 |
| CTCBase | 0x007223D0 0x0074AB00 0x00768210 |
| CBaseIntelligentPointer, CEnginePrimitiveHandle, CIntelligentPointer, ListView, Node, PointerLink, Ref | 0x0074AB00 |
| CRetailMap, CTCObjectAugmentations, _Vector_base, output_iterator_tag | 0x00768210 |
| CThing | 0x00768210 0x007FC8E0 0x00944E80 |
| CFilter_Bind2, CTCAvoidRegionExit, CThingFilter_HasTC, CThingFilter_HasTCOfLeafType, CThingFilter_InMap, CThingSearchTools, CWorldMap | 0x007E92D0 |
| CDefClassBase, CDefPointee, CTCBoss, CTCKraken, CTCTargeted, CThingCreatureBase, CThingPointerList, SListNode | 0x007FC8E0 |
| CAIBrain, CAIStateGroup_WorkHammerAnvil, CTCUserActionPointBase, CThingWorker, CWorld | 0x00944E80 |
| SEmitterNode | 0x00AEBAF0 |
| CParticleEmitter, CParticleEmitterManager | 0x00AEBAF0 0x00AEBC90 |
| CEmitterList, CEmitterListIterator, CEmitterListNode | 0x00AEBC90 |

**Tests.** 0x007CA350 has a new test. All others keep theirs. `logs/kit_tests.log`.

**Call targets.** Every call and data reference of the 66 functions was compared with retail before the build: 328 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_EVENTVEC_QUEST_1, animation event vectors, combat rings and quest lists use the homes' names
- Body: 66 rows. The vector helpers of the animation event manager, the combat rings of CDefendingCombatantInfo, the quest manager's region and name lists and the observer list use the shared STLport and engine headers, so 30 names have one spelling, 19 of them on the original list.
