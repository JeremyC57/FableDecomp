# C_GETSUBDEF_1: rows use the one shared body of CDefClassBase::GetSubDef<CCreatureDef> and of CDefinitionManager::GetDef<CThingBaseDef>

Account C kit, made on C's second machine. 53 rows, 48 new tests, 4 shared headers, each with switches that are off by default. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at a682da34d1, gated at 40abde9465.

**Used copies that differ from their home** (uc_count.py, all 53 rows)

| | HEAD | now |
|---|---|---|
| in total | 77 | 19 |
| of these new | | 0 |
| `GetSubDef<CCreatureDef>` 0x00485815 | 30 | 0 |
| `GetDef<CThingBaseDef>` 0x0042AF3C | 17 | 0 |

**Pairs of HEAD that the check before the build let through: 11 lines, seven pairs, six names.** What let them through is one early check of the builder's own build line (clash_t.py, before the build), and only that one; the user's answer of 2026-12-28 on Account C's second machine ("Let old ones through") was for that check, not for the gate (corrected 2026-12-29 on C's request): a second definition passes only if HEAD's own objects of the same rows have the same one, with the same name, home, row and selections; a new one stops the build. logs/HEAD_PAIRS.tsv has every line, logs/HEAD_PAIRS_CONTROL.txt the control in which an artificial new pair stops it. The names: `GetSubDef<CAppearanceModifierDef>`, `GetSubDef<CHeroSuitDef>`, `GetSubDef<CGoldDef>`, `GetSubDef<CWeaponDef>`, the constructor of `_List_base<long>`, `CTCInventoryTrade::GetMenuBranchFromDefIndex` (section 3), rows 0x005AF64E, 0x005B3D7A, 0x005B43A2, 0x005B4EBA, 0x005B5BE6, 0x005CBC36, 0x007CBDC0. The full gate is unchanged.

**Five unused copies come new into four rows.** They differ from their homes by build mode only (speed instead of size). They come from joining the units: a row that includes its file's source now also has the copies that source writes.

| Copy, home | New in | The landed object that has the same copy |
|---|---|---|
| `list<CIntelligentPointer<CThingAICreature>>::erase` 0x0065DE1D | 0x006DDCD0, 0x006DE280 | 0x006DE8C0 |
| `list<CIntelligentPointer<CThingAICreature>>::size` 0x0065F17B | 0x006DDCD0, 0x006DE8C0 | 0x006DE280 |
| constructor of `_List_base<CIntelligentPointer<const CThing>>` 0x00655AD8 | 0x0076C810 | 0x0076C8A0 |

Nothing in the objects refers to them. They are booked in PK_DEBT.tsv, and each file has a `// Pick-any:` line. Tried: with size mode at the end of the file these copies are equal, but four others in the trophy unit (0x0050F3F0, 0x004365B0, 0x0040F020, 0x00410DE0) and three in the enemy unit (0x0043F230, 0x0043FCD0, 0x006C7720) are not any more. A cure needs a switch in stlport/fable_containers.h; not in this kit.

**On top: what needs reading**

- **The fault.** 30 rows call `GetSubDef<CCreatureDef>`, 20 call `GetDef<CThingBaseDef>`. Most of them brought a function of their own under that name, often a stand-in that called a function which does not exist. Where that copy was strong, a full link stops with LNK2005; where it was pick-any and different, the linker may take the wrong one. Now each of these rows has the home's own text from the shared header, as a pick-any copy with the home's bytes. Nothing else in the rows' behaviour changes.
- **Three village rows are one closed set: 0x00659164, 0x00658FA2 and 0x00783380.** All three defined `GetSubDef<CVillagePeopleDef>` strongly. 0x00659164 is in both parts of the kit's work; if it alone went to the pick-any copy, step 6b would find a clash with the other two. So all three have the home's copy now (section 4). In all three only this foreign copy turns from strong to pick-any; their own functions stay strong as at HEAD, so none needs a line in HOME_CHANGE.tsv.
- **Both parts are one kit,** because 0x005D66BA, 0x00811470 and 0x008115A0 have both lookups. Part 1 and part 2 can be read apart.
- **One home changes its selection, strong to pick-any: 0x006AEB10,** `CDefString::EqualsCaseInsensitive` (HOME_CHANGE.tsv, MAY list of A). FableWin.pdb has its line in a header, lib_definition_string.hpp 86. Neither lookup changes the selection of its home; both homes were pick-any.
- **Three units (Option S).** One file each: 0x006DE280 with 0x006DDCD0 and 0x006DE8C0 (tc_trophy.cpp), 0x0076C8A0 with 0x0076C810 (tc_enemy.cpp), 0x007079E0 with 0x00707930 (tc_hero_attachable_appearance_modifiers.cpp). The homes in them stay strong.
- **Two rows get a compiler flag, /d2inlT77** (CATALOG_EDITS.tsv): 0x006DDCD0 and 0x006DE8C0, because they include 0x006DE280, which has it at HEAD. The reason stands in that file; all three functions are equal with it.
- **Old debts that stay, all as at HEAD:** six names (seven pairs) of which a row of the kit keeps a second definition, or a pick-any copy beside a strong home (section 3). The kit adds none.
- **Scaffolding, marked so in the files:** 0x006AEB10 takes the address of its inline member, so that the compiler writes it; the _SIZE_BODY switches give a copy the mode of its home.
- **0x00962C10 and 0x00963640 are written anew** on the shared classes.

