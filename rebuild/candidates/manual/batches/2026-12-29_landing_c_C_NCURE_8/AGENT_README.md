# C_NCURE_8: 91 rows on the shared classes and the shared STLport text (engine morphs and decals, attack history, stand modes, villages, state groups)

Account C link-first kit, 91 rows, small switches in nine shared headers. No function of these rows changes its bytes. Drafts of the combined order (lane 1).

**On top.**

- **Four rows hold a helper that is not in Fable.exe,** the same as at HEAD. 0x00741370 and 0x00741390 (`EmitCModeScreamerAggressiveConstructor`), 0x008FF28D and 0x008FF29F (`ConstructMinionSitAtWork`). The helper stands in an unnamed namespace, nobody calls it, and it has a comment that begins with "Fidelity". Measured without it: the compiler writes no code at all into the objects of 0x00741390 and 0x008FF28D, because nothing in the file uses the constructor. 0x00741370 and 0x008FF29F take in the files of these two.
- **One row keeps its own text of a shared class:** 0x006DD4A0 (`vector<CAttackHistoryCombo>::resize`). The row calls erase and _M_fill_insert, and the compiler must see their bodies. With the shared vector the row's copies of erase 0x006DC9F0, `__copy` 0x006DBD50 and the deleting destructor of the class 0x004E1CFC differ from Fable.exe. The row holds eight classes of its own for this. HEAD has six of them (`pair`, `allocator`, `_STLP_alloc_proxy`, `_Vector_base`, `vector`, `CAttackHistoryCombo`); the kit adds the two tags `__false_type` and `random_access_iterator_tag`, because the bodies of erase, `_M_fill_insert`, `_M_insert_overflow` and the range helpers stand in the row now. The file is 182 lines longer than at HEAD.
- **0x0090C780 (`CTCVillage::SetGuardFollowingPlayer`) becomes an inline member** (pick-any instead of one strong function). FableWin.pdb's line records give it the line 228 of tc_village.hpp, so its body stood in the header; the coordinator's list for such changes has it. 0x0090C670 expands the function, so its object holds a copy; a strong home beside it is a clash (step 6b), and HEAD has the same pair. In Fable.exe the function stands close behind 0x0090C670, with the inline getter 0x0090C770 (`add ecx,0BDh ; jmp 0x00A01B50`) between, and not with the functions of `CTCVillage`. The row takes in the file of 0x0090C670. HOME_CHANGE.tsv has the line.
- **0x006DBCE0 gets its library name here.** The object of 0x006DCA50 holds a copy with the same bytes. It called the vector constructor 0x004F9408 by an old name until C_NR407_1 landed; since then the two copies are identical (step 6b).
- **One row gets another name:** 0x007CA600 is `std::_Construct` for a pair of `CIntelligentPointer<CThingObject>` and `bool` (HEAD: `Construct_PairIntelligentPointerThingObjectBool_007ca600`). No PDB name list has this instance. The function that it is stands in STLport, and other instances stand in the PDBs. Nothing in Fable.exe calls it directly. DESCRIPTIVE.tsv has the line.
- **0x00774D20 (`CTCShop::BuyItem`) holds the body of `CTCShop::GetFreeSaleItemPlaces`** (0x00774B40) as a second strong function, with the same text and the same line as at HEAD (`Fidelity: same-TU strong definition`). In retail both functions stand in tc_shop.obj. 0x00774C60 holds the same body at HEAD too. Step 6b counts the pair as a debt of HEAD. The call in the row is the only use of the copy. Without the body the row has 1,153 bytes instead of 1,149.
- **0x006C3E80 (`CTCFadeOutAndIn::UpdateFadingThings`) writes out the bodies of two vector constructors** (0x0062ED40, 0x0062ED90) with a pragma that keeps them out of line, for the shared vector. If they are only declared, the row has 199 bytes instead of 184. Both bodies equal their homes. HEAD had them in the row together with a vector of its own.
- **Two rows of the order stay at HEAD and are not in the kit:** 0x00722270 and 0x007222B0 (delete of the mesh morph set of `CTCAppearanceMorphBase`). Their copy of `__destroy_aux` 0x00722130 has 36 bytes instead of 85 at HEAD, and this stays open. Both call `~vector<CEngineTextureMorph>` 0x005BC0D3, and 0x00722130 expands it. The plain STLport text gives both rows and that copy the bytes of Fable.exe, but then the copy of 0x005BC0D3 is speed code (58 bytes; Fable.exe holds 35 bytes of size code). With the 35 bytes the compiler expands the function in the two rows too, or calls the destructor of a class around it. Tried: the switches of the shared headers, the flags /Gr /Ob1 /Os /O1 /Oi-, `inline_depth` 0 to 5, `extern template`, the size mode at several places. Only a hand-written `std::_Destroy` gave everything, and that is not retail's text.
- **14 rows get text of their own that steers the compiler and that HEAD does not have** (pragmas, `noinline`, `FABLE_FORCEINLINE`). Each piece was taken out once and the row compiled again:
  - `noinline` on two vector constructors: 0x006C3E80 (without it the copy of 0x0062ED40 has 111 bytes and differs; see above).
  - `noinline` on `operator++` 0x005B16FF, in size mode (`optimize` pragma): 0x006CF530 (without `noinline` the row has 772 bytes instead of 728; without the size mode the copy differs).
  - `auto_inline(off)` on `TransferBinaryIn` 0x00459083, in size mode (`optimize` pragma): 0x006DD1C0 (without it the row has 596 bytes instead of 520).
  - `noinline` on `__uninitialized_copy` 0x005BAF28, in size mode (`optimize` pragma): 0x00728830 (without it the copy of 0x006CADE0 differs; without the size mode the copy of 0x005BAF28 too).
  - `FABLE_FORCEINLINE` on `_Construct` and on one `__uninitialized_copy`, and the size mode (`optimize` pragma) for two copies: 0x006DD4A0 (without the first, copies of 0x006DBCE0, 0x006DBD90, 0x006DC670, 0x006DCA50, 0x006DCCC0 and 0x004F9408 differ; without the second, 0x004F9408 and 0x004E1CFC).
  - The size mode alone (`optimize` pragma), round the text of STLport or of a shared header, because the home of the copy is size code: 0x006CD890 (0x004DF532), 0x006D1250 (0x0042A168 and 0x0042AB73), 0x00706290 (0x00592E9E, 0x00485033, 0x0048550C, 0x0042B040 and 0x0057FF92), 0x00728D10 (0x005BC0F6, `~CArray<CEngineTextureMorph>`: 58 bytes instead of 5), 0x00774D20 (0x004D4033). Without it the copies in brackets differ from their homes.
  - The speed mode again (`optimize` pragma) at the end of the file: 0x008FF28D 0x0090272F 0x00902777 (without it the deleting destructor 0x004A9710 has 28 bytes instead of 30).
  - A written-out instance of the member template `CThing::GetTCDriver` 0x004ACB50: 0x007BDD77 (without it the copy is size code and differs).
