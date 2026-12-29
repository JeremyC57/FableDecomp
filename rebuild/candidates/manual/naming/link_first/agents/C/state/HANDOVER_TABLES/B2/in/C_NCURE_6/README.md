# C_NCURE_6: 77 rows of the inventory, the village, the interface and the creatures: equal copies, shared classes, real names

Account C kit, made on C's second machine. 77 rows, the sources of all of them change. 13 shared headers get 15 switches, all off by default. No own function changes a byte. 16 rows get other compiler flags. Built with VC7.1 RTM (cl 13.10.3077) at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **One used copy still differs from its home:** 0x00607330 `ConstructLogbookList` holds and uses `~_List_base<CComponent*>` 0x0042ABCA with 62 bytes, as at HEAD. 41 forms were measured; each one with the right copy changes the row itself.
- **0x005C9A95 leaves the kit,** open work. Its text needs the bodies of four neighbours (0x005C47D5 0x005C4F42 0x005C5F11 0x005C8176) in sight. They are ordinary functions of the same file, so they must not stand a second time beside their homes; the form is one file text with the four as thin rows, and two of them belong to another kit.
- **Two copies that nobody uses are new in their bytes** (they differed at HEAD too, with 49 and 59 bytes): 0x0063F2C0 (118 bytes) in 0x0063FD40 and 0x00669040 (183 bytes) in 0x0066A1E0. They have the size of their homes; the squares of the distance are taken in the other order. The rows themselves need that order, the homes the opposite one. Fable.exe has one text of `OverlappingCircle::operator()`, so neither spelling is the original one: open work (LATER_ROWS.tsv). The same goes for `CThingFilter_OverlappingCircle::operator()` 0x0063EF50 in both rows: at HEAD it was used, now nobody uses it.
- **0x0065A8EE keeps nine local classes** (LOCAL_KEPT.tsv) although shared headers have them. With the shared classes the function has its 385 bytes, but 15 of them differ: esi and edi change places. 15 forms were tried. Its `GetTC` is an ordinary member there, so that no copy of 0x00660DD8 with other bytes is left in the object.
- **Ten rows keep their old tests** (MODEL_TESTS.tsv). These tests do not link the row's object: open work, not evidence. In nine rows only copies change (0x0059F51E 0x005B2337 0x005BB1CF 0x005BB1FA 0x005C1946 0x005EE77C 0x005F1526 0x00619560 0x00625340), in 0x007E2780 only the name (logs/copiesonly.tsv).
- **Three more tests do not link the row's object:** those of 0x005CACB9, 0x0066A1E0, 0x008099B0. The rows use an unnamed namespace, and its symbols hold a number made from the path of the source, so a test in the repository cannot name them. The tests compile the row's source themselves, without optimisation. In this kit the same cases with the same expected logs also ran on the trial objects of the three rows, and the errors below were put into those objects.
- **Six names stand in FableWin.pdb and Ego_d.pdb, but not in Ego_r.pdb** (two builds of one source, so two files and not two witnesses): 0x005C1121 `std::fill`, 0x005F8EC0, 0x00656677 `PeekTC<const CTCBattleCharge>`, 0x006604EB, 0x00660DD8 `GetTC<CTCVillageMember>`, 0x006C1E70. Ten names of STLport members stand in no PDB; they are as at HEAD. The kit has no new descriptive name.
- **0x005F1B10 still defines four neighbours a second time,** as ordinary functions, as at HEAD: `GetCategory` 0x005EDE37, `GetAbilityLevel` 0x005EDE93, `GetAbilityPDef` 0x005EDFD9 and `GetMiscThingsDef` 0x005EE3B3 (the last one also in 0x005EEDE2 and 0x005F694D). C_NCURE_18 makes 0x005EEFF2 the one file text of tc_inventory_abilities.cpp with the four as thin rows; after its landing 0x005F1B10 can become a thin row of it too (LATER_ROWS.tsv).
- **0x005EDE7F of C_NTEXT_8 waits for this kit:** 0x005F1B10 had a second definition of `GetAbilityGraphicIndex` too. That one is gone here.
- **Two headers have the same text in another kit:** engine/CAbilityDef.h in C_WSCRIPT_1, the switch of engine/CTCTavernGame.h in C_NTEXT_8. C_WSCRIPT_1 lands first, so this kit drops its edit of engine/CAbilityDef.h before the build. Four more headers are also changed by other kits, at other places (engine/CTCVillage.h, engine/CThingAICreature.h, engine/CTCInventoryAbilities.h, engine/CTCHeroAttachableAppearanceModifiers.h).
- **8 addresses are expected to move in the name tracker** (EXPECTED_ADD.tsv): 7 to `agree_pdb`, 1 to `agree_std`. Forecast from the tracker's own measurement of HEAD.
- **0x005C1121 and 0x00660DD8 become pick-any,** because they are templates now. In the object of 0x005C2831 two more templates change from strong to pick-any: `std::__uninitialized_copy` and `std::__uninitialized_fill_n` for `NInventory::CItem*`.