## Part 1. `CDefClassBase::GetSubDef<CCreatureDef>`, home 0x00485815

`bool GetSubDef<T>(CDefPointer<const T>*) const` looks up the definition of type T inside a thing's definition. The home is a size-mode body with a frame pointer, 162 bytes.

| Row | Function | Its bytes, equal | Fable.exe calls the home at | Copy at HEAD | Copy now |
|---|---|---|---|---|---|
| 0x005B36E9 | `CTCInventoryClothing::OnCreate` | 270 | 0x005B372C | strong, 26 bytes, different | pick-any, 162 bytes, equal |
| 0x005CD33F | `CTCInventoryStats::OnCreate` | 244 | 0x005CD381 | strong, 139 bytes, different | pick-any, 162 bytes, equal |
| 0x005D66BA | `CTCInventoryStats::SetCreatureAsKilled` | 142 | 0x005D66ED | pick-any, 27 bytes, different | pick-any, 162 bytes, equal |
| 0x005F4A86 | `CTCInventoryAbilities::OnCreate` | 170 | 0x005F4AC6 | strong, 27 bytes, different | pick-any, 162 bytes, equal |
| 0x0061A6A0 | `CTCInventoryQuests::OnCreate` | 508 | 0x0061A6EC | strong, 182 bytes, different | pick-any, 162 bytes, equal |
| 0x00664BA0 | `CThingCreatureBase::GetCurrentMeshRadius` | 184 | 0x00664BE8 | pick-any, 182 bytes, different | pick-any, 162 bytes, equal |
| 0x00665E90 | `CThingCreatureBase::IsPickPocketable` | 241 | 0x00665EA7 | strong, 25 bytes, different | pick-any, 162 bytes, equal |
| 0x00666850 | `CThingCreatureBase::GetPhonemeAnim` | 74 | 0x00666863 | strong, 25 bytes, different | pick-any, 162 bytes, equal |
| 0x00667D30 | `CThingCreatureBase::OnHit` | 1210 | 0x00667DE4 | strong, 182 bytes, different | pick-any, 162 bytes, equal |
| 0x006AEBF0 | `CTCRegionFollower::IsCreatureAllowedInRegionAt` | 250 | 0x006AEC37 | strong, 193 bytes, different | pick-any, 162 bytes, equal |
| 0x006AEEA0 | `CTCRegionFollower::IsCreatureFollowingHeroAcrossRegions` | 429 | 0x006AEEC4 | strong, 161 bytes, different | pick-any, 162 bytes, equal |
| 0x006DE8C0 | `CTCTrophy::OnShowTrophyPerformAction` | 1460 | 0x006DEC34 | pick-any, 182 bytes, different | pick-any, 162 bytes, equal |
| 0x006E2C00 | `CTCTalk::OnCreate` | 165 | 0x006E2C2E | strong, 182 bytes, different | pick-any, 162 bytes, equal |
| 0x006E3780 | `CTCTalk::GetPhonemeAnim` | 77 | 0x006E3796 | strong, 25 bytes, different | pick-any, 162 bytes, equal |
| 0x007079E0 | `CTCHeroAttachableAppearanceModifiers::OnCreate` | 234 | 0x007079FE | strong, 25 bytes, different | pick-any, 162 bytes, equal |
| 0x00729410 | `CTCCreatureExpression::SetExpression` | 134 | 0x0072944E | strong, 25 bytes, different | pick-any, 162 bytes, equal |
| 0x007294A0 | `CTCCreatureExpression::FrameUpdate` | 445 | 0x00729615 | strong, 25 bytes, different | pick-any, 162 bytes, equal |
| 0x0072F170 | `CTCDummyVillager::SetupFromData` | 371 | 0x0072F239 | pick-any, 182 bytes, different | pick-any, 162 bytes, equal |
| 0x00757B30 | `CTCWound::AddWound` | 352 | 0x00757B4C | strong, 156 bytes, different | pick-any, 162 bytes, equal |
| 0x00757C90 | `CTCWound::OnSerialise` | 764 | 0x00757E95 | strong, 156 bytes, different | pick-any, 162 bytes, equal |
| 0x008077B0 | `CThingFilter_ViableProjectileAimingTarget::operator` | 114 | 0x008077D5 | strong, 25 bytes, different | pick-any, 162 bytes, equal |
| 0x00811190 | `NEntityEvents::CEventKilledCreature::CEventKilledCreature` | 87 | 0x008111BC | strong, 120 bytes, different | pick-any, 162 bytes, equal |
| 0x00811470 | `NEntityEvents::CEventKnockedOut::OnAdd` | 296 | 0x008114F7 | strong, 139 bytes, different | pick-any, 162 bytes, equal |
| 0x008115A0 | `NEntityEvents::CEventDied::OnAdd` | 296 | 0x00811627 | strong, 139 bytes, different | pick-any, 162 bytes, equal |
| 0x008648A0 | `NCreatureAI::IsWillingToAttackTarget` | 645 | 0x008648BB | strong, 156 bytes, different | pick-any, 162 bytes, equal |
| 0x00864B30 | `NCreatureAI::IsOverridingFactionEnemyOnTarget` | 374 | 0x00864B4B | strong, 156 bytes, different | pick-any, 162 bytes, equal |
| 0x008AF850 | `CombatDialogueManager::PlayBattleCry` | 314 | 0x008AF87C | pick-any, 182 bytes, different | pick-any, 162 bytes, equal |
| 0x008B7350 | `CCreatureAction_FodderPrimaryAttack::Initialise` | 278 | 0x008B736E, 0x008B73D0 | strong, 156 bytes, different | pick-any, 162 bytes, equal |
| 0x00962C10 | `CAIStateGroup_VersusRockTroll::IsRunnable` | 313 | 0x00962C81 | strong, 25 bytes, different | pick-any, 162 bytes, equal |
| 0x00963640 | `CAIStateGroup_VersusScorpionKing::IsRunnable` | 456 | 0x009636B4 | strong, 156 bytes, different | pick-any, 162 bytes, equal |

