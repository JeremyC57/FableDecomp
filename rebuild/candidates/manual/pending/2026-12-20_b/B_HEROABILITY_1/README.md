# B_HEROABILITY_1: the hero ability events read their def through the real CDefinitionManager::GetDef

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_HEROABILITY_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 5b8e390696. Gated at 5484e4f7bf. It lands after B_UIQUEST_1, whose text of engine/NEntityEvents_CEventHitBy.h it extends. Two shared headers get add-only opt-ins, off by default; no compiler flag changes.

Homes: 0x005F89F2 (strong at HEAD, pick-any here).

No landed object outside the kit holds a copy under this name (outdiff, old and new names).

## 1. What changes

**Problem.** GetDef<CHeroAbilityDef> had a private name at its home, and its three callers wrote it out themselves: two of them with a stand-in body that a link could have kept instead of retail's. CGameCameraManager's slot 27 was landed under a made-up name.

**Names closed: 1, on the original list.** 0x005F89F2 CDefinitionManager::GetDef<CHeroAbilityDef>: every landed row binds one spelling, and no landed object uses a copy under it that differs from the home.

**Three searches read CThing eight bytes too far: 0x00917050, 0x009170B0 and 0x009652C0.** This part mends a fault in behaviour and has nothing to do with the hero abilities; it is in this kit because this one is built first. The local CThing of the three rows left out that its base CBaseObject already takes 8 bytes, so every member stood 8 bytes too far. The rows' own code does not touch those members and matched, but their used copy of CThingSearchTools::GetPBestThing (0x00916F30, 0x00916FC0, 0x00965180) read the wrong bytes: UID at +0x20 instead of +0x18, the type flags at +0x74 instead of +0x6C, the state byte at +0x99 instead of +0x91. In a link that takes that copy, the search compares the wrong fields. One line per row changes (`_pad08[0x10]` for `_pad04[0x14]`), and the three copies are IDENTICAL to their homes now. No name changes, no header, no test changes.

**Rows (8).** 0x005EEDE2 0x005F89F2 0x00697C10 0x008111F0 0x00811830 0x00917050 0x009170B0 0x009652C0

**Names of the rows' own functions.**

| Row | Name now | Evidence |
|---|---|---|
| 0x005F89F2 | CDefinitionManager::GetDef<CHeroAbilityDef>(const CCharString&, long, CDefPointer<const CHeroAbilityDef>*) const | Ego_r.pdb and FableWin.pdb; its callers pass "HERO_ABILITY" |
| 0x00697C10 | CGameCameraManager::SetMainThing(const CThingCreatureBase*), was AssignTarget_00697c10 | Ego_r.pdb and FableWin.pdb; slot 27 of the class table 0x0125C754 |

The other three keep their names.

**Headers.** For the kits that wait for these switches: the macros are FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETLIFETIME and FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH.

| Header | Opt-in | Users |
|---|---|---|
| engine/NEntityEvents_CEventHitBase.h | FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETLIFETIME: declares CEventHitBase::GetLifeTime, slot 3, 0x00810E50 | 0x00811830 (later 0x0083AF30) |
| the same | FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH: declares CEventHitBase::IsFlourish, slot 5, 0x00810EF0 | 0x00811830 |
| engine/NEntityEvents_CEventHitBy.h | under the same second switch: CEventHitBySpecialAbility::IsFlourish, slot 5, 0x00812310 | 0x00811830 |

**005EEDE2** keeps its own classes. GetDef's body there is the home's body, written out with the row's classes, so the object's copy equals the home.

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).** All stand at HEAD and stay as they are.

| Row | Copy | Home | State |
|---|---|---|---|
| 0x005EEDE2 | GetMiscThingsDef (stand-in body) | 0x005EE3B3 | used |
| 0x005EEDE2 | vector<EHeroAbility>::resize | 0x005F9DF8 | used |
| 0x005EEDE2 | __copy | 0x005F7B76 | unused |

**Booked in PK_DEBT.tsv (3 lines).** 0x00917050, 0x009170B0 and 0x009652C0 hold an unused copy of CThing::IsIncludedInThingScans (home 0x0048BC40, 36 bytes; the copy has 33 because it returns a bool in al). With the right layout it reads the state byte at +0x91 as retail does; at HEAD it read +0x99. The new bytes are those of the copy in the landed 0x00916F30. B7's kit with K_SCANINCL gives the home its name.

The used stand-in copy of GetDef<CHeroAbilityDef> in 0x005EEDE2 is gone.

**Copy without a home under its name (NOHOME_BOOK.tsv).** 0x00811830 now emits the real class table of CEventHitBySpecialAbility 0x012723F0 and with it a copy of the class's deleting destructor, slot 0. Its body is retail's 0x00812320. That row is landed under a private name and takes the right one in a later kit.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. All are at HEAD.

| Models | Rows |
|---|---|
| CDefPointeeBase, CDefPointer, CDefinitionManager, CGameDefinitionManager, CHeroAbilityDef, CTCBase, CTCInventoryAbilities, CUIMiscThingsDef, CVector, SAbilityEntry | 0x005EEDE2 |
| CCharString | 0x005EEDE2 0x00917050 0x009170B0 0x009652C0 |
| CIsFreeLogPile | 0x00917050 |
| CAIStateGroup_ThrowLogsOnFire | 0x00917050 0x009170B0 |
| CAIStateGroupBase, CClass, CThing, CThingAICreature, CThingCompare_Nearest, CThingCreatureBase, CThingGameObject, CThingObject, CThingPhysical, CThingSearchTools, _List_node, _List_node_base, _STLP_alloc_proxy, allocator, const_iterator, list | 0x00917050 0x009170B0 0x009652C0 |
| CIsFreeBonfire | 0x009170B0 |
| CAIStateGroup_RecoverStealableItem, CThingFilter_HasTC, CThingMarker | 0x009652C0 |

**Tests.** All landed tests stay. `logs/kit_tests.log`.

**Class tables.** Three rows write class tables: 0x00697C10, 0x008111F0 and 0x00811830. The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for each before the build; in 0x00811830 all six slots name the right function.

**Call targets.** Every call and data reference of the 8 functions was compared with retail before the build: 49 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_HEROABILITY_1, the hero ability events read their def through the real CDefinitionManager::GetDef, three searches read CThing at the right offsets
- Body: 8 rows. Three searches (0x00917050, 0x009170B0, 0x009652C0) no longer carry a copy of GetPBestThing that reads CThing eight bytes too far. GetDef<CHeroAbilityDef> 0x005F89F2 has one spelling and one body, its three callers use it in place of stand-in bodies, 0x00811830 writes the true class table of CEventHitBySpecialAbility, and 0x00697C10 is CGameCameraManager::SetMainThing. Two add-only switches in engine/NEntityEvents_CEventHitBase.h: FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETLIFETIME and FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH.
