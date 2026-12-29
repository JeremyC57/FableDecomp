# C_NIPT2_1: CIntelligentPointer family, part 1: rows that call by a helper name or keep their own pointer class stand on the shared headers, 63 rows

Account C link-first kit, from the combined order (CIntelligentPointer, part 1), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Measured against Fable.exe, on the objects of the trial:** `EXE C_NIPT2_1 rows 63 equal to Fable.exe 63 other bytes 0 other target 0`; `RETAIL rows 63 EQUAL 63` (exception tables, strings and unwind blocks too).
- **63 rows: 60 of the 65 of the order, 0x008CEB50, 0x00970190 from the third part (C_NIPT2_3), and 0x00911630, which joined because of a class table (its own point below).** 0x006F89F0 is left out because HEAD has the shared form already. 0x00963640 keeps the text of HEAD, which has the shared form as well. 0x008081B0 and 0x00807320 stay at the text of HEAD: the functions they call get their names only in C_NIPT2_3. 0x006A2BA0 (tc_carrying.cpp, no caller) keeps the text of HEAD: it has the bytes of the copy constructor of `CIntelligentPointer<CThing>`, whose home is 0x004A9730 with 19 callers. It must be the constructor of a class that begins with such a pointer, and no class of the PDBs for that file has one; so its name stays open.
- **0x0080DEC0 and 0x0080E1A0 are the two constructors of `CIsFirstElementEqualTo`,** a class of tcd_explosion.cpp in an unnamed namespace, not copies of 0x004A9730 as their names at HEAD said. FableWin.pdb and Ego_d.pdb have both names only in tcd_explosion.obj; the class records of Ego_r.pdb and FableWin.pdb say 8 bytes, one private member `Value`, one written constructor, the copy constructor written by the compiler. The class stands in the new header engine/CIsFirstElementEqualTo.h.
- **Which address is which constructor was measured, because the bytes are the same.** A small file with the same calls (a temporary predicate given to `remove_if` or `find_if`, as in `CTCDExplosion::FrameUpdate` 0x0080D750) was compiled, and the order of the functions in the object was read. In all six forms VC7.1 writes the copy constructor before the constructor of `pair<.., int>` and before `__find_if`, and the constructor from a pointer after `__find_if` and before `make_pair`. Fable.exe has 0x0080DE90 (converting constructor of the pair), **0x0080DEC0**, 0x0080DEF0 (constructor of `pair<.., int>`), .. 0x0080E060 (`__find_if`), **0x0080E1A0**, .. 0x0080E200 (`make_pair`). So 0x0080DEC0 is the copy constructor and 0x0080E1A0 the constructor from a pointer. A named predicate variable puts both after `__find_if`, which Fable.exe does not have.
- **A function of their own in 0x0080DEC0 and 0x0080E1A0, not retail's** (`Copy_CIsFirstElementEqualTo`, `Make_CIsFirstElementEqualTo`): the class is local to its file, so VC7.1 writes the constructor only when something in the file uses it, and a test can reach it only through that. In 0x0080E1A0 `inline_depth(0)` round it keeps the constructor from being expanded there. Both are named in the files.
- **The class tables in the objects of 0x00954690 and 0x00911630** had the stand-in name `CIntelligentPointerTarget` at HEAD, which stood for two tables: 0x01238C6C, `CIntelligentPointer<CThing>`, in 0x00954690 and 0x0125C29C, `CIntelligentPointer<const CThingGameObject>`, in 0x00911630 (the type descriptors in front of the tables say so). Both rows have the shared class now, and no binding of the stand-in is left. 0x00911630 joined for this: with only one of the two cured, the name would have stood for the wrong table. `CIntelligentPointerConstThing`, table 0x01237F1C, is `CIntelligentPointer<const CThing>` in 0x00911630 too. Fable.exe has the three addresses where the functions write them (VT_GONE.tsv, three lines).
- **0x00911630 had 15 classes and three enums of its own at HEAD; one class is left,** `CAIStateGroup_Guard`, which has no shared header (LOCAL_KEPT.tsv). Its unused message filters and its unused pointer class with table 0x01244344 (`CIntelligentPointer<CThingBuilding>` in Fable.exe) are gone. The two actions and their enums have the names of engine/CAIStateGroupBase.h.
- **0x00941210 and 0x0096F770 have the statements of the debug build now** (FableWin.exe 0x02B9B3B0 and 0x02C6D4C0, read with the block records of FableWin.pdb): `PHopscotchBoard = board;` and three times `PTarget = enemy;`, no helper function, no statement written to fit. What gives them the bytes of Fable.exe is that the body of the template function they call is in sight, as in the original files (0x00941450 and 0x00970190 follow their callers): VC7.1 then knows that the pointer they pass does not escape. 0x0096F770 without the body: 698 bytes in place of 674. One form differs from the debug build: 0x0096F770 calls `PeekTC(TCI_ENTITY_EVENTS, &events)`, as 0x00954C60 does, where the debug build calls `PeekTC(&events)`. Same bytes; but the second form also leaves an unused copy of 67 bytes in the object, whose home 0x005D86E5 has 75.
- **0x00970190 comes into the kit because 0x0096F770 calls it by its real name now,** `CTCEntityEvents::GetEvent<CEventHitBy, CIsHitEventHitAndKnockedDownBy>` (at HEAD the call has the stand-in name `CTCLightningTarget::CanBeTargeted`). The row is thin: it instantiates the member template of engine/CTCEntityEvents.h, as 0x008D47A0 does. The filter class stands in engine/NEntityEvents_EventFilters.h behind a new switch.
- **0x008B97E0 stands on engine/CThing.h now.** Its argument of SetPItemRemoved is made by the converting constructor, as in FableWin.exe (0x02A1AA70), switch FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE; with the copy constructor VC7.1 swaps edi and esi (the length, 237 bytes, stays).
- **engine/CIntelligentPointer_SizeDeletingDtor.h is new in 0x0078E700, 0x00792430, 0x00793C00, 0x00797890, 0x0096C2E0 and 0x0097B900.** With it the copy of the deleting destructor of `CIntelligentPointer<CThingCreatureBase>` in these rows has the 28 bytes of its home 0x004D6915, without it 30. The rows' own bytes are the same with and without. The landed 0x00962C10 and 0x00963640 do the same.
- **Kept from the text of HEAD, not retail's:** the switch FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33 in 0x008BA3C0 (it gives the copy of `GetSubDef<CCarryableDef>` the bytes of its home 0x005CC10E).
- **Landed switches of the shared headers that are new in a row and act on the code, each measured by leaving it out:**