- **The switch:** `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY` in engine/CDefClassBase_GetSubDef.h. The body stands in the header because VC7.1 has to see it: with a declaration alone none of the 30 rows is equal (compiled for this kit), since the compiler then has to assume that the handle's address is kept.
- **A second switch of the same kind, for one row:** `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CVILLAGEDEF_SIZE_BODY`. 0x00659164 looks up two parts of the village's definition, `CVillageDef` and `CVillagePeopleDef`. With the shared body in sight the compiler writes a copy of both, and the home of the first is size-mode code. The block also defines `CVillageDef::StatGetTypeName` inline, as FableWin.pdb and Ego_d.pdb have it; without that the copy has 152 bytes.
- **Is it really one function?** Fable.exe has one home, no more: the text "CCreatureDef" is pushed at three places. 0x0048581F is the home. 0x0044C0A6 is in 0x0044C0A3, `CCreatureDef::StatGetTypeName`, which only makes the string. 0x0044C968 is in 0x0044C72B, `CGameDefinitionManager`, which registers the type. The three PDBs have one function of this name, without overloads.
- **The four pick-any copies of 182 bytes at HEAD** (0x00664BA0, 0x006DE8C0, 0x0072F170, 0x008AF850) were the same lookup compiled for speed. 0x005D66BA had 27 bytes that called a function which does not exist.
- **0x006AEB10 `EqualsCaseInsensitive`** joins because 0x006AEEA0 had it, and `CDefString::operator==(const CCharString&)`, as definitions of its own. Now it has the inline member from engine/CDefString.h (`FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE_INLINE`). Fable.exe expands it in 0x006AEEA0 and calls 0x006AEB10 once, at 0x00895411 in 0x008953A0, whose row only declares it. One function in FableWin.pdb and Ego_d.pdb, no overload. `operator==` has three overloads (`const char*`, `CDefString`, `CCharString`); the row uses none of them any more.
- **0x005B36E9 `CTCInventoryClothing::OnCreate`** had `CThing::GetPos` 0x004C73D0 as a strong definition of its own; now it calls the home (Fable.exe: call at 0x005B3774). One function, no overload.
- **0x007079E0 and 0x00707930:** two members of the class in engine/CTCHeroAttachableAppearanceModifiers.h (`..._ONCREATE`). FableWin.pdb: lines 43-62 and 80-90. `AddAppearanceModifier` has two versions; read in the code of FableWin.exe, lines 221-237 are the one that takes a number, lines 285-288 the one that takes a name, which calls the first.
- **0x006DE8C0, 0x006DE280, 0x006DDCD0:** Fable.exe expands `CTCTrophy::PlaySoundW` 0x006DDCD0 at three sites, once in 0x006DE8C0 and twice in 0x006DE280; elsewhere it calls it, at 0x006DDEA1, 0x006DEEA1, 0x006DF3B1 and 0x006DF4D8, and jumps to it at 0x006DE8BA (refs.py: all references). With a declaration alone 0x006DE8C0 has 1,391 bytes instead of 1,460. At HEAD three objects defined it strongly. The W is made by the macro PlaySound of windows.h; the three PDBs have only this spelling, private, one function of this class, no overload. Other classes have a `PlaySoundW` of their own.

