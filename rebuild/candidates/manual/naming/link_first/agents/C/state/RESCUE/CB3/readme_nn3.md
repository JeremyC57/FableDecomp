# C_NONAME_3: destructors and deleting destructors of 12 classes under their PDB names

Account C kit (builder CB3). 33 rows and 3 shared headers; no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**1. The homes 0x004D97CE 0x00710900 0x008FDDAA 0x008FE880 0x009825C0 go from strong to pick-any** (`HOME_CHANGE.tsv`). The original compiler wrote these five destructors, and a function that the compiler writes is a pick-any function. The four conditions of `EXTRA_RULES.md` (2026-12-19) hold for each of them:

- The type records of Ego_r.pdb and of FableWin.pdb both flag the destructor as compiler-generated (attribute 107).
- The bytes in Fable.exe store no class table of the class itself, only those of its bases. A destructor written by hand stores its own first.
- The implicit form gives the bytes and the calls of Fable.exe.
- The name is a PDB name: both PDBs for 0x004D97CE and 0x008FE880; FableWin.pdb only (one PDB) for 0x00710900, 0x008FDDAA and 0x009825C0.

**2. 0x00A87140 stays a strong function.** Both PDBs flag `~CPhysicsFacesSegmentLeaf` as written by hand, and it stores its own class table. The row has `__declspec(noinline)`, for a measured reason: without it the row's object also holds a copy of the deleting destructor 0x00A87120 with this destructor expanded in it, 45 bytes against 30 in Fable.exe, where 0x00A87120 calls 0x00A87140. The function itself keeps its bytes either way.

**3. The kind of two other homes does not change.** 0x0071EE70 is pick-any at HEAD and after the kit (an explicit template instantiation). 0x00811BE0 is strong at HEAD and after the kit (`~CEventHitBase`, written by hand in both PDBs).

**4. Rows outside the kit that include an edited row.** 0x008FD288 includes 0x008FE862, so its object is compiled from changed text. JOINED

**5. Five rows are here because other rows of the kit need them: 0x00A3BF10, 0x0070CAD0, 0x0070CC70, 0x00727580, 0x004D975C.**

- 0x00A3BF10 (`C3DAnimationBlendState::CreateInterpolate`) writes the class table of `C3DAnimationTransitionState`, and its copy of the deleting destructor 0x007108E0 had the destructor expanded (47 bytes). Fable.exe calls it (30 bytes). Cure: the existing switch that declares 0x00710900. The copy equals Fable.exe now, and nothing else in the object changes.
- 0x0070CAD0 and 0x0070CC70 called the constructor 0x00A3BE70 by the name that this kit takes away. They had their own pointer and state classes and are on `engine/CAnimSet.h` now, with its existing switches. Their own names were wrong too: 0x0070CAD0 is `?GetStartMeshAnim@CAnimSet@@QBE?AV?$CIVCountedPointer@VC3DAnimationStateBase@@@@XZ` (was GetLastMeshAnim), 0x0070CC70 is `?GetEndMeshAnim@CAnimSet@@...` with the same type (was GetStartMeshAnim). Ego_r.pdb and FableWin.pdb both have the pair, Start before End, as the two addresses stand here; 0x0070CAD0 reads +0x20 (`LastPercentageComplete`) and the previous alpha, 0x0070CC70 reads +0x1C (`CurrentPercentageComplete`) and the current alpha. So the name GetStartMeshAnim moves from 0x0070CC70 to 0x0070CAD0. The old name of 0x0070CAD0 was a made-up one, and its line leaves `descriptive_names.tsv`. Fable.exe has no direct call of either.
- 0x00727580 (the constructor of `CTCSimpleAppearanceMorph`), included by 0x007276D0, had its own classes for the base class. Its class table had one slot, and its copy of 0x007276D0 differed. It is on `engine/CTCBase.h`, `engine/CTCAppearanceMorphBase.h` and `engine/CCountedPointer.h` now, with the functions that the class overrides in table order: `OnCreate`, `GetClassTypeName`, `GetMeshTextureMorphs`. Every slot of the table is right.
- 0x004D975C (the constructor of `CTCAvoidRegionExit`), included by 0x004D97B2 and 0x004D97CE, gets one closing `#pragma optimize("", on)`. Template functions are compiled with the setting that stands at the end of the file, and the copy of the deleting destructor 0x004A9710 of `CIntelligentPointer<CThing>` has the speed form in Fable.exe. It is equal now.