| Switch | Row | Without it |
|---|---|---|
| FABLE_RETAIL_SCORPION_KING_ACTIVATE_PASS30 with FABLE_RETAIL_CTHING_HASTC_FORCEINLINE | 0x0078F4D0, 0x008F5060, 0x008F5220, 0x008F5490 | own bytes the same; the unused copy of `GetTCDriver<CTCDPhysicalObstruction>` has 27 bytes, its home 0x007890EA has 39 (0x008DD0F0 uses the same pair at HEAD) |
| FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY | 0x008BA3C0, 0x0096C2E0 | own bytes the same; the unused copies of `CDefPointer<CDefClassBase>::Release` and of the destructor have 27 bytes, their homes 0x00485033 and 0x0048550C have 24 |
| FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x0078F4D0, 0x008F5060, 0x008F5220, 0x008F5490 | own bytes the same; the object holds 18 more unused copies of `vector<CIntelligentPointer<CThing> >` functions |
| FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT | 0x008BA220 | same length (323 bytes), other bytes |
| FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE | 0x006A3DA0 | does not compile: it declares and defines `Insert(const K&, const V&)` |
| FABLE_RETAIL_PLAYER_ISMAINPLAYER_OUTOFLINE | 0x008BA3C0 | does not compile: it declares `CPlayer::IsMainPlayer` |
| FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE | 0x008CD5A0 | does not compile: it defines the constructor of two vectors |
| FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE | 0x00698430 | 62 bytes in place of 56 |
| FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23 | 0x0096F770 | same length (674 bytes), other bytes |
| FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY_MASK_PASS26 | 0x00941210 | own bytes the same; the copy of `GetPBestThing` has 114 bytes, its home 0x00941450 has 148 |
| FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST | 0x00941210 | own bytes the same; the copy of `GetPBestThing` has 144 bytes in place of 148 |
| FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY (body of the called template in sight) | 0x008B8D30, 0x008C8380, 0x008C87A0 | 505, 473 and 437 bytes in place of 501, 461 and 434 |
| FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY (the same) | 0x0096C2E0, 0x0097B900 | same length (524 and 410 bytes), other bytes |

- **0x00692F30 writes a member through `const_cast`.** GetPrecedingAction is const in both PDBs and sets PItemRemoved; the shared header has the member without `mutable`.
- **Explicit instantiations.** Eight rows have one, as at HEAD. In six of them (the pointer constructors 0x004A96F0 0x004A9730 0x004B6830 0x006C4CE0 and the pair constructors 0x0080DEF0 0x0080DF20) it was the whole class, now it is the one member; 0x0080E200 instantiates the one function as before, 0x00970190 the one member, with its real class name. 0x0080DEC0 and 0x0080E1A0 have none any more. New is the one of `Insert` in 0x006A3DA0. This row also declares `push_back` 0x006A3CD0 as a specialization, so that it is called and not expanded, as in Fable.exe.
- **Names that only one PDB has (FableWin.pdb):** `CVectorMap<long, CIntelligentPointer<CThing>, ..>::Insert` 0x006A3DA0 and the inline members GetInterruptionGroupID, HasSpellBeenReleased, SetPItemRemoved, SetAICasting, SetDistanceToDash and SetEnflameActionInitialised.
- **Classes of their own that stay:**

| Class | Row | Result of the try |
|---|---|---|
| CIsHopscotchBoard | 0x00941210 | no shared header; FableWin.pdb has this filter in ai_state_group_kid_watch_hopscotch.obj only |
| CCreatureAction_CastWillHealLifeSpell | 0x008B97E0 | no shared header; derived from the shared CCombatActionBase |
| CAIStateGroup_MinionWalkToMarker | 0x00921630 | no shared header; derived from the shared CAIStateGroupBase |
| CClass_006873d0 | 0x006873D0 | owner class not known at HEAD, descriptive name of HEAD kept; nothing to try |
| CClass_00687420 | 0x00687420 | owner class not known at HEAD, descriptive name of HEAD kept; nothing to try |
| CClass_0079f910 | 0x0079F910 | owner class not known at HEAD, descriptive name of HEAD kept; decided name CTCWillLightning::SetTargetOverride is an order of C_NIPT2_2 |
| CClass_007f3b10 | 0x007F3B10 | owner class not known at HEAD, descriptive name of HEAD kept; nothing to try |
| CClass_007f3b60 | 0x007F3B60 | owner class not known at HEAD, descriptive name of HEAD kept; nothing to try |
| CClass_007fcd00 | 0x007FCD00 | owner class not known at HEAD, descriptive name of HEAD kept; nothing to try |
| CClass_0084b1c0 | 0x0084B1C0 | owner class not known at HEAD, descriptive name of HEAD kept; decided name CQuestManager::SetMostRecentValidUsedTarget is an order of C_NIPT2_2 |
| CClass_008abc90 | 0x008ABC90 | owner class not known at HEAD, descriptive name of HEAD kept; decided name CTCTargetingPlayer::SetPTargetOnlyThing is an order of C_NIPT2_3 |
| CTargetAndThing_0078e700 | 0x0078E700 | owner class not known, descriptive name of HEAD kept; nothing to try |
| CTargetAndThing_00792430 | 0x00792430 | owner class not known, descriptive name of HEAD kept; nothing to try |
| CTargetAndThing_00793c00 | 0x00793C00 | owner class not known, descriptive name of HEAD kept; nothing to try |
| CTargetAndThing_00797890 | 0x00797890 | owner class not known, descriptive name of HEAD kept; nothing to try |
| SThingPointerWithFlag_00883180 | 0x00883180 | owner class not known, descriptive name of HEAD kept; nothing to try |
| CAIStateGroup_Guard | 0x00911630 | no shared header; derived from the shared CAIStateGroupBase, as in 0x008FD6E8 and 0x008FF620 |