## Part 2. `CDefinitionManager::GetDef<CThingBaseDef>`, home 0x0042AF3C

`bool GetDef<T>(long, CDefPointer<const T>*) const` gives the definition with a number. The home has 98 bytes, size mode with a frame pointer.

| Row | Function | Its bytes, equal | Fable.exe calls the home at | Copy at HEAD | Copy now |
|---|---|---|---|---|---|
| 0x005AF64E | `CTCInventoryTrade::BuyItem` | 2992 | 0x005AF85C | pick-any, 105 bytes, different | pick-any, 98 bytes, equal |
| 0x005B3D7A | `CTCInventoryClothing::SetThingAsWearingClothingSuit` | 212 | 0x005B3DDA | pick-any, 24 bytes, different | pick-any, 98 bytes, equal |
| 0x005B43A2 | `CTCInventoryClothing::AddClothingToThing` | 945 | 0x005B43FF, 0x005B445D, 0x005B4567 | strong, 98 bytes, equal | pick-any, 98 bytes, equal |
| 0x005B4EBA | `CTCInventoryClothing::CalculateArmorValues` | 3372 | 0x005B4EF5 | strong, 105 bytes, different | pick-any, 98 bytes, equal |
| 0x005B5BE6 | `CTCInventoryClothing::OnItemHighlighted` | 274 | 0x005B5C2C | strong, 47 bytes, different | pick-any, 98 bytes, equal |
| 0x005CBC36 | `CTCInventoryWeapons::OnItemAdded` | 180 | 0x005CBC5F | pick-any, 105 bytes, different | pick-any, 98 bytes, equal |
| 0x005D66BA | `CTCInventoryStats::SetCreatureAsKilled` | 142 | 0x005D66DD | pick-any, 27 bytes, different | pick-any, 98 bytes, equal |
| 0x00659164 | `CTCVillage::OnCreate` | 305 | 0x00659189 | strong, 31 bytes, different | pick-any, 98 bytes, equal |
| 0x0071DA70 | `CTCHeroMorph::AddTattoo` | 342 | 0x0071DA97 | strong, 60 bytes, different | pick-any, 98 bytes, equal |
| 0x0072F170 | `CTCDummyVillager::SetupFromData` | 371 | 0x0072F225 | pick-any, 98 bytes, equal | pick-any, 98 bytes, equal |
| 0x007327F0 | `CTCClock::OnCreate` | 82 | 0x00732816 | pick-any, 116 bytes, different | pick-any, 98 bytes, equal |
| 0x00746860 | `CTCBed::OnCreate` | 82 | 0x00746886 | pick-any, 116 bytes, different | pick-any, 98 bytes, equal |
| 0x0076C8A0 | `CTCEnemy::CTCEnemy` | 254 | 0x0076C907 | pick-any, 116 bytes, different | pick-any, 98 bytes, equal |
| 0x0076C9A0 | `CTCEnemy::OnSerialise` | 607 | 0x0076CA16 | pick-any, 116 bytes, different | pick-any, 98 bytes, equal |
| 0x007744A0 | `CTCShop::CTCShop` | 363 | 0x0077453C | strong, 98 bytes, equal | pick-any, 98 bytes, equal |
| 0x007B7B60 | `CTCOverheadDisplay::OnCreate` | 82 | 0x007B7B86 | pick-any, 116 bytes, different | pick-any, 98 bytes, equal |
| 0x007CBDC0 | `CTCGold::GetGold` | 166 | 0x007CBDF1 | pick-any, 51 bytes, different | pick-any, 98 bytes, equal |
| 0x00811470 | `NEntityEvents::CEventKnockedOut::OnAdd` | 296 | 0x008114E3 | strong, 107 bytes, different | pick-any, 98 bytes, equal |
| 0x008115A0 | `NEntityEvents::CEventDied::OnAdd` | 296 | 0x00811613 | strong, 107 bytes, different | pick-any, 98 bytes, equal |
| 0x008ED1F0 | `CTCContainer::InsertItem` | 184 | 0x008ED27A | strong, 25 bytes, different | pick-any, 98 bytes, equal |