## 1. What changes, and why

**Problem.** The 12 deleting destructors stand in the class tables of their classes, but they were landed as functions with made-up names. The destructors that they call had made-up names too, several of them of another class (0x00710900 was `~CHitLocation`). A link needs the real names, because the class tables name them.

**Change.** Each class takes its PDB names, and where the constructor's object holds the function already, the row includes the constructor's source and has no code of its own.

**12 deleting destructors, now thin rows of the constructor.** The column "`??_E` in" names the PDBs that have the vector form of the same function; Fable.exe has one function for both. The function is slot 0 of the class table, except 0x00A87120: slot 3, because the destructor is not the first virtual function of that class.

| Row | Name at HEAD | Name now | PDB | `??_E` in | Class table | Row it includes | Bytes |
|---|---|---|---|---|---|---|---|
| 0x004D97B2 | `?CTCAvoidRegionExit_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCAvoidRegionExit@@UAEPAXI@Z` | FableWin | Ego_r | 0x0123EFAC | 0x004D975C | 28 |
| 0x00900384 | `?CAIStateGroup_TrollBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_TrollBase@@UAEPAXI@Z` | FableWin | Ego_d | 0x0128C008 | 0x0090035D | 28 |
| 0x00901DA9 | `?CAIStateGroup_ApprenticeHero_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ApprenticeHero@@UAEPAXI@Z` | Ego_r | FableWin | 0x0128AEC4 | 0x008FE862 | 28 |
| 0x009003B6 | `?CAIStateGroup_EarthTroll_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_EarthTroll@@UAEPAXI@Z` | Ego_d | FableWin | 0x0128C044 | 0x009003A0 | 28 |
| 0x00902604 | `?CAIStateGroup_RockTroll_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_RockTroll@@UAEPAXI@Z` | Ego_d | FableWin | 0x0128D0A0 | 0x009025EE | 28 |
| 0x00901DE9 | `?CAIStateGroup_SkillPractice_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SkillPractice@@UAEPAXI@Z` | Ego_d | FableWin | 0x0128AF1C | 0x008FE8A6 | 28 |
| 0x007108E0 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` | `??_GC3DAnimationTransitionState@@UAEPAXI@Z` | Ego_r | FableWin | 0x01265144 | 0x00A3BE70 | 30 |
| 0x007276D0 | `?CTCSimpleAppearanceMorph_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCSimpleAppearanceMorph@@UAEPAXI@Z` | FableWin | Ego_r | 0x012664A4 | 0x00727580 | 40 |
| 0x00812320 | `?CEventHitBySpecialAbility_scalar_deleting_destructor@@YIPAXPAUCEventHitBySpecialAbility@@HI@Z` | `??_GCEventHitBySpecialAbility@NEntityEvents@@UAEPAXI@Z` | Ego_d | FableWin | 0x012723F0 | 0x00811830 | 30 |
| 0x0083B0F0 | `?ScalarDeletingDestructor@CEventHitBy@@QAEPAXI@Z` | `??_GCEventHitBy@NEntityEvents@@UAEPAXI@Z` | Ego_r, FableWin | Ego_d | 0x01272FA8 | 0x0083AF30 | 30 |
| 0x009825A0 | `?CEventVillagerInteraction_scalar_deleting_destructor@@YIPAXPAUCEventVillagerInteraction@@HI@Z` | `??_GCEventVillagerInteraction@NEntityEvents@@UAEPAXI@Z` | Ego_r, FableWin | Ego_d | 0x012995A8 | 0x00982320 | 30 |
| 0x00A87120 | `?CPhysicsFacesSegmentLeaf_scalar_deleting_destructor@@YIPAXPAUCPhysicsFacesSegmentLeaf@@HI@Z` | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | FableWin | Ego_r | 0x0129DEA4 | 0x00A85FF0 | 30 |

**4 destructors that the compiler writes, now thin rows of the constructor.**

| Row | Name at HEAD | Name now | PDB | Row it includes | Bytes |
|---|---|---|---|---|---|
| 0x004D97CE | `??1CAggregate_004d97ce@@QAE@XZ` | `??1CTCAvoidRegionExit@@UAE@XZ` | Ego_r, FableWin | 0x004D975C | 27 |
| 0x008FDDAA | `@FableDestVal_008fddaa@4` | `??1CAIStateGroup_TrollBase@@UAE@XZ` | FableWin | 0x0090035D | 19 |
| 0x008FE880 | `@FableDestVal_008fe880@4` | `??1CAIStateGroup_ApprenticeHero@@UAE@XZ` | Ego_r, FableWin | 0x008FE862 | 19 |
| 0x009825C0 | `??1CEvent_009825c0@@QAE@XZ` | `??1CEventVillagerInteraction@NEntityEvents@@UAE@XZ` | FableWin | 0x00982320 | 43 |

**6 rows with their own code:**

- 0x00710900 `??1C3DAnimationTransitionState@@UAE@XZ` (was `??1CHitLocation@@QAE@XZ`): on `engine/C3DAnimationTransitionState.h` with its existing switch. The destructor is implicit now. It has the same bytes as before, and the deleting destructor 0x007108E0 of the class calls it.
- 0x0071EE70 `??1?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAE@XZ` (was the same template over an unproven class). Proof: FableWin.pdb has the name, and Ego_r.pdb's member record of `CTCSimpleAppearanceMorph` has this type at +0x0C. The only caller, 0x007276D0, passes exactly `this` + 0x0C (0x007276D3).
- 0x00811BE0 `??1CEventHitBase@NEntityEvents@@UAE@XZ` (was the same without `virtual`): on `engine/NEntityEvents_CEventHitBase.h`.
- 0x0083AF30 `??0CEventHitBy@NEntityEvents@@QAE@ABVCHitParameters@@@Z` (was outside the namespace and took a pointer): on `engine/NEntityEvents_CEventHitBy.h`. Its class table is 0x01272FA8.
- 0x00A3BE70, the constructor of `C3DAnimationTransitionState`: its two parameters are `const CIVCountedPointer<C3DAnimationStateBase>&` in both PDBs; the row had a class of its own for them.
- 0x00A87140 `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` (was `CPhysicsFacesSegmentLeaf_Retail`, public): on `engine/CPhysicsFacesSegmentLeaf.h`; protected and virtual in the PDB.

**1 constructor takes its PDB name.** 0x00982320 is `??0CEventVillagerInteraction@NEntityEvents@@QAE@PAVCThingAICreature@@ABV?$CDefPointer@$$CBVCVillagerInteractionsDef@@@@J@Z` (FableWin.pdb, one PDB). It had its own classes with made-up parameter types and is on `engine/NEntityEvents_CEventVillagerInteraction.h` now, whose constructor stands in the class. Its object holds the deleting destructor 0x009825A0 and the destructor 0x009825C0, which include it. Three settings, each measured:

- `#pragma auto_inline(off)` stands around that header, because the deleting destructor calls the destructor in Fable.exe. With automatic inlining VC7.1 expands it (63 bytes against 30).
- `engine/NEntityEvents_CEventHitBase.h` stands in a region compiled for size, because the deleting destructor 0x0057A502 of `CEventBase` ends in `pop ecx` in Fable.exe.
- The file ends with the size setting, which template members take: the copy of the deleting destructor 0x004D6931 of `CIntelligentPointer<CThingAICreature>` has the size form in Fable.exe.

