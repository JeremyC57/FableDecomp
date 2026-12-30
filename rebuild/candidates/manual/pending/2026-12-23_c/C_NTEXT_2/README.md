# C_NTEXT_2: 94 functions of the inventory, the input screens and their lists have retail's names

Account C kit (second builder machine). 94 changed rows, 24 shared headers (one of them new), no new row. Built with `respell_batch.py prep / build` at 76e5c3fcfb, gated at a03f0d7ce1.

**On top: what needs reading**

- **0x00706640 is not in this kit.** The order had it (`CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers`, the parameter becomes an enum); C_NR402_1 takes the row and its test.
- **Nine rows of the order's 104 need no edit:** 0x0067F220, 0x0067EF00, 0x0075BB00, 0x0075C040, 0x009D3A20, 0x009D4010, 0x00A90D60, 0x00A97F70 and 0x00A985A0.
- **0x006D5AF0, `IsFacingCorrectDirectionForMovementToPos`, stands in an unnamed namespace.** Its name holds a hash of the path of the source, so the hash in an object of the kit differs from that of the name table. The raw search of the PDBs finds the name with another hash (`?A0x35f42d16`).
- **0x006BAA40 is `CPersistTraits<CFaction>::CPersistTraits()`,** not the made-up `CStringOwner_006baa40`. FableWin.pdb and Ego_d.pdb have the function (0x02446F00 in FableWin), and its debug body calls `CFaction::CFaction` and nothing else. Nothing in Fable.exe calls the retail function, so its place decides: it is the next function behind `CPersistTraits<CFaction>::TransferBinaryIn` 0x006BA8B0. The landed row 0x006DC1B0 was named in the same way. Looked at for a better claim: the five other callers of `CFaction::CFaction` 0x006BA420 (0x006BAB80, 0x006BABD0, 0x006BACE0, 0x006BAD20, 0x006BAED0); all have PDB names of their own and longer bodies.
- **0x00AE6C70 belongs to `vector<CParticleConstraintDebugLine>`,** not to the made-up `CUnprovenRecord_00ae6c70`. Its only caller is the `push_back` 0x00AE7290, which nothing calls, so the element comes from the unit. `lib_particle_simulation.obj` of FableWin.pdb fills three vectors of 12-byte elements with `push_back`. `CParticleScriptParser::COutputIndex` and `C3DClothTriangle` are filled only by `CParticleScriptParser::Parse`, and Fable.exe has no parser: its texts "Unknown command: ", "invscale" and "EndRepeat" are missing. `CParticleConstraintDebugLine` (two indices and a float in Ego_r.pdb) is filled by `CParticleProgram::GetDebugLines`; that is 0x00AE2550 in Fable.exe, which writes two indices and a float per entry with the same growth code expanded. The name has a descriptive line all the same, because no PDB has this STLport member. The class stands in a new header, `engine/CParticleConstraintDebugLine.h`.
- **0x00AE4EA0 and 0x00AE4EE0 join for this:** they are `std::__uninitialized_copy` and `std::__uninitialized_fill_n` of the same element, and 0x00AE6C70 is their only caller. 0x00AE4EA0 landed with C_NR408_1 under the stand-in element `CUnprovenRecord_00ae6c70` of its caller; caller and home change together. 0x00AE4EE0 was `UninitFillN_00ae4ee0` with a structure of its own. All three are explicit instantiations from the shared STLport header.
- **Eight rows get the flag `/Gr`** (`CATALOG_EDITS.tsv`): 0x005FA0C3, 0x005FA0D5, 0x00672210, 0x0071FDF0, 0x00720C00, 0x00AE4EA0, 0x00AE4EE0 and 0x00AE6C70. Without it the functions of the shared STLport headers that they call or are themselves are `__cdecl`; Fable.exe passes their first two arguments in registers. 0x00727C20 has the flag for the same reason at HEAD.
- **Eight rows read a pointer that nobody has set when a component is missing,** as Fable.exe does: 0x006D5AF0, 0x0077D190, 0x007CC4D0, 0x007E62D0, 0x007F8E20, 0x00845850, 0x00857B70 and 0x008BA970. The result of `GetTC` or `PeekTC` is not asked. Where the compiler has put a known word there, the tests check it.
- **Account A: 0x0058148D, 0x00612980 and 0x00689370 turn from strong to pick-any** (`HOME_CHANGE.tsv`); the three stand on the MAY list of `home_change.py`. 0x00612980 is the copy constructor of `CTCInventoryMap::CUIMiniMapMarker`, which the compiler writes itself: FableWin.pdb gives it no lines. It is a thin row of its one caller 0x00618860 now (`OPTION_S.tsv`). The two others are inline functions in retail: FableWin.pdb has `CTCHaste::UnsetActionSpeedMultiplier` on line 17 of `tc_haste.hpp` and `floor(float)` on line 520 of `math.h`. The rows 0x0079D2D0, 0x0068B2E0, 0x0068B7C0 and 0x00691130 hold copies of them now, because they use the shared headers; beside a strong home gate step 6b stops at such a copy. These two homes join the kit for this.
- **0x005BBA28 and 0x005BC29E join too.** 0x005BBA28 is the scalar deleting destructor of `vector<pair<long, long> >`, which 0x005BBDCC calls; at HEAD both use the made-up class `CUnprovenRecord_005bbdcc`. 0x005BC29E is the caller of 0x005BC277; its own copy of that destructor had other bytes.
- **Seven rows of the order stay as they are at HEAD,** because landed rows hold copies of the same functions with other bytes, and step 6b stops there (measured on 4c8d6bf941, before C_NCURE_17 and C_NCURE_8 landed; 0x006B6560 again on e63c4b20fd: 3 clashes). The rows, with the kit that has them: 0x005B1A43 (0x005AECC0; 0x005AF64E, C_NCURE_17), 0x005B1A8D (0x0059D1B1, C_NCURE_1; 0x005A3734 and 0x005A8175, C_NCURE_5; 0x005AF64E, C_NCURE_17), 0x005CC6C0 (0x005D8978, C_NCURE_6), 0x006B6560 (0x006B5B80, 0x006B6590 and 0x006B6B30, C_NCURE_19), 0x006F25A0 (0x006EAB00, C_NCURE_7), 0x00748AF0 (0x00749280, C_NMIX_5) and 0x00BDB8E0 (0x00BDBB70 and its thin row 0x00BDBF20, in no kit). Their finished texts and tests wait for those cures.
- **0x0094C900 joins, name only.** It is the last landed caller that had 0x006AEB60 under another signature, `IsRegionFollower(CThing*)`; now it is `IsRegionFollower(const CThing*) const`, as in Ego_r.pdb and FableWin.pdb. Nothing else in its text changes: its eleven own classes stay, though shared headers have the same names, and it keeps its test.
- **Two landed callers outside the kit still use the old name of a home that gets its real name here** (`RESIDUAL_OK.tsv`): 0x006B6560 calls 0x006B6180 as `CThemeChannel::operator=` and has to wait for the cure of its copies (C_NCURE_19); 0x0070D390 calls 0x0070D030 with the made-up `CAnimSetUpdateInfo` and is a row of C_NHARD_2. Until then these two calls would not link.
- **Two copies outside the kit differ from their home, as at HEAD; nothing in their object uses them** (`DIFFCOPY_OK.txt`): the deleting destructor of `pair<CMeshInfo, CEngineTextureMorphSet>` in 0x00707B10, 33 bytes (home 0x005BC277, 31), and `floor(float)` in 0x00C8CB70, 20 bytes (home 0x00689370, 19). The kit does not touch these rows. They show up now because the homes get their real name or become pick-any. 0x00707B10 is a row of C_NCURE_6. In 0x00C8CB70, `ov_bitrate` of libvorbis, Fable.exe calls the imported `floor` directly, so the copy written for the same source does so too.
- **Tests: 93 rows have new tests that link their own object.** 0x0094C900 keeps its landed test, a model that neither links nor includes the source (`MODEL_TESTS.tsv`); an own-object test is open work.
- **Names that stand in no PDB,** by a raw search of the three files for the exact symbols (`logs/pdbraw.tsv`): 26. 22 are instances of STLport 4.6 templates; the others are `CVectorMap::UpperBound` 0x0073D250, `GetBlockValue` 0x006B1580, `GetBlockHeight` 0x006B15C0 and `CCombatManager::HasSequenceAgainstAttacked` 0x006EB9F0. Each has its line in `descriptive_names.tsv`.
- **Three things in the shared headers are not proven by a PDB:** the descriptive names `CWorldMap::GetSoundThemesDisabled` (the byte that the two functions of `CMyAtmosMap` test) and `CCombatManager::HasSequenceAgainstAttacked`, and the inferred `friend class CTCInventoryItem` in `NInventory::CTCInventoryBase`: 0x005D8E20 calls a protected function of that class.
- **Clean portable C++.** No assembler, no `volatile`.
- **Used copies that differ from their home:** 0 new. No new unused copy differs either (`logs/chkall.log`).