- **The switches exist already** in engine/CDefinitionManager.h: `..._GETDEF_GLOBAL_BODY`, `..._SETDYNAMICCAST_REREAD` and `..._GETDEF_CTHINGBASEDEF_SIZE_BODY`. 0x005AF64E takes the first two only: its file ends in size mode, so the copy equals the home as it is, and with the third switch 4 bytes of the row differ. With a declaration alone none of the 20 rows is equal (compiled for this kit).
- **Overloads:** `GetDef<CThingBaseDef>` has three in the PDBs: by number, by name and number, by name. All calls in the table pass a number, and all go to 0x0042AF3C, the only home of that one. By name it is another function, 0x00528760.
- **Shared classes instead of local ones** for the definitions in 0x005B3D7A, 0x005B5BE6, 0x005CBC36, 0x00658FA2, 0x00659164, 0x007327F0, 0x00746860, 0x00783380, 0x007B7B60, 0x007CBDC0 and 0x008ED1F0. 0x00746860 needs the declaration of `OnCreate` in engine/CTCBed.h (`FABLE_RETAIL_CTCBED_ONCREATE`), which C_WHDR_ENG has landed; this kit does not change that header.
- **0x0076C8A0 and 0x0076C810:** the constructor of CTCEnemy expands `SetFaction` (with a declaration alone 241 bytes instead of 254). FableWin.pdb has both in tc_enemy.cpp, lines 38-46 and 50-52. One function in the three PDBs, no overload, one home.
- **engine/CTCEnemy.h, `FABLE_RETAIL_CTCENEMY_IMPLICIT_DTOR`** (only 0x0076C8A0 sets it): the three PDBs mark `~CTCEnemy` as made by the compiler, so the class declares none. Without this 0x0076C810, which has the constructor in its file now, had a class table whose slot 0 held another function than 0x0076D900. With it the copy of the deleting destructor has the 48 bytes of 0x0076D900. That home still has the made-up name `CTCEnemy_CompositeScalarDeletingDestructor` (open work).
- **Two more lookups are the shared body now:** `GetSubDef<CGoldDef>` in 0x007CBDC0 (182 bytes, home 0x006AE320, called at 0x007CBE0D) and `GetSubDef<CWeaponDef>` in 0x005CBC36 (162 bytes, home 0x0042B1A6, called at 0x005CBC6F). Each has one home and no overload. The homes stay strong, as at HEAD.

## 3. What the kit leaves as it was

These names have a second definition in a row of the kit, or a pick-any copy beside a strong home. All of them do so at HEAD with the same selection; clash.py lists them as seven pairs.

| Name | Home | Rows |
|---|---|---|
| `GetSubDef<CAppearanceModifierDef>` | 0x0057FF92, strong | 0x005B43A2 (equal), 0x005B4EBA, 0x005B5BE6 (different): strong |
| `GetSubDef<CHeroSuitDef>` | 0x005935C4, strong | 0x005B43A2 (equal), 0x005B4EBA, 0x005B5BE6 (different): strong |
| `GetSubDef<CHeroSuitDef>` | the same | 0x005B3D7A (different): pick-any |
| `GetSubDef<CGoldDef>` | 0x006AE320, strong | 0x007CBDC0 (equal now): pick-any |
| `GetSubDef<CWeaponDef>` | 0x0042B1A6, strong | 0x005CBC36 (equal now): pick-any |
| `_List_base<long>` constructor | 0x0042AB58, pick-any | 0x005B43A2 (equal): strong |
| `CTCInventoryTrade::GetMenuBranchFromDefIndex` | 0x0059B79A, strong | 0x005AF64E (equal): strong |