The three tests of the owner, in one line each: *matches retail:* own functions have the bytes of Fable.exe, targets included. *Behaves as retail:* 64 rows have a test on their own object, three on their own source, ten keep their models. *Clean portable C++:* the local classes of 37 rows are gone, no new asm, no volatile.

**Copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | 162 | 1 |
| unused | 111 | 38 |

No copy differs that did not differ at HEAD (logs/copies_head.txt, logs/copies_new.txt). Two unused ones have other bytes than at HEAD and still differ: 0x0063F2C0 and 0x00669040, see above.

## 1. What changed

- **Local classes:** 276 definitions in 41 rows at HEAD, 12 in 4 rows now. Besides the nine of 0x0065A8EE: `CThingFindHeightZBelowAt` in 0x0066A1E0 and `CToIntelligentPointer` in 0x008099B0 (functors of unnamed namespaces), `CCreatureAction_CastWillRaiseDeadSpell` in 0x008BC1A0. For these three no shared header has the class.
- **Names:** four rows had stand-in names. 0x005C1121 is `std::fill` for `NInventory::CItem`, 0x00660DD8 `CThing::GetTC<CTCVillageMember>`, 0x0079A610 `CTCSummonSpell::GetResetCreatureManaCost`, 0x007E2780 `CTCFineDialogue::Reset`. Their callers in the kit (0x005C2831 0x005EEA9B 0x0065B0B4) use the names, and 0x00896120 calls `CTCVillage::TryToRespawnDefNamed` 0x0065B349 by its own.
- **0x0065935E:** the component 0xC3 that this row looks for is `CTCDrunkenness`, not a sleep timer.
- **Copies:** the shared STLport and engine bodies are written with the switches that give the bytes of their homes. The component lookups (`GetTC`, `PeekTC`) test the presence bits themselves, so that they need no copy of `CThing::HasTC` 0x004118C0. Nine objects still have one, because the rows or the bodies they include ask `HasTC` itself (0x005C552C 0x005EB590 0x00600B60 0x00607330 0x00621A20 0x0077D5B0 0x00896120 0x008BC1A0 0x008DD7E0). Eight equal the home; the one in 0x005C552C (8 bytes, unused) is that of HEAD.
- **Compiler flags** (CATALOG_EDITS.tsv): `/Gr` in 12 rows, because the STLport helpers they call take their arguments in registers; `/d2inlS20` in 0x005F4B30 and 0x005F64DD, `/d2inlT200` in 0x0063FD40 and 0x0066A1E0, because the homes of their copies expand what the default budget leaves as calls. In 0x005F64DD `/Oy-` goes.
- **Two lookups stand in the rows themselves:** `CDefinitionManager::GetDef` in 0x005C7452 0x005CACB9 0x00607330 and `CDefClassBase::GetSubDef` in 0x005C7452 0x005CACB9, as at HEAD, one and the same text each. A later kit replaces the lookups (decision of the coordinator).
- **Marks that steer the compiler,** two rows, both named in the sources. 0x00627400 has three new regions `#pragma inline_depth(0)`: round the constructors of `plist_cat_component` and `pactions_list` and round `SetDeletion`. Fable.exe calls 0x00429C15, 0x00429C15 and 0x0042CD84 there and expands the same constructor at `pmenu_entry_cat`; without the region at `plist_cat_component` the function has 780 bytes, without that at `pactions_list` 783, without that at `SetDeletion` 793, without all three 872; it needs 742. HEAD had no regions, but copies with wrong bytes. 0x005EEA9B reads `Abilities` through a pointer in a local, as at HEAD; without it one byte differs (the order of base and index in one address).
- **Pragmas that go:** `#pragma auto_inline` in 0x005A30A1 0x005C7452 0x005CACB9 0x005F1B10 0x005F694D. Without it every function of the objects keeps its bytes and its targets.
- **One template has a body of its own** in 0x00707B10 (the value constructor of `pair<CMeshInfo, CEngineTextureMorphSet>`, marked `Fidelity`): with the generic text the row has 439 bytes for 526.