## 1. What changes, and why

**Problem.** The functions stood under stand-in names or in a class of the wrong name: `C005fa900::M`, `FableCons_62f6d0`, `CCategory_Retail`, `CViewport::ClearHandle`. A link would not have joined callers and functions. The texts brought 432 classes, structures and enums of their own.

**Change.** Every function has the name of the PDBs, or the name of the STLport template that it is. Among others:

| Row | Old name | Name now |
|---|---|---|
| 0x005BC58B | `C005bc58b::M` | `NInventory::CTCInventoryBase::UpdateLayout` |
| 0x005FA900 | `C005fa900::M` | `CTCInventoryMap::DropQuest` |
| 0x0062F6D0 | `FableCons_62f6d0` | `std::_Construct` of `CCountedPointer<CCombatActionBase::CStrikeEvent>` |
| 0x006409A0 | `CClass_006409a0::FreeSelf_006409a0` | `CCountedPointer<CTCLight::CLightInfo>::DeleteData` |
| 0x00643E9A | `CClass_00643e9a::GetTarget_00643e9a` | `NPlayerGui::CDrawMiniMap::UpdateMarkers` |
| 0x00646D90 | `CMultiStatBar::GetCurrentChange` | `NPlayerGui::CMultiStatBar::GetCurrentType` |
| 0x00669390 | `CViewport::ClearHandle` | `CTCEmoteIcon::ClearPrimitives` |
| 0x006A73F0 | `Cons_val_pair_morph_b` | `CThingFilter_IsIncapacitated::operator()` |
| 0x006DD740 | `C006dd740::M` | `CTCTrophy::OnShowTrophyFinishAction` |
| 0x0072A840 | `C0072a840::M` | `CTCSpecialAbilities::AddHarvestedSoul` |
| 0x0072DD10 | `Clear` | `CTCInventoryMagic::OnItemSelected` |