- **What a cure needs, measured on trial objects:** `GetMenuBranchFromDefIndex`: with 0x005A04F7 and 0x005AF64E in one file all three functions are equal (9,469, 2,992 and 897 bytes); 0x005A3734 and 0x005AECC0 define it too. The other lookups need their homes as pick-any and the rest of the rows that define them.

**The 19 used copies that differ, all as at HEAD**

| Copy | Rows | Which kit takes it |
|---|---|---|
| `GetSubDef<CHeroSuitDef>` 0x005935C4 | 0x005B3D7A, 0x005B4EBA, 0x005B5BE6 | the next lookup kit |
| `GetSubDef<CAppearanceModifierDef>` 0x0057FF92 | 0x005B4EBA, 0x005B5BE6 | the next lookup kit |
| `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` 0x0040F020 | 0x005AF64E, 0x005B3D7A | none planned |
| `vector<long>::_M_insert_overflow` 0x00440990 | 0x005B4EBA | none planned |
| eleven functions of the maps and pairs of `CTCInventoryTrade`: 0x004292C0, 0x005B12F4, 0x005B17C6, 0x005B1A43, 0x005B1A8D, 0x005B2E8A, 0x005B2EC4, 0x005B3076, 0x005B3100, 0x005B31CF, 0x005B322B | 0x005AF64E | none planned |

## 4. Other copies that were wrong and are cured

| Copy | Row | Fable.exe calls | Overloads and homes |
|---|---|---|---|
| `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` 0x0040F020 | 0x005B36E9 | 0x005B37AA | two versions, plain 0x0040F020 and const 0x004365B0, one home each |
| `GetSubDef<CVillagePeopleDef>` 0x00512FE0: strong at HEAD (29, 27 and 25 bytes, stand-ins); pick-any, 182 bytes, equal now | 0x00659164, 0x00658FA2, 0x00783380 | 0x006591DB, 0x00658FCC, 0x007833D8 | one function in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, no overload, one home |
| `GetSubDef<CVillageDef>` 0x0065F440: no copy at HEAD; pick-any, 162 bytes, equal now | 0x00659164 | 0x0065919A | one function in the three PDBs, no overload, one home |
| `LowerBound` again, plain | 0x00659164 | 0x0065920C | as above. The file ends in the command line's mode now; `CDefPointer<const CVillagePeopleDef>::Release` 0x0050BFF0 and its destructor 0x0050F820 are equal for the same reason |
| the same, const, 0x004365B0 | 0x005CD33F | 0x005CD3CC, 0x005CD406 | as above |
| `GetPFirstThing` for a script name, 0x0056D050 | 0x00963640 | 0x00963707 | a member template, one function for each filter; this one has one home. 0x00962C10 expands it |
| deleting destructor of `CIntelligentPointer<CThingAICreature>` 0x004D6931 | 0x006DE8C0 | through the class table | made by the compiler, one function for each class |

The three other wrong copies of 0x005B43A2 were cured by C_SHARED_1B.

## 5. Evidence