0x00981410, whose object holds copies of both destructors too, is not the included row: it also holds two pointer copies of which one has the size form and one the speed form in Fable.exe, and one file cannot give both.

**7 constructor rows change only so that their object emits the right functions.** Own name, bytes and calls stay.

- 0x00727580 and 0x004D975C: see point 5 at the top.
- 0x008FE862, 0x008FE8A6, 0x0090035D, 0x009003A0, 0x009025EE, the constructors of five AI state classes:
  - `#pragma optimize("s", on)`, because the deleting destructors of these classes have the size-optimised form in Fable.exe (28 bytes; the speed form has 30).
  - The existing switch `FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS` of `engine/CAIStateGroupBase.h`, and in each class the virtual functions that it overrides, as the PDBs declare them. The rows that include these constructors would otherwise take over class tables with one slot. Now every slot is right.
  - 0x008FE8A6, 0x009003A0 and 0x009025EE also declare the base class's destructor, which their deleting destructor calls.
  - 0x0090035D emits its constructor through a direct call and not through `new`, because `CAIStateGroup_TrollBase` is abstract (slot 12 is the pure call in its table).

**Helper functions `DestroyOne`** (0x008FE862, 0x0090035D, 0x00710900, 0x00982320) stand in an anonymous namespace. VC7.1 writes an implicit destructor as a function of its own only when something calls it, so the helper has one explicit call. It is scaffolding, not retail, is never called, and says so in its comment.

