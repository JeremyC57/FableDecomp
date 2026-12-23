# B_UIQUEST_1: theme stack, hit events, dialog, test quest and ability rows use the homes' names

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_UIQUEST_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 4b46102a5a. Gated at f8f18f027f. It needs no other open kit. Ten shared headers get an add-only opt-in each, off by default; no compiler flag changes to or from /Gr.

Homes: 0x004298F3, 0x0042990F, 0x0042992B, 0x004A8F50, 0x004AA0D0, 0x004ADB50, 0x005C0C99, 0x005D8C6A, 0x005F79BD, 0x005F8220, 0x005F82FB, 0x0061A8A0, 0x00623390, 0x00623E90, 0x00624760, 0x00624C90, 0x006689E0, 0x006B62B0, 0x00885D90, 0x00885E60, 0x008893D0, 0x008E60D0 (strong at HEAD, pick-any here).

Two landed objects outside the kit hold a copy that differs from its home: 0x00877EB0 and 0x00877F40, both of 0x006689E0 `ThingFilter_OverlappingSphere::operator()`. Both copies are pick-any, stand there at HEAD under the same name and in the same bytes, and nothing in their objects refers to them. They behave the same as the home (RS4, COVERAGE.tsv.gz: verdict "same", 90 runs, every block run in home and copy). The home comes first in link order (catalog position 33205; the two rows 50229 and 50230). They stay under the owner decision of 2026-12-23 on harmless copies and are named in DIFFCOPY_OK.txt. For all other names step 6b found every outside copy identical to its home (121 of 123).

## 1. What changes

**Problem.** The homes below are right, but their rows or the callers wrote the containers, elements and classes out themselves, so one function had several names and a link had open names. The rows now take the real classes and STLport from the shared headers.

**Names closed: 44, 27 of them on the original list.** Every landed row binds one spelling, and no landed object uses a copy under it that differs from the home.

| Group | Homes |
|---|---|
| Environment theme stack: CThemeWeight | 0x00885CA0 __uninitialized_copy, 0x00885DD0 uninitialized_fill_n, 0x00888EE0 vector's operator=, 0x00889010 _M_insert_overflow |
| Environment theme stack: CEnvironmentThemePriorityStackEntry | 0x006B6710 and 0x00889300 __uninitialized_copy (const and plain source), 0x00889230 __uninitialized_fill_n, 0x008893D0 __copy_backward, 0x008895F0 fill |
| CTCEntityEvents::GetEvent | 0x008D4A90 (CEventHitBy, flourish), 0x008D4B50 (CEventHitBy, decapitate), 0x008D4C10 (CEventHitBySpecialAbility), 0x008D4E30 (CEventHitThing) |
| Test quests | 0x004AA0D0 __uninitialized_fill_n<CTestQuest*>, 0x00623390 __copy_backward<CTestQuest*>, 0x004ADB50 vector<CTestQuest>::_M_insert_overflow, 0x00624A30 its operator=, 0x0061A8A0 CTCInventoryQuests::GetTestQuestsToDisplay |
| Hero abilities | 0x005EDEA3 CTCInventoryAbilities::GetAbilityMaximumLevel, 0x005F79BD __uninitialized_copy, 0x005F7C13 __copy_backward and 0x005F8220 uninitialized_fill_n of EHeroAbility. 0x005EEEE6 UpgradeAbility and 0x005EEF84 ForceAbilityLevelTo become thin rows of 0x005EDEA3 (one unit, one strong GetAbilityMaximumLevel) |
| Others | 0x008E60D0 CThingSearchTools::GetAllThingsInRoughArea<CThing, vector<CThing*>, ..>, 0x00582027 CTCInventory::GetQuickAccessNextFreeSlot (0x0058509F OnItemAdded becomes a thin row of it: one unit, one strong definition), 0x005C0C99 CDefinitionManager::GetDef<CInventoryCategoryDef>, 0x005D8C6A CPersistContext::TransferMap<long, unsigned long>, 0x00657BA0 NPlayerGui::CDrawAbilityButtonsPC::GetExpressionPositionMapping |

**Names that stay open** although a row of the kit binds or defines them. The other callers are outside the kit.

| Name's address | Why |
|---|---|
| 0x004298F3, 0x0042990F, 0x0042992B | the class tables name the vector form (??_E), the rows define the scalar form (??_G), as at HEAD |
| 0x00436AC0 | 0x006AEE40, 0x00799FB0 and 0x007F7810 call it through vector classes of their own |
| 0x0049C6F0, 0x0049C700 | 0x007FDB10 |
| 0x006B58F0 | 0x006B6670 |
| 0x00885ED0 | its own row |
| 0x005C2AA9, 0x005EE02E, 0x006AC690 | 0x005C2AD8 and its own row; 0x005EE0E7 for the other two |
| 0x005F9495, 0x005F9633 | 0x005F9BCD; 0x005F9DF8 |