## 2. The shared headers

| Header (engine/) | Switch FABLE_RETAIL_ | What it gives | Used by | Rows that see the header |
|---|---|---|---|---|
| CAbilityDef.h | `CABILITYDEF_STATGETTYPENAME` | `StatGetTypeName`, inline (FableWin.pdb: line 13 of ability_def.hpp) | 0x005F1B10 | 4 |
| CMinimapData.h | `CMINIMAPDATA_CTOR_DECL` | the constructor, declared | 0x00642A30 | 15 |
| CTCDExplosion.h | `CTCDEXPLOSION_SETSPECIFICTHINGS` | `SetSpecificThingsToHit`, declared | 0x0080CC40 | 36 |
| CTCFineDialogue.h | `CTCFINEDIALOGUE_RESET` | `Reset`, declared | 0x007E2780 0x0065B0B4 | 3 |
| CTCHeroAttachableAppearanceModifiers.h | `CTCHEROATTACHABLEAPPEARANCEMODIFIERS_GETMESHES` | `GetMeshesAndMorphSets`, declared | 0x00707B10 | 42 |
| CTCInventoryAbilities.h | `CTCINVENTORYABILITIES_RESETASSIGNED` | `ResetAssignedAbilities`, declared | 0x005F694D | 131 |
| CTCRandomAppearanceMorph.h | `CTCRANDOMAPPEARANCEMORPH_SETAPPEARANCESEED` | `SetAppearanceSeed`, declared | 0x008BC1A0 | 8 |
| CTCSpecialAbilities.h | `CTCSPECIALABILITIES_TOGGLEUSINGABILITY` | `ToggleUsingAbility`, declared | 0x005EEA9B | 110 |
| CTCTavernGame.h | `CTCTAVERNGAME_VECTORS` | the six vectors with their types, same places | 0x005EC8A0 | 144 |
| CTCVillage.h | `CTCVILLAGE_TOGGLETORCHTYPES` | `InitialiseToggleTorchTypes`, declared | 0x00659295 | 216 |
| CTCVillage.h | `CTCVILLAGE_ONKILL` | `OnKill`, declared | 0x0065B0B4 | 216 |
| CTCVillage.h | `CTCVILLAGE_RESETCRIER` | `ResetCrier`, declared | 0x0065935E | 216 |
| CThingAICreature.h | `CTHINGAICREATURE_REQUIRESAUTOPLACEMENT` | `RequiresAutoPlacement`, declared | 0x0065935E | 1177 |
| CThingBodyReorienter.h | `CTHINGBODYREORIENTER_FILL` | `FillBodyReorientationPossibleIntersecting`, declared, and the inline `GetThingSearchTools` | 0x00863CA0 | 3665 |
| NPlayerGui_CDrawQuestInfo.h | `CDRAWQUESTINFO_ADD_ELEMENTS` | `AddTimer`, `AddCounterList`, `AddTick`, declared | 0x0064F93F 0x0064FA77 0x0064FADF | 115 |

With the switches off none of these rows changes: the text after the preprocessor was compared (logs/header_readers.txt). In engine/CAbilityDef.h and engine/CMinimapData.h one size check got its old number, so that its name stays as it was.

## 3. Evidence