## 1. What changes

63 rows. 8 functions take another name; the others keep theirs and only call by better names. Shared headers: 16 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NIPT2_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x004AB270 | `void CClass_004ab270::AssignTarget_004ab270(CBaseObject *)` | `void CTCHero::SetTeleportParticle(CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006A3DA0 | `void CVectorMap_Things::Add(unsigned long const &, CIntelligentPointer const &)` | `void CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing>>>::Insert(long const &, CIntelligentPointer<CThing> const &)` | FableWin.pdb, Ego_d.pdb |
| 0x0072A4A0 | `void CClass_0072a4a0::AssignTarget_0072a4a0(CBaseObject *)` | `void NCameraModes::CScriptModuleBase::SetPCameraPoint(CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007C76D0 | `void CClass_007c76d0::AssignTarget_007c76d0(CBaseObject *)` | `void CTCTurncoat::SetTurncoatOriginator(CThing *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0080DEC0 | `CIntelligentPointer<CThing>::CIntelligentPointer<CThing>(CIntelligentPointer<CThing> co...` | ``anonymous namespace'::CIsFirstElementEqualTo::CIsFirstElementEqualTo(0x41ace303::CIsFirstElementEqualTo const &)` | FableWin.pdb, Ego_d.pdb |
| 0x0080E1A0 | `CIntelligentPointer<CThing>::CIntelligentPointer<CThing>(CIntelligentPointer<CThing> co...` | ``anonymous namespace'::CIsFirstElementEqualTo::CIsFirstElementEqualTo(CIntelligentPointer<CThing> const &)` | FableWin.pdb, Ego_d.pdb |
| 0x008CFFE0 | `void GameScriptThingNative::InitFromThing(CBaseObject const &)` | `void CGameScriptThing::InitFromThing(CThing const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00970190 | `bool CTCEntityEventsMethods::GetEvent<NEntityEvents::CEventHitBy, NEntityEvents::CIsHit...` | `bool CTCEntityEvents::GetEvent<NEntityEvents::CEventHitBy, NEntityEvents::CIsHitEventHitAndKnockedDownBy>(NEntityEvents::CEventHitBy **, NEntityEvents::CIsHitEventHitA...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004AD520 | `void std::vector<CIntelligentPointer<CThing>>::push_back(CIntelligentPointer<CThing> const &)` | 0x0078F4D0, 0x008F5060, 0x008F5220, 0x008F5490 |
| 0x004C08C0 | `bool NGraphicAppearance::CTCGraphicAppearance::GetDummyObject(CCharString const &, long, unsigned long, C3DVector &, ...` | 0x008F5060, 0x008F5220, 0x008F5490 |
| 0x0056D050 | `bool CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName, CThing>(CThingFilter_HasScriptName const &, CThing...` | 0x00921630, 0x0097B900 |
| 0x006A3CD0 | `void std::vector<std::pair<long, CIntelligentPointer<CThing>>>::push_back(std::pair<long, CIntelligentPointer<CThing>...` | 0x006A3DA0 |
| 0x007AED40 | `long CTCBoss::GetStrikesSinceHitHero(void)` | 0x0096C2E0 |
| 0x007FD4B0 | `CThing * CTCDPhysicalObstruction::Create(C3DVector const &, C3DVector const &, float)` | 0x008F5220, 0x008F5490 |
| 0x0080C500 | `CThing * CTCDExplosion::Create(long, C3DVector const &, C3DVector const &)` | 0x007FBE50, 0x008F5220 |
| 0x00877C40 | `bool NCameraModes::CTools::IsLineOfSight(C3DVector const &, C3DVector const &, C3DVector &, C3DVector &, float &, CTh...` | 0x00698430, 0x007FBE50, 0x0096F770 |
| 0x009652C0 | `CThing const * CAIStateGroup_RecoverStealableItem::FindPTargetPoint(void) const` | 0x00965320 |
| 0x0097D6F0 | `EAIActionReturn CAIStateGroupBase::AIAction_LookAtThing(EAIActionRepeat, CIntelligentPointer<CThing const>, long, float)` | 0x00911630 |
| 0x0097E380 | `EAIActionReturn CAIStateGroupBase::AIAction_MoveToThingProximity(EAIActionRepeat, CIntelligentPointer<CThing const>, ...` | 0x00911630 |
| 0x00A01B90 | `void CBaseIntelligentPointer::SetPItem(CBaseObject *)` | 0x00883180 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x00911630, 0x00965320 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 47 rows |
| 0x0123E7D8 | `const CIntelligentPointer<CThingCreatureBase>::`vftable'` | 0x0078E700, 0x00792430, 0x00793C00, 0x00797890, 0x0096C2E0, 0x0097B900 |
| 0x0125C29C | `const CIntelligentPointer<CThingGameObject const>::`vftable'` | 0x00911630 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0080DEC0 CIntelligentPointer<CThing> -> CIsFirstElementEqualTo, 0x0080E1A0 CIntelligentPointer<CThing> -> CIsFirstElementEqualTo.

**Not a plain rename.** The local copies of CIntelligentPointer had a virtual function of a made-up name where the destructor stands, so that the class tables 0x01238C6C and 0x0123E7D8 in the objects named functions that do not exist. Some rows also called by a helper name or kept classes of their own, so that a caller and the function it calls did not have one name. The kit has 63 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | - | - | 1 | 0 | 0x00911630 0x00965320 |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0, 1 | 1 | 0 | 57 rows |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | - | - | 1 | 0 | 0x0078E700 0x00792430 0x00793C00 0x00797890 0x0096C2E0 0x0097B900 |
| 0x0125C29C | `CIntelligentPointer<const CThingGameObject>` | 1 | - | - | 1 | 0 | 0x00911630 |

**Renamed homes.** 8 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x004AB270 | `?AssignTarget_004ab270@CClass_004ab270@@QAEXPAVCBaseObject@@@Z` | `?SetTeleportParticle@CTCHero@@QAEXAAVCThing@@@Z` |
| 0x006A3DA0 | `?Add@CVectorMap_Things@@QAEXABKABUCIntelligentPointer@@@Z` | `?Insert@?$CVectorMap@JV?$CIntelligentPointer@VCThing@@@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@@QAEXABJABV?$CIntelligentPointer@VCThing@@@@@Z` |
| 0x0072A4A0 | `?AssignTarget_0072a4a0@CClass_0072a4a0@@QAEXPAVCBaseObject@@@Z` | `?SetPCameraPoint@CScriptModuleBase@NCameraModes@@QAEXAAVCThing@@@Z` |
| 0x007C76D0 | `?AssignTarget_007c76d0@CClass_007c76d0@@QAEXPAVCBaseObject@@@Z` | `?SetTurncoatOriginator@CTCTurncoat@@QAEXPAVCThing@@@Z` |
| 0x008CFFE0 | `?InitFromThing@GameScriptThingNative@@QAEXABVCBaseObject@@@Z` | `?InitFromThing@CGameScriptThing@@AAEXABVCThing@@@Z` |
| 0x00970190 | `??$GetEvent@VCEventHitBy@NEntityEvents@@VCIsHitEventHitAndKnockedDownBy@2@@CTCEntityEventsMethods@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABVCIsHitEventHitAndKnockedDownBy@2@@Z` | `??$GetEvent@VCEventHitBy@NEntityEvents@@VCIsHitEventHitAndKnockedDownBy@2@@CTCEntityEvents@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABVCIsHitEventHitAndKnockedDownBy@2@@Z` |
| 0x0080DEC0 | `??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z` | `??0CIsFirstElementEqualTo@?A0x41ace303@@QAE@ABV01@@Z` |
| 0x0080E1A0 | `??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z` | `??0CIsFirstElementEqualTo@?A0x41ace303@@QAE@ABV?$CIntelligentPointer@VCThing@@@@@Z` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x004AD520 | `?push_back@?$CRetailVector@V?$CIntelligentPointer@VCThing@@@@@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` | `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` | 0x008F5490 |
| 0x004AD520 | `?push_back@CIntelligentPointerVector@@QAEXABUCIntelligentPointer@@@Z` | `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` | 0x0078F4D0 |
| 0x004AD520 | `?push_back@CIntelligentPointerVector@@QAEXABUCIntelligentPointerThing@@@Z` | `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` | 0x008F5060 0x008F5220 |
| 0x004C08C0 | `?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@JKPAVC3DVector@@PAVCRightHandedSet@@M@Z` | `?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z` | 0x008F5060 0x008F5220 0x008F5490 |
| 0x0056D050 | `?GetPFirstThing@CThingSearchTools@@QBE_NABVCThingFilter_HasScriptName@@PAPAVCThing@@@Z` | `??$GetPFirstThing@VCThingFilter_HasScriptName@@VCThing@@@CThingSearchTools@@QBE_NABVCThingFilter_HasScriptName@@PAPAVCThing@@@Z` | 0x00921630 0x0097B900 |
| 0x006A3CD0 | `?PushBack@CKeyedThingVector@@QAEXABUSKeyedThing@@@Z` | `?push_back@?$vector@U?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$allocator@U?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAEXABU?$pair@JV?$CIntelligentPointer@VCThing@@@@@2@@Z` | 0x006A3DA0 |
| 0x007AED40 | `?GetValue@CTCEnvironmentValue@@QAEJXZ` | `?GetStrikesSinceHitHero@CTCBoss@@QAEJXZ` | 0x0096C2E0 |
| 0x007FD4B0 | `?CreateObstruction@@YIPAVCThing@@PBVC3DVector@@0M@Z` | `?Create@CTCDPhysicalObstruction@@SIPAVCThing@@ABVC3DVector@@0M@Z` | 0x008F5220 |
| 0x007FD4B0 | `?CreatePhysicalBarrierThing@@YIPAVCThing@@ABVC3DVector@@0M@Z` | `?Create@CTCDPhysicalObstruction@@SIPAVCThing@@ABVC3DVector@@0M@Z` | 0x008F5490 |
| 0x0080C500 | `?CreateThing@@YIPAVCThing@@JPBVC3DVector@@0@Z` | `?Create@CTCDExplosion@@SIPAVCThing@@JABVC3DVector@@0@Z` | 0x007FBE50 0x008F5220 |
| 0x00877C40 | `?IsLineOfSightFiltered@CTools@@QAE_NPBVC3DVector@@0PAV2@1PAJAAPBVCThing@@J_N@Z` | `?IsLineOfSight@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1AAMPAPBVCThing@@W4ELOSTest@12@_N@Z` | 0x007FBE50 |
| 0x00877C40 | `?IsLineOfSightFiltered@CTools@@QAE_NPBVC3DVector@@0PAV2@1PAMPAPAVCThing@@J_N@Z` | `?IsLineOfSight@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1AAMPAPBVCThing@@W4ELOSTest@12@_N@Z` | 0x0096F770 |
| 0x00877C40 | `?IsLineOfSightFiltered@CTools@@QAE_NPBX0PAX1PAJAAPBVCThing@@J_N@Z` | `?IsLineOfSight@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1AAMPAPBVCThing@@W4ELOSTest@12@_N@Z` | 0x00698430 |
| 0x009652C0 | `?FindPTargetPoint@CAIStateGroup_RecoverStealableItem@@QAEPAVCThing@@XZ` | `?FindPTargetPoint@CAIStateGroup_RecoverStealableItem@@ABEPBVCThing@@XZ` | 0x00965320 |
| 0x00970190 | `?CanBeTargeted@CTCLightningTarget@@QAE_NPAUSMatch@1@ABQAVCThing@@@Z` | `??$GetEvent@VCEventHitBy@NEntityEvents@@VCIsHitEventHitAndKnockedDownBy@2@@CTCEntityEvents@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABVCIsHitEventHitAndKnockedDownBy@2@@Z` | 0x0096F770 |
| 0x00A01B90 | `?SetPItem@CBaseIntelligentPointer@@QAEXPBVCThing@@@Z` | `?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z` | 0x00883180 |
| 0x01237F1C | `??_7CIntelligentPointerConstThing@@6B@` | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` | 0x00965320 |
| 0x01238C6C | `??_7CIntelligentPointer@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 23 rows |
| 0x01238C6C | `??_7CIntelligentPointerCreature@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x0096F770 |
| 0x01238C6C | `??_7CIntelligentPointerTarget@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x00954690 |
| 0x01238C6C | `??_7CIntelligentPointerThing@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 20 rows |
| 0x01238C6C | `??_7CIntelligentPointer_CThing@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x00692F30 |
| 0x01238C6C | `??_7IntelligentPointer@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x008CFFE0 |
| 0x0123E7D8 | `??_7CIntelligentPointerCreature@@6B@` | `??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@` | 0x0078E700 0x00792430 0x00793C00 0x00797890 0x0096C2E0 0x0097B900 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004A96F0 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x004A9730 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x004AB270 | CBaseIntelligentPointer CClass_004ab270 CIntelligentPointer | none |
| 0x004B6830 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x004CBFB0 | CBaseIntelligentPointer CIntelligentPointer CTCAssassinRush | none |
| 0x006873D0 | CBaseIntelligentPointer CIntelligentPointer | CClass_006873d0 |
| 0x00687420 | CBaseIntelligentPointer CIntelligentPointer | CClass_00687420 |
| 0x00692F30 | CActionEventPointer CActionVector CAnimationEntry CAnimationEntryPointer CCreatureActionBase CCreatureAction_SheatheItemToInventory CCutSceneEventMap CCutSceneEventNode CIntelligentPointer_CThing CIntelligentPointer_CThingCreatureBase CSoundPair CTCCarrying CThingCreatureBase | none |
| 0x00698430 | CBase CCountedPointer CDefPointeeBase CDefPointer CGameCameraManager CTools SCountBlock | none |
| 0x006A3DA0 | CBaseIntelligentPointer CIntelligentPointer CKeyedThingVector CVectorMap_Things SKeyedThing | none |
| 0x006C4CE0 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x0072A4A0 | CBaseIntelligentPointer CClass_0072a4a0 CIntelligentPointer | none |
| 0x0078E700 | CIntelligentPointerCreature CIntelligentPointerThing | CTargetAndThing_0078e700 |
| 0x0078F4D0 | CBaseIntelligentPointer CIntelligentPointer CIntelligentPointerVector CTCDPhysicalObstruction CTCDivineWrath CTCPhysicsBase CThing | none |
| 0x00792430 | CIntelligentPointerCreature CIntelligentPointerThing | CTargetAndThing_00792430 |
| 0x00793C00 | CIntelligentPointerCreature CIntelligentPointerThing | CTargetAndThing_00793c00 |
| 0x00797890 | CIntelligentPointerCreature CIntelligentPointerThing | CTargetAndThing_00797890 |
| 0x0079F910 | CBaseIntelligentPointer CIntelligentPointer | CClass_0079f910 |
| 0x007A4350 | CBaseIntelligentPointer CIntelligentPointer CTCWillEnflame | none |
| 0x007A7150 | CBaseIntelligentPointer CIntelligentPointer CTCBattleCharge | none |
| 0x007A9AB0 | CBaseIntelligentPointer CIntelligentPointer CTCAssassinRush | none |
| 0x007C76D0 | CBaseIntelligentPointer CClass_007c76d0 CIntelligentPointer | none |
| 0x007F0810 | CBaseIntelligentPointer CIntelligentPointer CTCKrakenTentacle | none |
| 0x007F3B10 | CBaseIntelligentPointer CIntelligentPointer | CClass_007f3b10 |
| 0x007F3B60 | CBaseIntelligentPointer CIntelligentPointer | CClass_007f3b60 |
| 0x007F5890 | CBaseIntelligentPointer CIntelligentPointer CTCTargetingBase | none |
| 0x007FBE50 | CAIGameCameraBase CBaseIntelligentPointer CExplosionDriver CGameCameraManager CGameDefinitionManager CIntelligentPointer CKrakenDef CPhysicsBody CRightHandedSet CTCBase CTCDExplosion CTCDParticleEmitter CTCGraphicAppearance CTCKraken CThing CTools CWorld | none |
| 0x007FCD00 | CBaseIntelligentPointer CIntelligentPointer | CClass_007fcd00 |
| 0x00802650 | CBaseIntelligentPointer CIntelligentPointer CTCTargetingPlayer | none |
| 0x0080DEC0 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x0080DEF0 | CBaseIntelligentPointer CIntelligentPointer pair | none |
| 0x0080DF20 | CBaseIntelligentPointer CIntelligentPointer pair | none |
| 0x0080E1A0 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x0080E200 | CBaseIntelligentPointer CIntelligentPointer pair | none |
| 0x0084B1C0 | CBaseIntelligentPointer CIntelligentPointer | CClass_0084b1c0 |
| 0x00883180 | CBaseIntelligentPointer CIntelligentPointer | SThingPointerWithFlag_00883180 |
| 0x008ABC90 | CBaseIntelligentPointer CIntelligentPointer | CClass_008abc90 |
| 0x008B8D30 | CCombatActionBase CCreatureAction_ScreamerDie CIntelligentPointerThing CTCDParticleEmitter CTCInterface9 CThing | none |
| 0x008B97E0 | CCharString CCombatActionBase CIntelligentPointerThing CTCHealLife CThing | CCreatureAction_CastWillHealLifeSpell |
| 0x008B9970 | CCombatActionBase CCreatureAction_CastWillGhostSwordSpell CIntelligentPointerThing CTCGhostSword | none |
| 0x008B9B00 | CCombatActionBase CCreatureAction_CastWillSummonSpell CIntelligentPointerThing CTCSummonSpell | none |
| 0x008BA220 | CCombatActionBase CCreatureAction_CastWillEnflameSpell CIntelligentPointerThing CTCWillEnflame | none |
| 0x008BA3C0 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_CastWillEnflameSpell CCreatureAction_DropWeapon CIntelligentPointer CPlayer CTCCarrying CTCCombat CTCCreatureModeManager CTCEnflame CTCInventoryItem CTCInventoryWeapons CTCShowableItem CTCWillEnflame CThing | none |
| 0x008BA7F0 | CCombatActionBase CCreatureAction_CastWillDrainLifeSpell CIntelligentPointerThing CTCDrainLife CTCSpellCasting | none |
| 0x008C8380 | CCombatActionBase CCreatureAction_BanditKingStuck CIntelligentPointerThing CTCDParticleEmitter CThing | none |
| 0x008C87A0 | CCombatActionBase CCreatureAction_BanditKingStuckGetHit CIntelligentPointerThing CTCDParticleEmitter CThing | none |
| 0x008CD5A0 | CCombatActionBase CCreatureAction_CastBattleCharge CIntelligentPointerThing CRightHandedSet CTCBattleCharge CTCPhysicsBase | none |
| 0x008CD730 | CCombatActionBase CCreatureAction_CastTimeSpell CIntelligentPointerThing CTCBulletTime | none |
| 0x008CEB50 | CBaseIntelligentPointer CIntelligentPointer CTCBulletTime | none |
| 0x008CFFE0 | CBaseObject GameScriptThingNative IntelligentInfo IntelligentPointer PhysicsMethods Vector3 | none |
| 0x008F5060 | CCharString CCreatureActionBase CCreatureAction_SnapDragon CDefinitionManager CGameDefinitionManager CIntelligentPointerThing CIntelligentPointerVector CPhysicsBody CRightHandedSet CTCDExplosion CTCDPhysicalObstruction CTCDriver41 CTCDriverED CTCGraphicAppearance CThing | none |
| 0x008F5220 | CCharString CCreatureActionBase CCreatureAction_SnapDragonFast CDefinitionManager CGameDefinitionManager CIntelligentPointerThing CIntelligentPointerVector CPhysicsBody CRightHandedSet CTCDExplosion CTCDPhysicalObstruction CTCDriver41 CTCDriverED CTCGraphicAppearance CThing | none |
| 0x008F5490 | CCharString CCreatureAction_DragonRoar CRetailVector CRightHandedSet CTCDPhysicalObstruction CTCDriverBase CTCGraphicAppearance CTCPhysicsBase CThing SRetailAllocProxy | none |
| 0x00911630 | CAIBrain CAIStateGroupBase CAIStateGroupBaseA CAIStateGroupBaseW CFilter_Bind2 CFilter_Bind3 CIntelligentPointerConstThing CIntelligentPointerTarget CIntelligentPointerThing CMessageEventFilter_HasExtraData CMessageEventFilter_IsForThing CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing CWorld | CAIStateGroup_Guard |
| 0x00921630 | CAIBrain CAIStateGroupBase CBaseIntelligentPointerCtor CIntelligentPointerThing CThingFilter_HasScriptName CThingSearchTools | CAIStateGroup_MinionWalkToMarker |
| 0x00941210 | C3DVector CAIBrain CAIStateGroupBase CAIStateGroup_KidWatchHopscotch CBaseIntelligentPointer CIntelligentPointer CTCPhysicsBase CThingCompare_Nearest CThingCreatureBase CThingObject CThingPhysical CThingPhysicsMeshInfo CThingSearchTools CWorld | CIsHopscotchBoard |
| 0x00954690 | CAIBrain CAIStateGroupBase CAIStateGroupBaseW CAIStateGroup_MazeShieldedChase CFilter_Bind2 CFilter_Bind3 CIntelligentPointerTarget CIntelligentPointerThing CMessageEventFilter_HasExtraData CMessageEventFilter_IsForThing CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing CTCCombatTarget CWorld | none |
| 0x0095D3A0 | CAIBrain CAIStateGroupBase CAIStateGroup_RangedCombatUsePreferredFirePoint CCombatManager CIntelligentPointerThing CTCCreatureModeManager CThing CThingCreatureBase | none |
| 0x00965320 | CAIBrain CAIStateGroupBase CAIStateGroup_RecoverStealableItem CIntelligentPointerConstThing CIntelligentPointerThing CTCStealer CTCTargetPoint | none |
| 0x0096C2E0 | CAIBrain CAIStateGroupBase CAIStateGroup_Thunder CIntelligentPointerCreature CIntelligentPointerThing CTCEnvironmentValue CTCTargeting CThing CThingFilter_HasScriptName CThingSearchTools | none |
| 0x0096F770 | C2DVector CAIBrain CAIStateGroupBase CAIStateGroup_SummonerLightningAttack CBaseIntelligentPointer CCameraManager CGameCameraManager CIntelligentPointerCreature CMainGameComponent CSummonerDef CTCEnemySource CTCLightningTarget CThing CTools CWorld SMatch | none |
| 0x00970190 | CEventBase CEventHitBase CEventHitBy CEventList CIsHitEventHitAndKnockedDownBy CTCEntityEventsMethods SNode const_iterator reverse_iterator | none |
| 0x0097B900 | CAIBrain CAIStateGroupBase CAIStateGroup_ScorpionKing CCharString CCombatManager CIntelligentPointerCreature CIntelligentPointerThing CTCEnemySource CThing CThingFilter_HasScriptName CThingSearchTools CThingVector12 CWorld | none |

**New headers** (one class each):

- engine/CIsFirstElementEqualTo.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroup_RecoverStealableItem.h | FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_FINDPTARGETPOINT | declares FindPTargetPoint 0x009652C0 | 0x00965320 |
| engine/CCreatureActionBase.h | FABLE_RETAIL_CCREATUREACTIONBASE_GETINTERRUPTIONGROUPID | inline getter GetInterruptionGroupID (name in FableWin.pdb only) | 0x00692F30 |
| engine/CTCAssassinRush.h | FABLE_RETAIL_CTCASSASSINRUSH_SETPTARGET | declares SetPTarget 0x007A9AB0 | 0x007A9AB0 |
| engine/CTCBattleCharge.h | FABLE_RETAIL_CTCBATTLECHARGE_CAST_SETTERS | inline SetDistanceToDash, SetAICasting and SetPItemRemoved (FableWin.pdb) | 0x008CD5A0 |
| engine/CTCBattleCharge.h | FABLE_RETAIL_CTCBATTLECHARGE_SETPTARGET | declares SetPTarget 0x007A7150 | 0x007A7150 0x008CD5A0 |
| engine/CTCBulletTime.h | FABLE_RETAIL_CTCBULLETTIME_CAST_SETTERS | inline SetPItemRemoved (FableWin.pdb) | 0x008CD730 0x008CEB50 |
| engine/CTCCreatureModeManager.h | FABLE_RETAIL_CTCCREATUREMODEMANAGER_REFRESHCURRENTMODE | declares RefreshCurrentMode 0x0073A840 | 0x008BA3C0 |
| engine/CTCDExplosion.h | FABLE_RETAIL_CTCDEXPLOSION_CREATE_START_END | declares Create(long, start, end) 0x0080C500 | 0x007FBE50 0x008F5060 0x008F5220 |
| engine/CTCDrainLife.h | FABLE_RETAIL_CTCDRAINLIFE_CAST_SETTERS | declares SetAICast 0x007C3040, inline SetPItemRemoved (FableWin.pdb) | 0x008BA7F0 |
| engine/CTCGhostSword.h | FABLE_RETAIL_CTCGHOSTSWORD_CAST_SETTERS | declares SetAICast 0x007C5440, inline SetPItemRemoved (FableWin.pdb) | 0x008B9970 |
| engine/CTCHealLife.h | FABLE_RETAIL_CTCHEALLIFE_CAST_SETTERS | inline SetPItemRemoved (FableWin.pdb) | 0x008B97E0 |
| engine/CTCHero.h | FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE_MEMBER | declares SetTeleportParticle 0x004AB270 and lays out its member PTeleportParticle at +0x30 | 0x004AB270 |
| engine/CTCKrakenTentacle.h | FABLE_RETAIL_CTCKRAKENTENTACLE_REMOVEOBSTRUCTION | declares RemoveObstruction 0x007F0810 | 0x007F0810 |
| engine/CTCSummonSpell.h | FABLE_RETAIL_CTCSUMMONSPELL_CAST_SETTERS | inline SetAICasting and SetPItemRemoved (FableWin.pdb) | 0x008B9B00 |
| engine/CTCTargetingPlayer.h | FABLE_RETAIL_CTCTARGETINGPLAYER_CLEARPTARGETLOCKEDTHING | declares ClearPTargetLockedThing 0x00802650 | 0x00802650 |
| engine/CTCWillEnflame.h | FABLE_RETAIL_CTCWILLENFLAME_CANCELMOVE | declares CancelMove 0x007A44C0, inline HasSpellBeenReleased (FableWin.pdb) | 0x008BA3C0 |
| engine/CTCWillEnflame.h | FABLE_RETAIL_CTCWILLENFLAME_CAST_SETTERS | inline SetEnflameActionInitialised, SetAICasting, SetPItemRemoved and StatGetInterfaceType (FableWin.pdb) | 0x008BA220 0x008BA3C0 |
| engine/CTCWillEnflame.h | FABLE_RETAIL_CTCWILLENFLAME_SETPTARGET | declares SetPTarget 0x007A4350 | 0x007A4350 0x008BA220 |
| engine/NEntityEvents_EventFilters.h | FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITANDKNOCKEDDOWNBY | the filter class CIsHitEventHitAndKnockedDownBy of 0x00970190 (Ego_r.pdb, FableWin.pdb and Ego_d.pdb), with the inline constructor and test | 0x0096F770 0x00970190 |

**Selection change (step 7d).** 2 homes go from strong to pick-any. 0x006A3DA0 is a member of the class template CVectorMap now. 0x008CEB50, SetPItemRemoved of CTCBulletTime, is an inline member: FableWin.pdb puts it at tc_bullet_time.hpp line 35, Fable.exe expands it in 0x008CD730 (0x008CD7C7 to 0x008CD805) and calls 0x008CEB50 from nowhere. The body stands once, in engine/CTCBulletTime.h, and both rows use it. The row takes the address of the member in a function of its own, ReferenceSetPItemRemoved, so that its object holds the copy (scaffolding, named in the file); without that function the object has no code section.

**Tests.** All 63 rows have a test that links the object of the row; none of them links without it. Each was run again with one error at a time in the row or in the shared header it uses: all 258 errors were caught (logs/control).

**Comments.** Head comments that named a helper or a local class name the function of the PDB now. The Leaf lines of 0x004B6830, 0x006C4CE0, 0x0080DEC0, 0x0080DEF0, 0x0080DF20, 0x0080E1A0 and 0x0080E200 hold the whole symbol. In nine rows the head comment gave a wrong length of the function; it is the one of Fable.exe now (0x00698430 56, 0x00792430 47, 0x00797890 47, 0x008B8D30 501, 0x008C8380 461, 0x008C87A0 434, 0x008CD5A0 393, 0x008F5060 445, 0x00965320 498).

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x004A96F0, 0x004A9730, 0x004AB270, 0x004B6830, 0x004CBFB0, 0x006873D0, 0x00687420, 0x00692F30, 0x006A3DA0, 0x006C4CE0, 0x0072A4A0, 0x0078E700, 0x0078F4D0, 0x00792430, 0x00793C00, 0x00797890, 0x0079F910, 0x007A4350, 0x007A7150, 0x007A9AB0, 0x007C76D0, 0x007F0810, 0x007F3B10, 0x007F3B60, 0x007F5890, 0x007FCD00, 0x00802650, 0x0080DEC0, 0x0080DEF0, 0x0080DF20, 0x0080E1A0, 0x0080E200, 0x0084B1C0, 0x00883180, 0x008ABC90, 0x008B8D30, 0x008B97E0, 0x008B9970, 0x008B9B00, 0x008BA220, 0x008BA3C0, 0x008BA7F0, 0x008C8380, 0x008C87A0, 0x008CD5A0, 0x008CD730, 0x008CFFE0, 0x008F5060, 0x008F5220, 0x00911630, 0x00941210, 0x00954690, 0x0095D3A0, 0x00965320, 0x0096C2E0, 0x0096F770, 0x0097B900.
- Slot names against the homes: all 66 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004AD520: 0x0078839A, 0x007898A3, 0x007949F0, 0x007CDD10; 0x004C08C0: 0x0080F5E0, 0x008DB620, 0x008E9460, 0x009432C0; 0x0097D6F0: 0x009352C0; 0x01237F1C: 16 rows; 0x01238C6C: 0x008081B0; 0x0123E7D8: 26 rows.
- 0x0079F910, 0x0084B1C0 and 0x008ABC90 keep their descriptive names; their real names are orders of C_NIPT2_2 and C_NIPT2_3.
- The classes of 0x006873D0, 0x00687420, 0x007F3B10, 0x007F3B60, 0x007FCD00, 0x0078E700, 0x00792430, 0x00793C00, 0x00797890 and 0x00883180 are not known.
- 0x006A2BA0 still has the name of 0x004A9730 (above). The default constructor of CIntelligentPointer<CThing> stands at 0x004B6830 and 0x006C4CE0 in Fable.exe, so two rows have one name; it is so at HEAD.
- 0x0080D750, 0x0080DF90, 0x0080E060, 0x0080E2A0 and 0x0080E2F0 still write the class CIsFirstElementEqualTo themselves. All but 0x0080E2A0 were compiled with the new header and keep their lengths; the change is left to a later kit.
- **Two class tables keep several names, as at HEAD:** 0x01237F1C (CIntelligentPointer<const CThing>) and 0x0123E7D8 (CIntelligentPointer<CThingCreatureBase>). The rows of this kit have the PDB name; the kit adds no name. The rest is renamed by later kits: C_NIPT2_2 (most rows), C_NIPT2_4, C_NR407_5 and the later pointer kits. 0x008081B0 was handed back (above).
- **Callers outside the kit whose name for a home does not fit, as at HEAD:** 0x0078839A, 0x007898A3, 0x00961FB0 and 0x00961E80 for 0x004A96F0; 0x008B9C90 for 0x0079F910; 0x00891610 for 0x0084B1C0; 0x00899E10 and 0x00899E90 for 0x008ABC90.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 63.
- Behaviour tests (`logs/kit_tests.log`): 63 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 63 rows pass, 0 stop.
- Call targets (step 4c): C_NIPT2_1: 824 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NIPT2_1: 63 rows read, 44 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 63 row objects, 0 clashes; 22 new self names, 4 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NIPT2_1 renamed homes 22 call sites 13 groups to look at 0
- Local classes (`local_models.py`): 63 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 437 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x006A3DA0, 0x008CEB50, go from strong to pick-any: 1 template function or member of a class template (0x006A3DA0), 1 with the reason in HOME_CHANGE.tsv (0x008CEB50).
- Full gate, all steps, on this stage: GATES_PASS on bfe8f31f62 (`logs/land_check.log`).

## Landing

- Queue subject: land: rows of the CIntelligentPointer family stand on the shared headers and call by the names of the PDBs: the spell setters, SetTeleportParticle, SetPCameraPoint, SetTurncoatOriginator, InitFromThing and more (63 rows)
- Body: Part 1 of the CIntelligentPointer order. The rows wrote their own copies of CIntelligentPointer, CThing and other classes, with virtual functions of made-up names in the place of the destructors, and some called by a helper name. They stand on the shared headers now, through small switches that are off by default. Eight functions get the name of the PDBs. No function changes its bytes.