- **11 rows declare specializations without a body** (`template<> ...;`), so that the compiler calls the function and writes no copy of it. That steers it too. HEAD's text does not have these lines. Without the line:
  - remove_copy_if: 0x006C3E80: copies 0x004A9760 (15 bytes), 0x006C4210 (63 bytes).
  - erase of a range: 0x006C3E80: copies 0x004A9760 (15 bytes), 0x004AA610 (35 bytes), 0x004AC0F0 (95 bytes).
  - erase of a range: 0x006C9220 0x006F3340: no byte of the row or of a copy that has a home changes, but the object holds the body and what it calls; the test of the row binds the called function itself.
  - copy constructor of the vector: 0x006DBCE0 0x006DC670: copies 0x004F9408 (118 bytes), 0x004F9450 (56 bytes).
  - _M_erase: 0x006DC9B0: copies 0x004DA252 (51 bytes), 0x004DB853 (51 bytes), 0x004DD1DB (66 bytes), 0x004E3644 (91 bytes), 0x004E6E43 (114 bytes).
  - _M_erase: 0x006DD1C0: copies 0x004E3644 (91 bytes), 0x004E6E43 (114 bytes).
  - _Destroy of a range: 0x00728830: copies 0x005BBBCE (41 bytes), 0x005BBF80 (44 bytes), 0x005BC0C6 (44 bytes).
  - _M_clear: 0x00728830: row 329 bytes instead of 311; copies 0x006CB340 (30 bytes).
  - copy constructor of the vector: 0x00728D10: copies 0x005B9DE7 (31 bytes), 0x005BA5AD (58 bytes), 0x005BAA6B (56 bytes), 0x005BAF28 (46 bytes), 0x005BB346 (106 bytes), 0x005BB9FA (35 bytes), 0x005BBC93 (60 bytes), 0x005BBDF1 (104 bytes).
  - _Destroy of a range: 0x0077B860: no byte of the row or of a copy that has a home changes, but the object holds the body and what it calls; the test of the row binds the called function itself.
  - _M_clear: 0x0077B860: row 329 bytes instead of 311; copies 0x0070B1C0 (30 bytes).
  - _M_insert_overflow: 0x007BAB60: copies 0x007B99E0 (266 bytes).
