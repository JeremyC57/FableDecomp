# C_NCURE_17: 26 rows hold no wrong copies of shared templates any more

Account C kit (second builder machine). 26 changed rows, no new row, no renamed row; seven shared headers get one switch each, off by default; two rows get the compiler flag `/Gr`. Built with `respell_batch.py prep / build` at 232616bbcf, gated at bf7ddb14c0.

**On top: what needs reading**

- **Tests: 1 row keeps a landed test that does not link the row's object** (`MODEL_TESTS.tsv`): 0x00558E10. Only copies of shared templates change in it; the function, its text and its flags do not. The test compiles and passes; it is open work, not evidence. 23 rows have new tests. 0x006AEBF0 and 0x00859EF0 keep their landed tests, which run the row's own object or source. 0x005B5BE6 had a test on its own object too: its 1,024 combinations stand in the new test, beside nine new cases.
- **Seven shared headers, one switch each, off by default** (`logs/readers.log`: at the base of the build 566 rows read at least one of them, the 26 rows of the kit counted; none gets another text with the switches off; 0x005BC1B0 stands in the log because an assert message holds the folder of its file, and is the same text when the folder is the same, looked at again on 0695e6972a). Five: the declarations `CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifier`, `AddAppearanceModifier` and `RemoveAppearanceModifiersCoveringBodyArea` (one switch, the same text as in C_NENGINE_1), `CTCInventoryClothing::SetThingAsWearingClothingSuit`, `CModeScorpionKingTailPlunge::Spike`, `CTCCreatureHitNotification::StatGetInterfaceType`, and in `CDefClassBase_GetSubDef.h` a pick-any copy of `GetSubDef<CSpecialEffectsDef>` in the mode of its home 0x00669580. Two hold members of templates that the rows wrote out in full before (next point). With the first five 0x005B5BE6, 0x00846100, 0x00846410, 0x00859EF0 and 0x008DA0F0 use the shared classes; their functions stay equal to Fable.exe.
- **Members of shared templates stand once, in the shared headers.** The rows only define the switches:

| Members, homes in Fable.exe | Rows | Header and switch |
|---|---|---|
| base constructor, `clear`, base destructor and `list(allocator)` of `list<CActionParam*>` and `list<long>`: 0x0042AB01, 0x0042AB58, 0x0042AB1C, 0x0042AB73 and others | 0x00549B20, 0x0054B4B0; for `list<long>` also 0x00868E50, 0x00869020 | landed: `stlport/fable_action_params_list.h`, `FABLE_RETAIL_STLP_ACTION_LIST_OWNERS_PASS33` with `FABLE_RETAIL_STLP_ALLOC_PROXY_REBIND` |
| the two base constructors 0x0042AB01 and 0x0042AB58 alone | 0x006096E0 | new in the same header: `FABLE_RETAIL_STLP_ACTION_LIST_BASE_CTOR_SIZE_BODIES` |
| `CCountedPointer<CAction>(CAction*)` 0x0042AA29 | 0x00549B20, 0x0054B4B0, 0x006096E0 | new in `engine/NUISystem_CountedPointerSizeBodies.h`: `FABLE_RETAIL_CCOUNTEDPOINTER_NUISYSTEM_CACTION_ADOPT_SIZE_BODY` |

  With the landed list switch 0x006096E0 has 12,784 bytes and not 12,832, in all seven forms tried (`logs/forms17.log`); so it has the small switch. `engine/CTCInventoryQuests.h` has the constructor 0x0042AA29 too, but its switch also brings members for `CList`, `CText`, `CComponent` and a map.