No function changes a byte.

**Local classes.** The 94 texts at HEAD define 432 classes, structures and enums of their own; 328 of them have the name of one in a shared header. Now they define thirteen (`logs/ld_head.txt`, `logs/ld_src.txt`): the eleven of 0x0094C900, where only a name changes, and two that no shared header has:

| Class | Row | Why it stays |
|---|---|---|
| `STrainableEntry` | 0x0056E674 | the entries of the table 0x0137C960: ability, category, button; no PDB names them. The landed twin 0x0056E632 has a struct of the same name with a `long` first, because its table holds statistics |
| `CIsCombatAnimAppropriateFollowingCombo` | 0x00738F90 | the predicate of the PDBs; its other user 0x00733950 has a local class too, as at HEAD |

**Headers.** `engine/CParticleConstraintDebugLine.h` is new: two indices and a float, as in Ego_r.pdb, with a check of the size 0x0C; only the three rows include it. The 23 others only gain switches that are off by default: declarations that the PDBs have, getters that Fable.exe expands, the enumerators of the oracle game, one enumerator of `EGameEventType`, and `CSpecialAbilitiesMultiArrowDef` on its real base. With the switches off the text is the same as before for all 5,516 landed rows that read one of them (`logs/readers.log`).

## 2. Evidence

- All 94 rows are equal to Fable.exe (`logs/retail.tsv`).
- Checks before the gate, with the kit applied at 76e5c3fcfb: pre-check PASS; step 4: 94 of 94 rows; step 4c: 577 references, 0 BAD; step 4d: 94 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 94 rows, 0 not PASS. Each test but that of 0x0094C900 links the object of its row. In the linked programs 785 places of the rows' own functions were changed one at a time: field offsets of one and of four bytes, constants, conditions (at most six of these three kinds in a row, spread over the function; offsets from `esp` and `ebp` are left out), every number of `test` and `and`, and every store to memory taken out once; 768 are noticed, at least one in each of the 93 rows. Ten rows have no such place: 0x005BC58B, 0x00616870, 0x006409A0, 0x00643EB1, 0x00689370, 0x006A73F0, 0x006BAA40, 0x006DD740, 0x007283F0 and 0x0072A840. There the first byte becomes `int3`, and what else the function has is changed too: the target of the call or jump, the offset of an argument, the number of `ret`. 0x005BC58B, 0x00643EB1 and 0x0072A840 are a bare `ret`; for them the `int3` is all there is, and it only shows that the test runs the row's function. The bytes of 0x005BC58B, 0x00616870, 0x00643EB1, 0x006DD740, 0x007283F0 and 0x0072A840 stand in the linked program more than once; only the row's own place was changed.
- Class tables, gate step 6: 94 OK.
- Strong to pick-any: 0x0058148D, 0x0059330E, 0x005FA0C3, 0x005FA0D5, 0x00612980, 0x00616870, 0x0062F6D0, 0x006409A0, 0x00672210, 0x00689370, 0x0069C380, 0x006BAA40, 0x00720C00 and 0x00AE4EE0. All but the three named on top are templates or members of class templates, which the compiler makes only as pick-any.