- **Four rows get compiler flags that HEAD does not have.** CATALOG_EDITS has the lines. Without the flag:
  - /Gr: 0x00728830: copies 0x006CADE0 (255 bytes).
  - /Gr: 0x0077B860: row 327 bytes instead of 311; copies 0x006CADE0 (255 bytes).
  - /Gr: 0x007CA600: the object holds no function of that name.
  - /d2inlT41: 0x00BEF830: row 217 bytes instead of 229; copies 0x00BEE660 (60 bytes), 0x00BEE710 (56 bytes).
  - /d2inlT41 lowers the limit for inlining. The landed row 0x00BECDE0 of the same unit has it. First tried in the source instead: `noinline` on the vector copy 0x005BB346 (the shared switch FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_CALLED) gives the row, but then the copies of 0x00BEE660 (97 bytes) and 0x00BEE710 (74 bytes) call 0x005BB346 as well and differ. The plain STLport text without any of the switches, under /Gr alone, gives the row and these two copies, but the used copy of 0x005BB346 is speed code then (87 bytes; Fable.exe holds size code with a frame pointer). `inline_depth` does not stop the call from being expanded (340 bytes), and with the two copies only declared the row has 233 bytes.
- **59 rows set shared switches whose text in the header steers the compiler,** and HEAD's rows do not. The table "Switches that steer" at the end has every one with its rows and what happens without it. It was made from the text that the compiler gets, not from the names of the switches: `noinline`, `FABLE_FORCEINLINE`, `optimize` and `auto_inline` pragmas, and text marked "Fidelity: scaffolding" (19 switches in 38 rows). 23 rows of the kit lose private `noinline` or `auto_inline` text; 19 of them are among these. In the second cure 18 switch lines left the rows, because no byte of a row or of a copy with a home changed without them.
- **One body stands in a shared header instead of in four rows:** `_M_erase` 0x004DA252 of the tree with the key EHeroExperienceStatCategory is size code (`optimize` pragma). engine/CHeroStatIncreaseData.h has it behind FABLE_RETAIL_CHEROSTATINCREASEDATA_TREE_MERASE_SIZE_OWNER, for 0x006DC1F0, 0x006DC450, 0x006DCBF0 and 0x006DD1C0. Without the switch their copies have 51 bytes and differ.
- **Nine shared headers change,** behind switches that are off by default; no layout changes. 3,451 landed rows read them; with the switches off the text that the compiler sees is the same for all of them. The list is below.
- **25 rows keep the test of HEAD,** which holds a copy or a model of the function and does not run the object of the row. In these rows only copies of other functions changed or left the object; the function itself equals Fable.exe, as at HEAD. MODEL_TESTS.tsv lists them. Open work.
- **26 copies in 12 rows differ from their homes.** The rows do not use them, and they differ the same way at HEAD. The list is below.
- **0x007BDD77 does not write the class table of `CIntelligentPointer<CThing>` any more.** It calls the constructor 0x004A96F0 as Fable.exe does and only declares it. VT_GONE.tsv names 0x0078AF00, whose object holds that table with the one slot of Fable.exe.
- **0x00AC8540 left the kit.** Its text at HEAD stays. The draft needed an `if (false)` before a loop and would have brought a second, different `PaintSegment` (0x00AC8170).
- **0x0077B860 came in for 0x0077B700.** Its text at HEAD had a short copy of `__uninitialized_copy` (60 bytes instead of 155). It uses the shared vector now, the same way as 0x00728830.
- **0x0070D2F0 (`CAnimSet::AddAnim`) calls two vector functions under their right names now:** 0x00710980 and 0x00710F70. At HEAD the calls named a vector without an allocator, and the second one a type mark that the function does not have.