- **Bodies that still stand in two or more rows** (`logs/twicebody.log`): three lookups and one comparison. `GetSubDef<CAppearanceModifierDef>`, `GetSubDef<CHeroSuitDef>` and `GetDef<CThingObjectDef>` stand in the 12 rows named below. At HEAD they stand in the same rows, but in several texts with the wrong bytes; here each function has one and the same text, and C_GETSUBDEF_4 replaces them. `CBasicString<T>::Compare` stands in 0x0061B610, 0x0061E6D0 and 0x00622A00, as at HEAD, one and the same text.
- **125 places of the error control are open work, not proven:** the arm for an `operator new` that gives no memory, or for a component that is not there. No test runs these arms; every run gives both. `logs/whyNop.tsv` lists them.
- **One used copy that differs from its home stays: 0x00429C53, `~CCountedPointer<CComponent>`, 53 bytes, in 0x00601310.** It stands at HEAD too. Two cures were tried: with the first the function itself differs (6,967 bytes), with the second the copy of 0x004291DE becomes the wrong one. HEAD has 133 used copies that differ in these rows (table in section 1). No new one comes in.
- **No new copy that differs, used or unused** (`logs/copies.tsv`). HEAD has 238 unused copies that differ in these rows, the kit has 34, each with the same bytes and targets as in HEAD's object. For this the files of 0x00846100, 0x00846410, 0x008DA0F0 and 0x0055B040 end in size mode, as the homes of their template copies, and the copies whose homes are speed code come from the landed speed switches of the shared headers.
- **0x0053E4E0 and 0x0053E880 are not in this kit.** The natural text of 0x0053E4E0 is equal, but it changes which copies are right; one used copy that is right at HEAD would become wrong. The rows stay at HEAD and stand in the list of returned rows.
- **0x00549B20 and 0x0054B4B0 get `/Gr` (fastcall as the default).** With it the copy of `vector<CCountedPointer<CAction> >::_M_insert_overflow` 0x0054A2A0 calls its helpers as Fable.exe does. The functions are equal with and without the flag.
- **12 rows keep strong definitions of a definition lookup, as at HEAD, now with the right text.** `GetSubDef<CAppearanceModifierDef>` 0x0057FF92 in 0x005B4A95, 0x005B4EBA, 0x005B5BE6, 0x00706040, 0x00846100, 0x00846410, 0x00868E50 and 0x00869020; `GetSubDef<CHeroSuitDef>` 0x005935C4 in 0x005B4EBA and 0x005B5BE6; `GetDef<CThingObjectDef>` 0x0042B040 in 0x00846100, 0x00846410, 0x008946E0, 0x00894820, 0x00894950 and 0x008DA0F0. At HEAD these definitions have the wrong bytes. The shared header has the same text as a pick-any copy, but the homes and other landed rows define the functions strongly, so gate step 6b stops a kit that changes only some of them. It is decided that they stay strong here and that C_GETSUBDEF_4 changes all definers at once.
- **0x0060C900 and 0x0060EEB0: one landed switch keeps a call.** `FABLE_RETAIL_TARGET_GETTC_LOOKUP_PASS33` of the shared header `CThing.h` makes the lookup of the quest card call `LowerBound` 0x0040F020, as Fable.exe does. Both rows have an `// Inline-budget:` line for it.
- **New inline controls and compiler modes, all of them** (they stand round code that has its own size or mode in Fable.exe; none is in a header without its switch):
  - `optimize` round the definition lookups 0x0042B040, 0x0057FF92 and 0x005935C4, which have the text and the mode of their own rows: 0x005B4A95, 0x005B4EBA, 0x005B5BE6, 0x00706040, 0x00846100, 0x00846410, 0x00868E50, 0x00869020, 0x008946E0, 0x00894820, 0x00894950 and 0x008DA0F0.
  - `optimize("s", on)` at the end of the file, for the copies of templates whose homes are size code: 0x0055B040, 0x00706040, 0x00846100, 0x00846410 and 0x008DA0F0.
  - `optimize("s", on)` round the include of `NUISystem_CAction.h`, because the constructor 0x0042BE50 is size code: 0x00549B20, 0x0054B4B0 and 0x006096E0; in 0x00549B20 also round `NUISystem_CActionParamSLONG.h` for 0x0047CEBD.
  - `inline_depth(0)` round single calls that Fable.exe makes and VC7.1 would expand: 0x00549B20, 0x0054B4B0, 0x006096E0, 0x0060C900, 0x0060EEB0, 0x0061B610, 0x0061E6D0 and 0x00622A00. The head comment of each file or the line above the region names the call.
  - In the shared headers, behind the new switches: `optimize` in `fable_action_params_list.h` and `NUISystem_CountedPointerSizeBodies.h`, `optimize` and `noinline` in `CDefClassBase_GetSubDef.h`, for bodies in the mode of their homes.