**Three shared headers get switches, off by default.** With the switch off, every including row compiles the text it had.

| Header | Switch | What it does | Used by |
|---|---|---|---|
| `engine/NEntityEvents_CEventHitBase.h` | `FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_INLINE_DTOR` | gives `~CEventBase` its empty body, which 0x00811BE0 and 0x009825C0 have expanded (class table 0x0124F2C4) | 0x00811BE0, 0x00982320 |
| `engine/NEntityEvents_CEventVillagerInteraction.h` | `FABLE_RETAIL_CEVENTVILLAGERINTERACTION_IMPLICIT_DTOR` | leaves the destructor to the compiler | 0x00982320 |
| `engine/CTCAppearanceMorphBase.h` | `FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CTOR` | the constructor in the class, which 0x00727580 has expanded, and `GetInterfaceType` (slot 21) | 0x00727580 |

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** `LABELS.tsv` and `MANIFEST_RELABEL.tsv`: the names of 0x0070CAD0 and 0x0070CC70. `RENAME.tsv`, `SELF_SYMBOLS.tsv` and the binding lines of the callers: the new names. `CATALOG_EDITS.tsv` (0x00710900, 0x009825C0) and `ORACLE_EDITS.tsv` (0x004D97CE, 0x009825C0): the class in the catalog and in the candidate list, where wrong or made-up classes stood. `DESCRIPTIVE.tsv` removes the lines of 0x00710900 and 0x0070CAD0 from `descriptive_names.tsv`: both have PDB names now.

**Comments.** All 25 renamed rows have a `// Leaf:` comment with the new name; the 16 thin rows also have a `// Name:` line with the PDB.

## 2. Evidence

- **Deleting destructors**: each address is slot 0 of the class table in the table above, slot 3 for 0x00A87120 (`rebuild/manifest/rtti-vtables-full.tsv`, with the class's RTTI name).
- **Destructors**: each is the function that its class's deleting destructor calls first.
- **0x009825C0**: `ghidra_out/fablewin_pdb_names.tsv` line 86310 has the name. The class table 0x012995A8 has the RTTI name `CEventVillagerInteraction`, its slot 0 is 0x009825A0, and that function has the only call, at 0x009825A3.
- **Bytes and calls**: every function of the kit equals Fable.exe at its address, call targets included.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- The kit closes these lines of the list of names without a landed function: 21, in 19 rows. The eight functions that these rows call have the names now: 0x004D97CE, 0x00710900, 0x0071EE70, 0x00811BE0, 0x008FDDAA, 0x008FE880, 0x009825C0, 0x00A87140.

## 4. Not checked, and left out

- Two pairs of the same list are not here: 0x00BCBEA0 with 0x00BCBE80 is in C_TREEFILER_1; 0x00820E20 with 0x008278B0 (`CMap`) comes later. The lines of 0x00BCA770 and 0x00827880 stay open until then.
- The family of `CCombatAbilityBlockDefBase` (0x00453E51 and its deleting destructors) is a kit of its own, C_BLOCKDEF_1.
- 0x00981410 is not edited. Its object, and those of the seven rows that include it, hold copies of 0x009825A0 and 0x00982320 that equal Fable.exe, and copies of 0x0057A502 (`CEventBase`, 30 bytes against 29) and 0x0041CCE4 (`CAnimFilterBase`, 31 against 29) that do not. Those two stand there at HEAD and are open work.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 12 deleting destructors and the destructors they call take their PDB names (C_NONAME_3)`
- Body: `Twelve deleting destructors and the destructors that they call were landed by hand under made-up names, some of another class. The class tables name the real ones. 16 rows include their constructor now, seven more rows take the PDB name and the shared header, eight rows emit the right functions and class tables, and two CAnimSet functions that call a renamed constructor take the shared headers and their own PDB names. The homes 0x004D97CE 0x00710900 0x008FDDAA 0x008FE880 0x009825C0 go from strong to pick-any, because the original compiler wrote them. No function changes a byte.`