## What was wrong

The rows declared classes for themselves that a shared header has: 385 classes and structures in 39 rows, most of them a private copy of the STLport vector, list or tree. 11 are left: the eight of 0x006DD4A0, and three that no shared header has (`CIsThingDead` in 0x006C3E80, `CModeCarryingPlateStand` in 0x0073FC10, `CModeCarryingGoodsStand` in 0x0073FCE0). A change of a shared class did not reach the private copies.

## What to read

- **`CTCCarryable::SetAsCarriedBy` 0x00705D40:** all classes come from the shared headers now. It calls `IsAllCarriedThingsBypassFilter`, `RemoveAllMeshEffectsInheritedFromCarrier` and `InheritMeshEffectsFromCarrier` by the names of the PDBs.
- **`CTCVillage`:** 0x0090C670 and 0x0090C780. `GuardFollowingPlayer` (+0xBD) has the type of Ego_r.pdb behind a switch.
- **The key erase of four trees:** 0x006C9220, 0x006F3200, 0x006F3340 and 0x006F50B0 use the tree of stlport/fable_map.h.
- **`CIntelligentPointer<CThingObject>` as the element of a vector:** 0x007B8380 (`__uninitialized_copy`), 0x007B99E0 (`_M_insert_overflow`) and 0x007BAB60 (`push_back`). **As a pair with a bool:** 0x007CA5A0 and 0x007CA600.
- **Sorting of decals:** 0x00BEE280 to 0x00BEF830, nine rows.
- **0x0097FEA0 `AIAction_FindAGuardAndYellForHelp`:** the row had made-up names for the results of an action. It uses those of engine/EAIAction.h.
- **0x0073FC10:** the base class `CModeCarryingStandBase` comes from engine/NCreatureMode_CModeCarryingWeaponStand.h.

## Shared headers

| header | switch | rows that set it |
|---|---|---|
| engine/CAnimSet.h | FABLE_RETAIL_CANIMSET_ADDANIM | 0x0070D2F0 |
| engine/CCarryableDef.h | FABLE_RETAIL_CCARRYABLEDEF_TAIL | 0x00705D40 |
| engine/CHeroStatIncreaseData.h | FABLE_RETAIL_CHEROSTATINCREASEDATA_TREE_MERASE_SIZE_OWNER | 0x006DC1F0 0x006DC450 0x006DCBF0 0x006DD1C0 |
| engine/CTCCarryable.h | FABLE_RETAIL_CTCCARRYABLE_UPDATECARRIEDPOSITION | 0x00705D40 |
| engine/CTCCarrying.h | FABLE_RETAIL_CTCCARRYING_ISBYPASSFILTER | 0x00705D40 |
| engine/CTCFadeOutAndIn.h | FABLE_RETAIL_CTCFADEOUTANDIN_UPDATEFADINGTHINGS | 0x006C3E80 |
| engine/CTCHeroAttachableAppearanceModifiers.h | FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ISNAKED | 0x00706290 |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_TYPED | 0x0090C670 |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_SET_BODY | 0x0090C670 |
| engine/NGraphicAppearance_CTCGraphicAppearance.h | FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CARRIEREFFECTS | 0x00705D40 |