- **Trial objects against Fable.exe alone** (logs/retail.tsv): 77 of 77 rows EQUAL, all bytes, the target of every relocation, unwind blocks and strings.
- **Before the build:** call targets: 761 functions compared, 0 new differences in bytes. New local classes: 0. Rows outside the kit that include a source of it: 0. Class tables: as in Fable.exe (logs/class_tables.txt).
- **Step 6b on the trial objects:** 0 clashes, 20 pairs of HEAD (logs/STRONGDEF.txt): copies of ordinary functions that a row needs in sight and that stand in it at HEAD already. One early check of this builder's own build line (clash_t.py) lets through only pairs that HEAD has with the same name, home, row and selections (the user's answer of 2026-12-28 for it: "Let old ones through"); the full gate is unchanged and knows no such list. The 0 comes from a changed copy of the lane's script (sd6b_own.py, logs/6b_own.txt): it takes as new names only the rows whose name changes (HAND.tsv), as SELF_SYMBOLS.tsv of a built kit does. The unchanged script (sd6b_t.py, logs/6b_unchanged.txt) takes every `// Leaf:` line for a new name and prints 5 lines more. The older unchanged script (sd6b.py, logs/6b_unchanged_gen.txt), which reads a tree of 27 December, prints the same 5 lines and counts 23 pairs of HEAD in that tree. All 5 are pairs of HEAD whose names do not change here:
  - 0x005E9760 against 0x005E5F30, and 0x00618BE0 against 0x006096E0: the other row, which is not in the kit, has and uses a copy of `map::operator[]` with other bytes.
  - 0x00627400 against 0x00627BE0 and 0x00628000: these two landed rows, which are not in the kit, define `ConstructExpressionCategoryList` themselves, as ordinary functions.
  - 0x006604EB against 0x006C1E70: the unused copy of `list::push_back` (73 bytes, the home has 26) in 0x006C1E70, with the bytes of HEAD. Size mode at the end of the file gives the copy its 26 bytes, but the row itself 20 bytes for 82.
- **Tests:** 77 of 77 pass (logs/pretest.txt). 64 link the row's own object, and none of them links without it. The test of 0x0077D5B0 is the landed one, which ran on the object already (60,000 cases against its own model); it has three more checks: the table of every pointer that ends, the blocks of memory, the filled stack. The first draft of this kit had a new test with 12 cases for this row; of the 199 places where an error was put in, it saw 164, the landed test with the three checks sees 187, and among them all 164, so the 12 cases are left out. In the other new tests every call that leaves the function goes to a stand-in that writes name and arguments into a log; blocks of memory and texts have to come out even. Each case runs three times: with five other references on every counted definition, with none, so that the count starts at 1 and the last release has to end the definition, and with one too few, so that the release of a copy has to end it. The stack below the call holds 0x5A, in the second run 0xA5. In 11 rows the calls of `new` find no memory once at 62 places of the code.
- **Errors put into the machine code:** 3415 in the 67 rows with new tests, one at a time, in the own function; the tests notice 3071. In 16 rows they notice all. What was changed: every store (`mov`, `and`, `or`, `add`, `sub`, `inc`, `dec` and the floating-point ones; not `push`, not the string copies) and every call through the first two places of a class table was replaced by NOPs; of the conditional jumps (turned round), the numbers and the offsets of members (one bit each) up to 15 of a kind in each row, spread evenly (logs/tests_controls.txt). In 0x0077D5B0 all of them.
- **The 344 errors that no test notices** stand place by place, with the reason why the place cannot matter, in logs/tests_unnoticed.tsv:
  - 175: the value is written again before it is read, or never read
  - 145: the wrong value or the missing instruction gives the same result
  - 24: no run can come to this instruction, or none comes back from it

## 4. Not checked

- The errors of section 3 were put into the trial objects before the build, not into the built ones.
- The jumps, numbers and offsets beyond the 15 of a kind in each row; `push` and the string copies.

## Landing
- Queue subject: `land: the inventory, village and interface rows of C_NCURE_6 get shared classes, real names and equal copies`
- Body: `77 rows. 161 used copies that differed from Fable.exe are gone, one stays. 264 local classes go. No own function changes a byte.`