## 3. Not checked, and open work

- **17 of the 785 deliberate errors are not noticed** (`logs/ctl.log`; the reason of each place in `logs/controls.txt`): 0x00581D4E+0E, 0x005BCCF1+08 and 0x006E5690+0C change a first count that is only asked for "none"; 0x0059330E+01, 0x0059332F+00 and 0x006C91E0+04 ask `malloc` for more bytes; 0x005BF24A+19, 0x006D3A30+33, 0x0068B2E0+1EA, 0x0068B7C0+1A7, 0x006B6180+0B, 0x007CC4D0+146 take out a store that nothing reads or that another one repeats; 0x00669390+2A and +31 are two stores of the same 0; 0x005CC862+74, +99 and +BE matter only for a value that is no number, which the next test sorts out.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

engine/CTCHeroOnlineScoreboard.h stands on the text that C_NCURE_18 (fb3917130b) landed while this kit was built: exactly the four lines of `FABLE_RETAIL_CTCHEROONLINESCOREBOARD_ORACLE_SCORE` are added to it. No source of this kit turns the switch of C_NCURE_18 on, and no landed row turns this one on.

## Landing
- Queue subject: `land: 94 functions of the inventory, the input screens and their lists have retail's names (C_NTEXT_2)`
- Body: `The functions stood under stand-in names or under a wrong class. They take the names of the PDBs or of the STLport templates that they are. 94 rows and 24 headers change; one header is new, the others only gain switches that are off by default. No function changes a byte.`