## Tests

- 66 rows have a test of their own that links the object of the row and runs its function; 25 keep a test with a copy or a model (named on top).
- **Control.** 2,692 objects with one changed instruction each in the function of the row: the tests failed on 2,305 and passed on 387. Every row has changed objects that fail.
- The changed objects that pass are listed in controls.tsv. They are sorted by the kind of the instruction; they were not proven one by one. The largest kinds: the address of an empty object on the stack, the end check of a component search where the component is always there, a bit test with one more bit, a store that is written again or not read, and a division by a constant that shows only with large counts.
- Every one of the 66 tests needs the object of its row: without it the test does not link.

## Proof

- **Bytes.** All 91 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 44 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Against Fable.exe alone.** The object of every row was compared with Fable.exe itself, not with an older object of ours: exe.py says 91 of 91 rows equal (all bytes, all targets), retail.sh 91 of 91 (exception tables, strings and unwind blocks too).
- **Copies that the rows use.** 0 used copies differ from their home (copies.py, homes.py).
- **Copies outside the kit (step 6b).** 0 clashes; 4 lines that stand at HEAD too: 0x006D1250 and 0x00706290 (copy of 0x0057FF92), 0x00705D40 (copy of 0x005CC10E), 0x00774D20 (0x00774B40, see on top). 45 names are new in the kit. 28 landed objects outside the kit hold a copy of one of them: all 28 identical, 0 listed as different.
- **Selection change (step 7d).** 2 homes, 0x007CA600, 0x0090C780, go from strong to pick-any. 1 are members of class templates (0x007CA600): the language rule makes them pick-any. 1 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x0090C780). No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 91 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 1063 references read, 0 to a wrong address or value.
- **Copies under their real name, whose home still has a stand-in name (calltgt.py).** 7 calls: 0x0070CE10 (home 0x0043E060), 0x00728830, 0x0077B860 and 0x00BEE280 (home 0x006CADE0), 0x00728D10 (home 0x00722130), 0x00774D20 (home 0x007770C0), 0x0097FEA0 (home 0x007923C0). Each copy equals Fable.exe at the address that Fable.exe calls there, in length, in bytes and in every reference. The homes are rows outside this kit; the C_ONE kits give them these same names: 0x006CADE0, 0x00722130, 0x007770C0, 0x007923C0, and 0x0043E060 (`fill_n<float*>`), which is added there.
- **Things (ROWDATA).** 91 rows read, 65 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 77 sources, 2 lines to review, both in 0x006DD4A0 (`__false_type`, `random_access_iterator_tag`): two of the eight classes that this row keeps, see on top. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 3 addresses that got a name: 2 end as agree_std, 1 end as agree_descriptive.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 91 rows that have a HEAD object.

**Not checked.** The game was not run.

## Copies that differ and are not used

As at HEAD, line for line. The row does not call them.