- **One `noinline` is left, in 0x00846410 on its definition of `GetDef<CThingObjectDef>`,** as at HEAD. Fable.exe calls the function in the loop; without the word VC7.1 expands it there (616 bytes instead of 580, `logs/forms17.log`). The `auto_inline` lines of 0x005AF64E, 0x0060C900, 0x0060EEB0, 0x0061B610, 0x0061E6D0, 0x00622A00 and 0x00846100 and the two `noinline` of 0x00869020 are gone: the objects are the same without them.
- **0x0060EEB0 writes four products as `misc_def->X * GetUIScale().X`,** the definition first. The other order gives other bytes. Nothing but the bytes speaks for this order.
- **12 calls have a name that is not the one under which their home is landed, all as at HEAD:** the kit changes no name of a call. 0x005AF64E to 0x005B1A43 and 0x005B1A8D, 0x006096E0 to 0x00615820, 0x0060C900 and 0x0060EEB0 to 0x0051D200, 0x00859EF0 to 0x0072A4A0, 0x0085AB00 and 0x0085B0D0, 0x00869020 to 0x008686E0, 0x008687A0 and 0x00868A80, 0x008DA0F0 to 0x00788388. For the three calls of 0x00869020 only the number of the unnamed namespace differs. The homes are rows outside this kit.
- **0x0061E6D0 makes the delete action in two statements,** `CAction* delete_command = new CAction;` and then the counted pointer, as the landed 0x006224C0. Fable.exe expands the constructor of `CAction` there and calls the one of the pointer. In one statement VC7.1 expands both (12,404 bytes), or calls both inside the `inline_depth(0)` region (12,308); Fable.exe has 12,356 (`logs/forms17.log`).
- **0x005AF64E needs `FABLE_RETAIL_CINTELLIGENTPOINTER`** for the shared class `CThingPlayerCreature`: without it the function has the same 2,992 bytes, but two loads at 0x005B0186 change places (`logs/forms17.log`).
- **Clean portable C++.** No assembler, no `volatile`. The three classes that rows still define themselves stand in no shared header (section 3).

## 1. What changes, and why

**Problem.** The objects of these rows held copies of shared templates and inline functions that differ from the functions in Fable.exe: a wrong copy can win when the program is linked. Many rows also had classes of their own for things that the shared headers have.

**Change.** The rows use the shared headers, with the switches that landed rows already use, so that every copy comes out as its home. 0x0060C900, 0x0060EEB0, 0x0061B610, 0x0061E6D0 and 0x00622A00 hold no copy of the deleter of `CCountedPointer<CComponent>` any more: they only take its address.