**Rows (74).** 0x00889300 0x008893D0 0x006B6710 0x00889DA0 0x00885CA0 0x00885DD0 0x00885E60 0x00885D90 0x008890F0 0x00889440 0x00888EE0 0x00889650 0x008895F0 0x008E60D0 0x008E57D0 0x006689E0 0x006FE5B0 0x008D4A90 0x008D1330 0x008D4B50 0x008D4C10 0x008D1440 0x008D4E30 0x008D17B0 0x004298F3 0x0042983F 0x0042990F 0x0042984F 0x0042992B 0x0042982F 0x004AA0D0 0x004ADB50 0x0061A8A0 0x0061AB30 0x00624760 0x005D8C6A 0x005D7FAB 0x00657D90 0x0041CADC 0x0041CB70 0x0041CBE4 0x00429837 0x00429847 0x00429857 0x0061A9D0 0x0061AA80 0x0061AC60 0x0061AD60 0x00623E90 0x00657BA0 0x0041CC11 0x00624C90 0x004A0D90 0x005EDEA3 0x005F79BD 0x005F8220 0x005F82FB 0x0058509F 0x005C0C99 0x005C024A 0x005EEEE6 0x005EEF84 0x005F3ECA 0x005F3F14 0x005F1B10 0x005F519F 0x00582027 0x005BFCD9 0x005C0121 0x005F9495 0x005F9633 0x006B62B0 0x00623390 0x004A8F50

**Names of the rows' own functions.** SELF_SYMBOLS.tsv lists the new ones; the old ones are in `logs/HAND.tsv`. The points to look at:

- 0x006B62B0 is the implicit copy constructor of CEnvironmentThemePriorityStackEntry; its name does not change. HEAD wrote it out in a class of its own, strong. The owner's four conditions: both PDBs flag it as compiler-generated; the retail body copies the members in order and stores no vftable; the emitted body matches; the name is that of both PDBs. A helper in an anonymous namespace makes the compiler emit it (scaffolding, marked). Without this change 0x00889300 and 0x00889DA0 gain a pick-any copy beside a strong home.
- 0x004A8F50 keeps its name, CTestQuest::operator=. Ego_r.pdb flags this copy assignment as compiler-generated. The kit does not make it implicit and does not use the owner's rule on constructors and destructors: HEAD's written body now stands inline in the class (scaffolding, behind an opt-in of the shared header), so the home is pick-any. The rows that copy CTestQuest records emit the same function as a pick-any copy, and beside a strong home each new one would stop the link. Fourteen copies were compared with the new home, all IDENTICAL (comdat_cmp): outside the kit 0x004AA580, 0x006237C0, 0x00623C80, 0x00623F80, 0x006243D0 and 0x00624A30; in the kit 0x0061A8A0, 0x0061A9D0, 0x0061AA80, 0x0061AB30, 0x0061AC60, 0x0061AD60, 0x00623E90 and 0x00624760.
- 0x005BFCD9 is NInventory::CCategory's constructor and 0x005C024A CTCInventoryBase::AddCategory (Ego_r.pdb, FableWin.pdb).
- 0x005F9495 and 0x005F9633 keep their names and kinds; they only call the homes under the right names.
- 0x008D4A90 and its sisters: the filters that no PDB places in a named namespace stand in an anonymous one, as FableWin.pdb has them.

**Headers.**

| Header (engine/) | Opt-in | User |
|---|---|---|
| CCategory.h | FABLE_RETAIL_CCATEGORY_CTOR_DTOR_DECL: constructor, destructor and SetCategoryThingAssociation, declared only | 0x005BFCD9, 0x005C024A |
| CEnvironmentThemePriorityStackEntry.h | FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS: access to the private struct | 0x00885CA0, 0x00885D90, 0x00885DD0, 0x00885E60, 0x00888EE0, 0x008890F0 |
| CTCInventoryAbilities.h | FABLE_RETAIL_CTCINVENTORYABILITIES_FORCEALLLEVELS_DECL: two declarations | 0x005F3ECA, 0x005F3F14 |
| CTestQuest.h | FABLE_RETAIL_CTESTQUEST_ASSIGN_INLINE_BODY: the copy assignment written out inline | 0x004A8F50 |
| CThingFilter_OverlappingSphere.h | FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_FORCEINLINE: retail expands the call operator in these rows | 0x006FE5B0, 0x008E60D0 |
| NEntityEvents_CEventHitBy.h | FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBYSPECIALABILITY_TYPE: StatGetType and GetType | 0x008D4B50 (with 0x008D4C10) |
| NEntityEvents_CEventHitThing.h | FABLE_RETAIL_NENTITYEVENTS_CEVENTHITTHING_FLOURISH: IsFlourish and StatGetType | 0x008D4E30 (with 0x008D17B0) |
| NUISystem_CControllerDisconnect.h | FABLE_RETAIL_CCONTROLLERDISCONNECT_OVERRIDES: two virtual overrides, declared only | 0x0041CBE4 |
| NUISystem_COk.h | FABLE_RETAIL_COK_OVERRIDES: the same | 0x0041CB70 |
| NUISystem_CYesNo.h | FABLE_RETAIL_CYESNO_OVERRIDES: the same | 0x0041CADC |