| row | copies |
|---|---|
| 0x006CF530 | CDefPointer<const CGiftDef>::SetDynamicCast (0x00592E6F) |
| 0x006D1250 | CDefPointer<const CAppearanceModifierDef>::SetDynamicCast (0x00592E9E); deleting destructor of CDefPointer<const CThingBaseDef> (0x005B1B5E); constructor of std::_List_base<long> (0x0042AB58); destructor of vector<CDefPointer<const CThingBaseDef> > (0x005B31AC) |
| 0x006DC1F0 | clear of the tree with the key EHeroExperienceStatCategory (0x004DB853); destructor of the tree with the key EHeroExperienceStatCategory (0x004DD1DB) |
| 0x006DC450 | clear of the tree with the key EHeroExperienceStatCategory (0x004DB853); destructor of the tree with the key EHeroExperienceStatCategory (0x004DD1DB) |
| 0x006DC9B0 | clear of the tree with the key EDamageAttribute (0x004E7749) |
| 0x006DCBF0 | clear of the tree with the key EHeroExperienceStatCategory (0x004DB853); destructor of the tree with the key EHeroExperienceStatCategory (0x004DD1DB); _M_create_node of the tree with the key EDamageAttribute (0x004F9934) |
| 0x006DD1C0 | clear of the tree with the key EDamageAttribute (0x004E7749); clear of the tree with the key EHeroExperienceStatCategory (0x004DB853); destructor of the tree with the key EHeroExperienceStatCategory (0x004DD1DB) |
| 0x00705D40 | CThing::GetTC<CTCVolumeContainmentTracker> (0x00660E23) |
| 0x0076EB00 | vector<bool>::erase(first, last) (0x004676BB); vector<bool>::resize (0x00467686) |
| 0x007CACB0 | CThing::PeekTC<const CTCFish> (0x005C15F1); CThing::PeekTC<const CTCInventoryItem> (0x005C163D) |
| 0x009609B0 | constructor of C2DBoxI from a point and a size (0x00434740); CThing::PeekTC<const CTCPerceiveThing> (0x006564B3); CThing::PeekTC<const CTCHeroOpinionDeedLog> (0x00660F6A) |
| 0x0097FEA0 | CDefPointer<const CExpressionDef>::Release (0x004D69EC); destructor of CDefPointer<const CExpressionDef> (0x004D99BF) |

## Switches that steer

What the text of each switch holds: I = `noinline` or `FABLE_FORCEINLINE`, M = an `optimize` pragma, S = a comment that calls the text scaffolding, B = none of these, but the switch shows or hides the body of a function (these were picked by the name of the switch). The last column says what the row is without the switch; "copy" names the home of a copy that then differs from Fable.exe, with the length of the wrong copy.