- **Before the build, on trial objects:** own functions equal in 53 of 53 rows. Strong-definition check: 0 clashes. Clash check: the seven pairs of section 3, none new. Class tables: 53 of 53 rows as in Fable.exe. Rows outside the kit that include a source of it: 0.
- **Linker, before and after:** the home 0x00485815 with 23 of the 25 HEAD objects that defined the lookup strongly gives LNK2005 23 times (0x00811470 and 0x008115A0 were not linked); with the new objects none, and the image holds the home's copy. HEAD's 0x006AEB10 beside the new 0x006AEEA0 gives LNK2005, both new files do not. HEAD's 0x006AEEA0 beside 0x004B7980 (`operator==`) gave LNK2005 too; cured. Not repeated for part 2.
- **With the new switches off, the 4 headers change no reader** (measured at afc43a4078; at the commit of the build the four headers have the same text): the preprocessed text of every row that reads them is the same as at HEAD: engine/CDefString.h 5,601 rows, engine/CDefClassBase_GetSubDef.h 426, engine/CTCHeroAttachableAppearanceModifiers.h 40, engine/CTCEnemy.h 98.
- **localmodel.py:** 326 hits at HEAD, 134 now, none new. The rest are local classes that these rows had before (24 times CThing, 11 times CTCBase, 7 times CWorld). They were not tried on the shared headers in this kit.
- **LEAFHOME_COPIES.tsv:** 33 lines of these rows are cured: 25 for 0x00485815, 7 for 0x0042AF3C, 1 for 0x0056D050 (C_SHARED_1B has cured three more, of 0x005B43A2). Five stay: four for 0x005935C4 and 0x0057FF92 (0x005B4EBA, 0x005B5BE6), one for 0x00512FE0.
- **References to 0x006AEB10** (refs.py: calls, jumps, stored addresses): the call at 0x00895411, nothing else. No row gets another name; unwind rows of renamed parents: 0, all in the kit.
- **Marks that steer expansion:** the 53 sources had 34 of them (`__forceinline`, `__declspec(noinline)`, a switch of that kind), all from HEAD; each was compiled out alone. 21, in 13 rows, are needed: the row's own function changes without them; the `Inline-budget` line of these files names them. 13, in seven rows (0x005B3D7A, 0x005B5BE6, 0x006AEEA0, 0x0071DA70, 0x007294A0, 0x00757C90, 0x00864B30), are taken out: with all of a row's gone every function and class table of its object is the same. The kit adds none; the shared bodies of the lookups have theirs in the header, as before.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 53 of 53 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** 48 rows have a new test that runs the row's own function from the row's object; none links without it. They check every call in its order, the values that are written and the counts of the handles. Five rows keep theirs: 0x00783380 its landed logic test, because its object refers to a variable of an anonymous namespace, so that a test which links the object works in one tree only; the proof there is the bytes and the references; 0x005B43A2 the one of C_SHARED_1B, which runs its object; 0x00667D30 its landed one: its object calls a function of an anonymous namespace, whose name changes with the path of the source file, so a test that links the object works in one tree only (it was run here and is part of the control below); **0x005AF64E and 0x005B4EBA (2,992 and 3,372 bytes) their logic tests, which do not run the object:** for these two the proof is the bytes and the references. Tests outside the kit that take in a source of it: 0 (logs/testinc.log). No stand-in of a test is shadowed by the C library (altstage.py). All 51 tests pass on the built objects (logs/kit_tests.log).
- **Control, on trial objects before the build** (not repeated on the built ones, whose own functions have the same bytes): 1,251 errors, one at a time, in the own functions of the rows: jumps turned round, members and numbers moved. The tests notice 1,233. The others have no effect:
  - 0x005B36E9 at +0xDA and +0xDD, 0x006DDCD0 at +0x47, 0x008ED1F0 at +0x48 and +0x9C, 0x00811470 and 0x008115A0 at +0xCE: another number than 1 for `true`; it is only tested for zero.
  - 0x005B3D7A at +0x0C: the store repeats what `push ecx` has put there. At +0x65: the object of a call to the row's own stand-in for `GetSubDef<CHeroSuitDef>`, which does not use it.
  - 0x00664BA0 at +0x5C and 0x007CBDC0 at +0x88: the release of a handle after a lookup that failed; the lookup leaves it empty then, so the place is not reached.
  - 0x007079E0 at +0xAC and 0x0076C8A0 at +0x22: a store that the next lines overwrite before anything reads it.
  - 0x00658FA2 at +0x7A, +0x80, +0xAB and +0xB1: the bound of the loop, which returns at its last entry before the bound counts.
  - 0x007294A0 at +0x0E: the upper half of a sum of which only four low bits are used.

## 6. Open work, and not checked

- The names of section 3; the local classes that localmodel.py counts.
- 0x0076D900: its name should be `CTCEnemy`'s deleting destructor; a later kit.
- `g_InvalidSoundHandle` (0x0129D25C) is a descriptive name, and eight rows spell it `INVALID_SAMPLE_ID`. No PDB has either. 0x006DDCD0 follows the 35 files with the first spelling now.
- The order of functions in a linked image was not checked.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

2 in 2 rows, open work. The bytes of the copy equal Fable.exe; the name it calls is defined by no landed row.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x0076C810 | `??_GCTCEnemy@@UAEPAXI@Z` | `??1?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@XZ` | 0x004406A0 `??1list_T_004406a0@std@@QAE@XZ` | **no** |
| 0x0076C8A0 | `??_GCTCEnemy@@UAEPAXI@Z` | `??1?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@XZ` | 0x004406A0 `??1list_T_004406a0@std@@QAE@XZ` | **no** |

## Copies that differ from their landed function at HEAD already