Static assertions below an insertion keep their line through FABLE_STATIC_ASSERT_AT.

**Thin rows.** 0x008D1330 includes the source of 0x008D4A90; 0x008D4C10 and 0x008D1440 that of 0x008D4B50; 0x008D17B0 that of 0x008D4E30; 0x004298F3, 0x0042983F and 0x00429847 that of 0x0041CADC; 0x0042990F, 0x0042984F and 0x00429857 that of 0x0041CB70; 0x0042992B, 0x0042982F and 0x00429837 that of 0x0041CBE4; 0x00657D90 that of 0x00657BA0.

**Specializations in two rows** (scaffolding, not retail; the five conditions). In both, extern template and the landed opt-ins failed, the bodies are the shared header's token for token with the same callees, the copies are IDENTICAL to the homes (comdat_cmp), and the row names the failed forms.

- 0x004A0D90 CWorld::LoadQuestsFromFile: two forced-inline ones, __uninitialized_copy and __uninitialized_fill_n for CCharString; homes 0x0044B120 and 0x0044B150.
- 0x005C0C99: one forced-inline one, CDefPointer<const CInventoryCategoryDef>::SetDynamicCast; home 0x005C09F6. The row is compiled with a frame pointer, the home without one, so optimize("y") stands around it at its point in the row.

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).** None of these homes changes its kind or its name here.

| Row | Copy | Home | State |
|---|---|---|---|
| 0x0061AD60 | _Construct<CRGBColour> | 0x0045BB8F | unused, new; byte for byte the copy of the landed row 0x0082C690 (PK_DEBT.tsv) |
| 0x0061AD60 | CDefPointer<const CInventoryDef>::Release and its destructor | 0x00484FF9, 0x0048548B | unused, at HEAD |
| 0x004A0D90 | list<CStringParserCommentBoundaries>'s destructor; vector<char>'s size constructor | 0x004046B0; 0x00410F30 | unused; used; both at HEAD |
| 0x005F1B10, 0x005F519F | CVectorMap::LowerBound, NUISystem::CAction's destructor | 0x0040F020, 0x0053FD00 | used, at HEAD |
| 0x005F1B10, 0x005F519F | HasTC and three iterator members | 0x004118C0, 0x0041C7A0, 0x0041C7C0, 0x0041C830 | unused, at HEAD |
| 0x005F1B10 | two map operator[] | 0x005F9E60, 0x005F9EA5 | used, at HEAD |
| 0x005F519F | bitset<274>::test, vector<pair<long, long> >::push_back, two UI getters | 0x00410DE0, 0x005947B6, 0x005EEFF2, 0x005F4C8F | used, at HEAD |

Every differing copy was compared with HEAD's byte for byte and by relocation: the ones marked at HEAD are the same, and no used one is new or changed. The unused copy of 0x005C09F6 in 0x005C0121, which differed at HEAD, is gone: the row writes the assignment out inside its GetDef copy, and that copy equals the home 0x005C0C99.

0x005F519F now emits uninitialized_fill_n<EHeroAbility*> under its home's spelling (0x005F8220); that copy and the one of vector<EHeroAbility>(unsigned int) (0x005F8EC0, different at HEAD) are identical to their homes.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. All are at HEAD.

| Models | Rows |
|---|---|
| CControllerDisconnect | 0x0041CC11 |
| CCategory, CCharString, CDefinitionManager, CGameDefinitionManager, CTCBase, CThing | 0x005C0121 |
| CTCInventoryBase | 0x005C0121 0x005D7FAB |
| vector | 0x005C0121 0x005F9495 0x005F9633 0x00889440 |
| allocator | 0x005C0121 0x005F9495 0x00889440 |
| CBase, CTCInventoryStats | 0x005D7FAB |
| CPersistContext | 0x005D7FAB 0x005D8C6A |
| CAbilityDef | 0x005F1B10 |
| _STLP_alloc_proxy | 0x005F9495 |
| __false_type | 0x005F9495 0x005F9633 0x00889440 |
| random_access_iterator_tag | 0x005F9633 0x00889440 |
| CThingGameObject | 0x006FE5B0 |
| CDefString, CEnvironmentThemePriorityStackEntry, CThemeWeight | 0x00889440 |
| CEventFilter_HitWithFlourish | 0x008D4A90 |
| CEventFilter_HitWithDecapitate | 0x008D4B50 |
| CEventFilter_HitThingWithFlourish | 0x008D4E30 |
| CThingFilter_CanCollideOrInteractWithThing | 0x008E57D0 0x008E60D0 |

**Tests.** 0x005F8220 has a new test. All others keep theirs. `logs/kit_tests.log`.

**Call targets.** Every call and data reference of the 74 functions was compared with retail before the build: 1247 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_UIQUEST_1, theme stack, hit events, dialogs, test quests and hero abilities use the homes' names
- Body: 74 rows. The vector helpers of the environment theme stack, the test quests and the hero abilities, four GetEvent instances and the three dialog classes use the shared STLport and engine headers, so twenty-seven names have one spelling.