| Row | Used copies that differ, HEAD | now | Homes at HEAD |
|---|---|---|---|
| 0x00549B20 | 7 | 0 | 0x0041C88F, 0x0042AA29, 0x0042AB1C, 0x0042AB73 and 3 more |
| 0x0054B4B0 | 7 | 0 | 0x0041C88F, 0x0042AA29, 0x0042AB1C, 0x0042AB73 and 3 more |
| 0x00558E10 | 1 | 0 | 0x0042AA29 |
| 0x0055B040 | 2 | 0 | 0x0041C88F, 0x0042AA29 |
| 0x005AF64E | 12 | 0 | 0x0040F020, 0x004292C0, 0x005B12F4, 0x005B17C6 and 8 more |
| 0x005B4A95 | 2 | 0 | 0x004365B0, 0x0057FF92 |
| 0x005B4EBA | 3 | 0 | 0x00440990, 0x0057FF92, 0x005935C4 |
| 0x005B5BE6 | 2 | 0 | 0x0057FF92, 0x005935C4 |
| 0x00601310 | 5 | 1 | 0x0041C88F, 0x0041C8C5, 0x00429C53, 0x0042AB1C and 1 more |
| 0x006096E0 | 12 | 0 | 0x0041C88F, 0x0041C8C5, 0x0041CCE4, 0x00429A45 and 8 more |
| 0x0060C900 | 11 | 0 | 0x00429C6F, 0x00429CFB, 0x00429E29, 0x0042AB1C and 7 more |
| 0x0060EEB0 | 11 | 0 | 0x00429C6F, 0x00429CFB, 0x00429E29, 0x0042AB1C and 7 more |
| 0x0061B610 | 14 | 0 | 0x00429C15, 0x00429CFB, 0x0042AA29, 0x0042AB1C and 10 more |
| 0x0061E6D0 | 12 | 0 | 0x00429C15, 0x00429CFB, 0x0042AA29, 0x0042AB1C and 8 more |
| 0x00622A00 | 16 | 0 | 0x00429C15, 0x00429CFB, 0x0042AA29, 0x0042AB1C and 12 more |
| 0x00706040 | 1 | 0 | 0x0057FF92 |
| 0x00846100 | 2 | 0 | 0x0042B040, 0x0057FF92 |
| 0x00846410 | 2 | 0 | 0x0042B040, 0x0057FF92 |
| 0x00859EF0 | 3 | 0 | 0x00669CB0, 0x00738A00, 0x0085B0D0 |
| 0x00868E50 | 2 | 0 | 0x0042AB73, 0x0057FF92 |
| 0x00869020 | 2 | 0 | 0x0042AB73, 0x0057FF92 |
| 0x008946E0 | 1 | 0 | 0x0042B040 |
| 0x00894820 | 1 | 0 | 0x0042B040 |
| 0x00894950 | 1 | 0 | 0x0042B040 |
| 0x008DA0F0 | 1 | 0 | 0x0042B040 |

0x006AEBF0 had no such copy; it is here for its shared classes and the name of the flag.

- **Shared classes in place of local ones:** 0x005AF64E (`CThingPlayerCreature`), 0x005B5BE6 (`CTCInventoryClothing` with its bases), 0x00859EF0 (`CTCCreatureHitNotification`), 0x006AEBF0 (`CRegionDef::PreventHeroWeaponUse` at +0x70, `CThingAICreature`, `CRegion`, `CWorldMap`, `CTCRegionFollower`), 0x00706040, 0x00846100, 0x00846410, 0x008946E0, 0x00894820, 0x00894950 and 0x008DA0F0.
- **0x008946E0:** HEAD has a made-up "attachment" of the thing. It is the physics component: `ResetRHSet(GetRHSet())` of `CTCPhysicsBase`.
- **0x008DA0F0:** the record that HEAD fills by hand is a default `CThingAICreatureInit`. The trap is `CTCTrapBase`, the dust `CTCDParticleEmitter`.
- **0x00846100 and 0x00846410:** the piece of clothing falls at `C3DVector(velocity.X, velocity.Y, 0)` from the head of the creature.
- **0x0060C900 and 0x0060EEB0** hold the text of `CTCInventoryMap::CreateMapMarkers` 0x005FF190, which they call. It is the landed text of that row with seven `inline_depth(0)` regions more, one for each `Reset` call that Fable.exe makes; its copy has the bytes of 0x005FF190.
- The `// Leaf:` lines of 0x00846100 and 0x00868E50 now hold the whole symbol.
- No function changes a byte.