The kit changes none of these 30 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 19 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 11.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??$_M_find@PAVCComponent@NUISystem@@@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@ABQAVCComponent@NUISystem@@@Z` | 0x005B1A43 | 1: 0x005AF64E | 0x005AF64E |
| `??$_M_find@PAVCComponent@NUISystem@@@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@ABQAVCComponent@NUISystem@@@Z` | 0x005B1A8D | 1: 0x005AF64E | 0x005AF64E |
| `??0?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@QAE@ABQAVCComponent@NUISystem@@ABU?$pair@VCWideString@@J@1@@Z` | 0x005B17C6 | 1: 0x005AF64E | 0x005AF64E |
| `??0?$pair@VCWideString@@J@std@@QAE@ABU01@@Z` | 0x005B12F4 | 1: 0x005AF64E | 0x005AF64E |
| `??8_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` | 0x0041C820 | 1: 0x005AF64E | none |
| `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` | 0x0041C830 | 1: 0x005AF64E | none |
| `??A?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@std@@QAEAAPAVCList@NUISystem@@ABQAVCComponent@3@@Z` | 0x005B3076 | 1: 0x005AF64E | 0x005AF64E |
| `??A?$map@PAVCComponent@NUISystem@@U?$pair@JJ@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAEAAU?$pair@JJ@1@ABQAVCComponent@NUISystem@@@Z` | 0x005B322B | 1: 0x005AF64E | 0x005AF64E |
| `??A?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAEAAU?$pair@VCWideString@@J@1@ABQAVCComponent@NUISystem@@@Z` | 0x005B3100 | 1: 0x005AF64E | 0x005AF64E |
| `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` | 0x004118C0 | 1: 0x005AF64E | none |
| `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | 0x0040F020 | 2: 0x005AF64E 0x005B3D7A | 0x005AF64E 0x005B3D7A |
| `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` | 0x004292C0 | 1: 0x005AF64E | 0x005AF64E |
| `?insert@?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@2@U32@ABU?$pair@QAVCComponent@NUISystem@@PAVCList@2@@2@@Z` | 0x005B2E8A | 1: 0x005AF64E | 0x005AF64E |
| `?insert@?$map@PAVCComponent@NUISystem@@U?$pair@JJ@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@2@U32@ABU?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@2@@Z` | 0x005B31CF | 1: 0x005AF64E | 0x005AF64E |
| `?insert@?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@2@@2@U32@ABU?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@2@@Z` | 0x005B2EC4 | 1: 0x005AF64E | 0x005AF64E |
| `??$GetSubDef@VCHeroSuitDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHeroSuitDef@@@@@Z` | 0x005935C4 | 3: 0x005B3D7A 0x005B4EBA 0x005B5BE6 | 0x005B3D7A 0x005B4EBA 0x005B5BE6 |
| `??$GetSubDef@VCAppearanceModifierDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCAppearanceModifierDef@@@@@Z` | 0x0057FF92 | 2: 0x005B4EBA 0x005B5BE6 | 0x005B4EBA 0x005B5BE6 |
| `??9_List_iterator_base@std@@QBE_NABU01@@Z` | 0x0041C7C0 | 1: 0x005B4EBA | none |
| `?_M_incr@_List_iterator_base@std@@QAEXXZ` | 0x0041C7A0 | 1: 0x005B4EBA | none |
| `?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z` | 0x00440990 | 1: 0x005B4EBA | 0x005B4EBA |
| `??$PeekTC@$$CBVCTCCombat@@@CThing@@QBE_NPAPBVCTCCombat@@@Z` | 0x0065654A | 1: 0x00667D30 | none |
| `?size@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QBEIXZ` | 0x0065F17B | 1: 0x006DE280 | none |
| `?erase@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@2@U32@@Z` | 0x0065DE1D | 1: 0x006DE8C0 | none |
| `??0?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@1@@Z` | 0x00655AD8 | 1: 0x0076C8A0 | none |
| `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | 0x0048550C | 1: 0x0076C9A0 | none |
| `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | 0x00485033 | 1: 0x0076C9A0 | none |

## Landing
- Order pairs: 0x006AEB10 stands before 0x006AEEA0 in link_order.txt already.
- Queue subject: `land: 51 rows use the one shared body of two definition lookups (C_GETSUBDEF_1)`
- Body: `GetSubDef<CCreatureDef> and GetDef<CThingBaseDef> had other copies under their names in these rows. Two more rows are homes that join their unit. No own function changes a byte.`