| switch | text | rows: without it |
|---|---|---|
| FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 | M | 0x0073FC10 0x0073FCE0 0x00741390: copies 0x0041CCE4 (31 bytes) |
| FABLE_RETAIL_CBASICSTRING_LESS_BODY | I | 0x006C3620 0x006C37D0: copies 0x006C31B0 (112 bytes) |
| FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS | I | 0x006C3620 0x006C37D0: copies 0x0042AAB3 (16 bytes) |
| FABLE_RETAIL_CCHARSTRING_LESS_INLINE | I | 0x006C3620 0x006C37D0: copies 0x0042AAB3 (16 bytes), 0x006C31B0 (83 bytes) |
| FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY | I M S | 0x00705D40: row 536 bytes instead of 526<br>0x00706290: row 247 bytes instead of 215 |
| FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCARRYABLEDEF_SIZE_BODY | I M S | 0x00705D40: copies 0x005CC10E (182 bytes) |
| FABLE_RETAIL_CDEFINITIONMANAGER | I M S | 0x00705D40: row 536 bytes instead of 526<br>0x00706290: the row does not compile |
| FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY | I S | 0x00706290: row 237 bytes instead of 215 |
| FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY | I M S | 0x006CF530 0x006D1250 0x00705D40 0x0076EB00 0x00774D20: copies 0x00485033 (27 bytes), 0x0048550C (27 bytes) |
| FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD | I | 0x00706290: copies 0x0042B040 (101 bytes), 0x00592E9E (47 bytes)<br>0x0097FEA0: copies 0x007923C0 (112 bytes) |
| FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26 | I S | 0x0070AA50 0x0077B700: row 46 bytes instead of 155<br>0x0077B860: row 282 bytes instead of 311; copies 0x0077B700 (46 bytes)<br>0x00BEE660: row 60 bytes instead of 167<br>0x00BEE710: row 56 bytes instead of 155<br>0x00BEE840 0x00BEEE40: the row and its copies with a home are the same; only the unused copy of the constructor of the pair changes (kept, so that it is the same in all rows of the unit)<br>0x00BEF640: row 74 bytes instead of 181<br>0x00BEF700: row 116 bytes instead of 249 |
| FABLE_RETAIL_CHEROSTATINCREASEDATA_TREE_MERASE_SIZE_OWNER | M | 0x006DC1F0 0x006DC450 0x006DCBF0 0x006DD1C0: copies 0x004DA252 (51 bytes) |
| FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE | B | 0x007BDD77: copies 0x004A96F0 (31 bytes), 0x004A9710 (28 bytes) |
| FABLE_RETAIL_CSHOPITEM_INLINE_CTOR | B | 0x00774D20: copies 0x00778280 (142 bytes) |
| FABLE_RETAIL_CSOUNDINIT_INLINE_CTOR_TYPE_LAST | B | 0x007CACB0: row 2972 bytes instead of 2974 |
| FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST | I | 0x00734190 0x00770F20: the row does not compile |
| FABLE_RETAIL_CTCVILLAGE | I | 0x0090C670: the row does not compile |
| FABLE_RETAIL_CTHING | I | 0x00705D40: the row does not compile |
| FABLE_RETAIL_CTHINGCOMPARE_NEAREST_AICREATURE_SIZE_BODY | M S | 0x0097FEA0: copies 0x0065DA97 (177 bytes) |
| FABLE_RETAIL_CTHINGSOUNDEMITTER_MEMBERS | S | 0x00836AD0: the row does not compile |
| FABLE_RETAIL_DEF_CLASS_BASE | I | 0x00706290: the row does not compile |
| FABLE_RETAIL_ENGINE_MORPH_ALLOCATE_SIZE_PASS33 | M | 0x00728830: copies 0x005B9DE7 (31 bytes) |
| FABLE_RETAIL_ENGINE_MORPH_COPY_SIZE_PASS33 | I M | 0x00728830: row 282 bytes instead of 311; copies 0x005BBC93 (46 bytes) |
| FABLE_RETAIL_ENGINE_MORPH_DESTROY_SIZE_PASS33 | I S | 0x00728D10: copies 0x005BC0C6 (44 bytes) |
| FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33 | I M | 0x00728830: copies 0x005B9DE7 (31 bytes), 0x005BAA6B (56 bytes), 0x005BB346 (87 bytes), 0x005BB9FA (35 bytes), 0x005BBC93 (155 bytes) |
| FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33 | I M | 0x006CA8C0 0x006CB390 0x006CB470: copies 0x005B9DE7 (31 bytes), 0x005BAA6B (56 bytes), 0x005BAF28 (46 bytes), 0x005BB346 (87 bytes), 0x005BB9FA (35 bytes), 0x005BBBCE (41 bytes)<br>0x006CB0D0: row 60 bytes instead of 155; copies 0x005BAA6B (56 bytes), 0x005BAF28 (46 bytes), 0x005BB346 (106 bytes), 0x005BB9FA (35 bytes) |
| FABLE_RETAIL_GET_OPINIONS_PASS30 | I M | 0x0070CE10: copies 0x00450E3A (56 bytes), 0x004516E7 (91 bytes) |
| FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29 | I M S | 0x00728D10: row 251 bytes instead of 216; copies 0x00722130 (36 bytes) |
| FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY | M S | 0x007BDD77: copies 0x00410DE0 (31 bytes) |
| FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26 | I M S | 0x0070AA50 0x0077B700 0x0077B860 0x00BEE660 0x00BEE710 0x00BEE840 0x00BEEE40 0x00BEF640 0x00BEF700: copies 0x005BAA6B (56 bytes), 0x005BB346 (87 bytes)<br>0x00BEF830: copies 0x005BAA6B (56 bytes), 0x005BB346 (59 bytes), 0x00BEE660 (97 bytes), 0x00BEE710 (74 bytes) |
| FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26 | I M S | 0x007B90F0: copies 0x00467686 (85 bytes), 0x004676BB (58 bytes) |
| FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE | I | 0x00774D20: copies 0x00777A90 (41 bytes) |
| FABLE_RETAIL_STLP_DECAL_CLEAR_EXPANSION_PASS26 | I | 0x00BEF830: row 252 bytes instead of 229; copies 0x00BEF580 (37 bytes) |
| FABLE_RETAIL_STLP_DECAL_CONSTRUCT_INLINE_PASS26 | I | 0x00BEE660: row 43 bytes instead of 167<br>0x00BEE710: row 40 bytes instead of 155 |
| FABLE_RETAIL_STLP_DECAL_PAIR_INLINE_PASS26 | I | 0x00BEE660: row 46 bytes instead of 167<br>0x00BEE710: row 42 bytes instead of 155<br>0x00BEE840: row 48 bytes instead of 161<br>0x00BEEE40: row 94 bytes instead of 210<br>0x00BEF640: row 58 bytes instead of 181<br>0x00BEF700: row 102 bytes instead of 249<br>0x00BEF830: row 226 bytes instead of 229; copies 0x00BEF580 (37 bytes) |
| FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE | I | 0x00728D10: copies 0x005BC0C6 (8 bytes), 0x005BC0D3 (30 bytes)<br>0x00BEF830: row 249 bytes instead of 229; copies 0x00BEF580 (32 bytes) |
| FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE | I | 0x006C9220 0x006F3200 0x006F3340 0x006F50B0: the row does not compile |
| FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY | M S | 0x006C3620 0x006C37D0: copies 0x0042AAB3 (43 bytes) |
| FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY | M S | 0x006D1250 0x00774D20: copies 0x004294E2 (64 bytes) |
| FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 | M S | 0x006C9220 0x006CF530 0x006DC450 0x006F3200 0x006F3340 0x006F50B0 0x00774D20 0x0078F820: copies 0x004292C0 (54 bytes) |
| FABLE_RETAIL_STLP_REMOVE_IF_INLINE | B | 0x006C3E80: row 159 bytes instead of 184 |
| FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE | B | 0x006F3200 0x006F50B0: the row does not compile |
| FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE | B | 0x00734190 0x00770F20: copies 0x004DA5A1 (36 bytes) |
| FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 | M S | 0x0078F820: copies 0x004D6915 (30 bytes) |
| FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33 | M | 0x0078BD60 0x007B8380 0x007B90F0 0x007B99E0 0x007BA550 0x007BAB60 0x007CA5A0 0x007CA600 0x007CACB0 0x00966AF0: copies 0x0065D7BA (30 bytes) |
| FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32 | M S | 0x0084C540 0x0090C670 0x0094B400 0x0094D430 0x0094FC00 0x009609B0 0x0097FEA0: copies 0x004D6931 (30 bytes) |
| FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29 | M S | 0x007B90F0 0x007BA550 0x007CACB0 0x00966AF0: copies 0x0065E133 (32 bytes) |
| FABLE_STLP_OUTOFLINE_UNINIT_COPY | I | 0x00774D20: copies 0x00777430 (109 bytes), 0x00777FE0 (266 bytes)<br>0x007B8380: the object holds no function of that name<br>0x007B99E0: row 265 bytes as well, but other bytes |
| FABLE_STLP_OUTOFLINE_UNINIT_FILL_N | I | 0x00774D20: copies 0x00777FE0 (259 bytes)<br>0x007B99E0: row 265 bytes as well, but other bytes<br>0x00BEE710: the object holds no function of that name |

**Gate.** The full gate passed on FullDecomp-C f1ee0f84e0; stage sha da1ef7a8e626c3f82b6a69e2651074a4ef398df4.

## Landing

- Queue subject: land: morphs, decals, attack history, stand modes and state groups use the shared classes and the shared STLport text
- Body: 91 rows. The rows use the shared classes and the shared vector, list and tree instead of private copies. Nine shared headers get declarations, typed members and one size-mode body behind switches. 66 rows get a new test that runs the code of the row.