## 2. Evidence

- **All 26 functions are equal to Fable.exe**, compared with Fable.exe alone: all bytes, the target of every relocation, strings, exception tables and unwind blocks (`logs/retail.tsv`, on the objects of the build). A second program compares own bytes and targets on the same objects (`logs/exe.txt`): 26 equal. 0x005AF64E, 0x00859EF0, 0x00868E50 and 0x00869020 use functions or data of an unnamed namespace, whose number in the name follows from the folder of the compile; for them it reads 12 names with the numbers of these objects from a small table (`logs/names_here.tsv`), every one checked to be the name that the same address has at HEAD but for the number.
- Names: no own name of a row changes, no new name comes in. All 26 own names stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, and the 2,726 named call targets and addresses of the functions have the names of the tables (`logs/names17.log`).
- Checks before the gate, with the kit applied at 232616bbcf: pre-check PASS; step 4: 26 of 26 rows; step 4c: 3,388 references, 0 BAD, 12 calls whose name is not that of the home (listed at the top); step 4d: 26 rows, 0 differ; step 6b: exit code 0, 0 clashes, 31 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Step 3d (names that no row has any more) does not apply: the kit changes no table line, so the pre-check leaves the step out and prints `STOP step 3d: the tables of the kit are not applied`.
- Behaviour tests, `logs/kit_tests.log`: 26 rows, 0 not PASS. **How the 23 new tests work:** every call that leaves the function goes to a stand-in, which writes the name and the arguments into a log, and writes into watched objects stand in the log too; the log has to be the expected one. Every case runs twice: with other holders of the definitions, and without, so that the function's own handle is the last one and the call that destroys the definition has to come. Before each call the stack is full of 0x5A, in the second run of 0xC1. In the maps of components both neighbours of every searched kind lead to a wrong component. Text, memory and references have to be given back exactly once. The expected logs were taken from runs of the rows' objects and read against the source. 20 of the tests link the row's object, and none of these links without it. 0x005AF64E, 0x00868E50 and 0x00869020 work with an unnamed namespace, whose symbols change with the path; their tests include the source, as the landed test of 0x00859EF0 does.
- `logs/ctl17.log`: 85 deliberate errors in the source, 85 caught (one wrong place at a time in the row's text, compiled with the row's flags).
- `logs/nopctl.log`: errors in the machine code of the 23 functions, one place at a time: every store to memory and every call of a last release taken out, the number of every `test` and `and` shifted by one bit. 3,290 places, 2,467 noticed. Of the 275 last-release calls 203 are noticed; the other 72 are never the last release (another handle holds the object longer) or belong to a handle that is empty there. For each place that is not noticed `logs/whyNop.tsv` has the instruction, the line of the source and the reason.
- Class tables, gate step 6: 26 OK.

## 3. Not checked, and open work

- **Local classes that stay:** three, and no shared header defines them (`logs/localdefs.log`): `CCreatureAction_WearGameObject` (0x00846100) and `CCreatureAction_Undress` (0x00846410), both with their names in the PDB files, and `CThingFilter_IsValidCombatSpline` (0x00859EF0), which belongs to the unnamed namespace of the file.
- Copies that differ and are used by nothing: 238 at HEAD, 34 now, in seven rows, with HEAD's bytes.

## Landing

- Queue subject: land: 26 interface, inventory and combat rows hold the right copies of the shared templates
- Body: 26 rows. No own function changes a byte. Used copies of shared templates that differ from Fable.exe: 133 before, 1 now (0x00429C53 in 0x00601310, as before). Seven shared headers get one switch each, off by default.
- For A: this kit lands before C_NHEAD_5. Both add a switch to engine/NCreatureMode_CModeScorpionKingTailPlunge.h; C_NHEAD_5 lays its lines on the landed text of this kit.
