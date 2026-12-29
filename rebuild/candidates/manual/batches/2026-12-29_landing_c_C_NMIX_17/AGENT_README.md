# C_NMIX_17: 62 rows of the sound library, the script base and the village get their real classes and names

Account C kit, made on C's second machine. 62 rows; the sources of 59 change, three (0x00C74420 0x00C74450 0x00C74480) are thin rows whose host 0x00C74360 changes. Nine shared headers get eleven switches, all off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at 58c5de7f02, gated at dbec5e8269.

**On top: what needs reading**

- **0x00E80CD0 and 0x00E80CF0 come from C_NMIX_9,** which leaves them out. With 0x00E81D10 they are the three functions of `CFishCompOrganiser` that `Main` 0x00E801A0 (C_WCURE_16) calls. This kit lands before C_WCURE_16: with its three names 0x00E801A0 of that kit is equal to Fable.exe, targets included; without them the three calls have no home (logs/C_WCURE_16_00e801a0.txt).
- **Three more rows join only for the name they hold:** 0x00D69450, 0x00D6ED40 and 0x00D80E10 define the constructor of their script a second time (homes 0x00D68F00 and 0x00D80C30). They wrote it with the made-up parameters `void*, CGameScriptInterface*`. With the two parameters of the PDBs there would be two single definitions of one name (step 6b, 3 clashes, logs/STRONGDEF_joined_first.txt), so the three rows define it no more: they stand on the shared headers of the two scripts, and their local class models are gone. 0x00D6ED40 needs the class table for its deleting destructor; it gets it through a constructor for scaffolding in the shared header, as the landed row 0x00D83330 does. Each of the three has a new test on its own object.
- **0x0066126B joins as a thin row of 0x0065B598.** It is slot 0 of the class table of `CTCVillage` and stood under a stand-in name, a free function on a class of its own. The object of the destructor holds it with all 28 bytes and both targets of Fable.exe; its name `` CTCVillage::`scalar deleting destructor' `` stands in all three PDBs. It has a new test on its own object. **PK_DEBT.tsv has one line for it:** the object holds an unused copy of `~set<long>` 0x004AC8A0 of 5 bytes, its home has 66; it is the unused copy of 0x0065B598, there at HEAD too, and the builder tool counts it as new only because it compares this row with its own old object. The copy stays open work of 0x0065B598.
- **0x00404A90 and 0x00405350 are staged by hand** (DATA_ADDEND.tsv). At HEAD they name 19 separate variables; now each place names the one object `gIME` 0x013B7CD8 and holds the distance to the member. In the object this number changes, the linked bytes do not. The builder tool cannot prove such a row; the gate's own comparison (step 7d, leafeq.py with these pairs) does, place by place. The 19 old lines of reloc_bindings.tsv go (TABLE_CHANGES.tsv), so 18 addresses lose their only name in the tracker (EXPECTED_MOVES.tsv, moves to `-`): `gIME` has 84 bytes and ends at 0x013B7D2C, all 18 are places inside it (+0x0C to +0x50), none of the names stands in a PDB, and at HEAD only 0x00404A90, 0x00405350 and their tests write them. **Hint for account A:** 18 of these names also stand in rebuild/oracles/data_vas.tsv (lines 5045 to 5062 at the base of this kit: 0x013B7CE4 `DefaultAppearance` and the 17 `_g_FableIme..` names at 0x013B7CE8 to 0x013B7D28, witness 0x00404A90 or 0x00405350). With this kit no source, header or test names them any more, so the 18 lines are dead; the kit does not touch that file.
- **New inline controls,** one line each (every new pragma stands between `#ifdef _MSC_VER` and `#endif`):
  - `optimize("s")` in 0x0095F9A0: round one include, because the copy of `CTCPerceiveThing::IsAwareOfThing` is size code in Fable.exe (0x00643B3B, 25 bytes; 27 without the line).
  - `optimize("y")` at the end of 0x00CD2EB6 and 0x00CD3119: the copy of the loop, written at the end of the file, has no frame pointer in Fable.exe (0x00CD2BF1, 45 bytes, 46 without the line; 0x00CD2C7C, 47 bytes, 48 without it).
  - `forceinline` and `optimize` in engine/CTCVillage.h: only behind the switch of 0x0065B598 and 0x0065C36E, for the two list destructors that are speed code in Fable.exe while the rows are size code.
- **0x00CB9740 leaves the kit:** nothing in it is left to change. 0x00C55270 and its 14 thin rows went with C_NMIX_1.
- **0x00CD27B4 and 0x00CD2C1E leave the kit, open work.** They are the destructor and the deleting destructor of `std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>`. With the real name on 0x00CD27B4, 41 objects of script rows outside the kit hold and use a copy that differs from it (step 6b, logs/STRONGDEF_first.txt). Those rows have to be cured first.
- **Four rows join because step 6b asked for them.** 0x00D6ED60 and 0x00D83350 are the destructors of the two quest scripts: they defined the constructor a second time. 0x0065AD37 and 0x006C1ED0 hold the predicate 0x0065FBE1 as a second single definition; now all three have it inline, pick-any.
- **engine/CTCVillage.h was changed by C_NMIX_11 just before.** This kit lies on that landed text; the blocks do not touch. The file also carries the lines of C_NCURE_8 (switches `FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_TYPED` and `FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_SET_BODY`), a kit that lands before this one and changes the same member; no source of this kit and no landed row turns these two switches on.
- **Names that stand in FableWin.pdb and Ego_d.pdb, but not in Ego_r.pdb** (two builds of one source, so two files and not two witnesses): 0x00CBC580 `std::sort_heap`, 0x00CBD670 `CVectorMap::Insert`, 0x00E80CD0 `AbortActiveConversation`. No name of the kit stands in one PDB only; the three files were searched for the exact symbol of each changed source.
- **DESCRIPTIVE.tsv has 41 lines.** Five functions have the names of the GameCODA SDK 2.10, body compared with the SDK's library (section 1); 17 variables, one of `CCodaEnvironment` and 16 of `CSalCpuInfo`, have the names that the same library gives them (the block number in the name of the local static 0x0143BC80 is another one). Seven functions of the class table 0x012BF1DC belong to `CNullAudioStream`, the descriptive class of libpk/IAudioStream.h; Fable.exe has no RTTI for it. Nine are STLport members or functions with the element type of their callers. Three lines go, because the address has its real name now: 0x00CBD670, 0x0126DEAC, 0x013C5A70.
- **71 addresses are expected to move in the name tracker** (EXPECTED_MOVES.tsv): 18 to `agree_pdb`, 28 to `agree_descriptive`, 7 to `agree_std`, 18 to `-` (no name of their own). The 18 that move to `-` are the places inside `gIME` (above); no other address goes down.
- **One ordinary function changes from a single definition to pick-any** (HOME_CHANGE.tsv): the predicate 0x0065FBE1. The line table of FableWin.pdb puts it on lines 2308 to 2314 of tc_village.cpp, but as function 979 of tc_village.obj, between templates that were written on demand: it is defined in the class body, so inline. The build needs its address on the MAY list of home_change.py.
- **Eleven more are pick-any by themselves** and need no line there: the function templates 0x004AB8F0 0x00CB94D0 0x00CBADA0 0x00CBBAD0 0x00CBC580 0x00CD2EB6 0x00CD3119, the members of class templates 0x00CBD310 0x00CBD670, and the deleting destructors 0x00C88900 and 0x0066126B.
- **Six rows need lines that are not retail text,** marked `Fidelity`. 0x0065B598 and 0x0065C36E use the shared bodies of `~list` and `~_List_base` for one element from engine/CTCVillage.h (one switch), so that the copies are speed code as in Fable.exe. 0x00D6ED60, 0x00D83350, 0x0065FBE1 and 0x00D6ED40 have a function that nobody calls; it makes the compiler write the implicit destructor, the inline function or the class table.
- **TWONAME_OK.txt has three lines,** for 0x013C5A70 0x013C5A98 0x013C7AC8 (variables of the font cache, used by 0x009A25D0): the names at each address differ in nothing but the number of the unnamed namespace (`?A0x..`), which VC7.1 makes from the path of the file. The list was tested once with a wrong letter and stopped (logs/twoname.txt).
- **0x0095F9A0 calls 0x006AEB60 by its real name,** `IsRegionFollower(const CThing*) const` (engine/CTCRegionFollower.h; the landed caller 0x0094D020 uses it too). The home has it without the two `const` until C_NTEXT_2 lands. At HEAD this caller had the home's name.
- **Two tests are models that do not link the row's object** (MODEL_TESTS.tsv): those of 0x0065AD37 and 0x006C1ED0, where only the selection of one copy changes. Open work, not evidence.
- **One more test does not link the row's object:** the one of 0x009A25D0. The row uses names of an unnamed namespace, and such a name holds the path of the source. The test compiles the row's source itself.

The three tests of the owner, in one line each: *matches retail:* own functions have the bytes of Fable.exe, targets included. *Behaves as retail:* 59 rows have a test on their own object, one on its own source, two keep their models. *Clean portable C++:* the local classes of 48 rows are gone, no new asm, no volatile.

**Used copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | 6 | 1 |
| unused | 7 | 4 (5 lines: 0x0066126B is the object of 0x0065B598 once more) |

New ones: none (logs/copies_head.txt, logs/copies_new.txt). Eight of HEAD's are gone. The five that stay have the bytes they have at HEAD (logs/copies_same_bytes.txt):
- used: the deleting destructor of `CIntelligentPointer<CThingAICreature>` 0x004D6931 in 0x006C1ED0 (30 bytes, home 28), by the class table of that object;
- unused: `~set<long>` 0x004AC8A0 in 0x0065B598 (5 bytes, home 66), `vector<CCharString>::resize(n)` 0x0049B760 in 0x00E81D10 (40 bytes, home 101), and in 0x0065AD37 `Release` 0x0050C060 and the destructor 0x0050F890 of `CDefPointer<const CSimBuildingDef>` (24 bytes each, home 27).

## 1. The sound library

| Row | Name | Against the SDK's CODAApi.lib |
|---|---|---|
| 0x00C40C70 | `CCodaEnvironment::SetHFReference(unsigned int)` | same instructions |
| 0x00C40CC0 | `CCodaEnvironment::SetRolloff(float)` | same instructions |
| 0x00C40CF0 | `CCodaEnvironment::SetAirAbsorptionHF(int)` | same instructions |
| 0x00C52E40 | `CSalCpuInfo::Initialize()` | same instructions but for the /GS check |
| 0x00C59960 | `CSalBaseVoice::PanToGains(float, float&, float&)` | the same law; Fable.exe tests for a mono output first |

- **0x00C52E40** writes the 15 static members of `CSalCpuInfo` and no longer free variables. Its callers 0x00C6B260 0x00C6B3A0 0x00C6B490 0x00C6B5D0 0x01224C20 use the class; so do 0x00C74360 and its four thin rows (`m_bHasSSE`).
- **0x00C888A0 to 0x00C888E0** are the slots 1 to 5 of the class table 0x012BF1DC (`GetLength`, `Seek`, `Read`, `GetRate`, `GetState`: the names `COggVorbisStream` has in the same slots), 0x00C888F0 the constructor, 0x00C88900 slot 0. Both tables of their objects agree with Fable.exe, read with the names that this kit binds.

## 2. Scripts

- **`CRuntimeScriptedEntityPersist`** 0x00CB80F0 (`Clear`), 0x00CB8440 (`LoadFromGameStateScript`), with the map of its `CPersistInfo`: 0x00CB97B0 `LowerBound` (the const one), 0x00CBC660 `DeallocateMemory`, 0x00CB94D0. 0x00CB7EE0 `CScriptBase::LoadEntityScript` reads it.
- **The map of the entity script bindings,** `CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> >`: 0x00CB8230, 0x00CBD670 `Insert`, 0x00CBD310 `push_back`, and its heap functions 0x00CBAC70 0x00CBB4D0 0x00CBBAD0 0x00CBC580. All come from the shared STLport headers. 0x00CBD670 was called a member of `C3DAnimFile`, with which it has nothing to do.
- **0x00CBADA0 and 0x00CB94D0** instantiate the shared `__copy_backward`, 0x00CD3119 the shared `__copy_backward_ptrs`, 0x00CD2EB6 the shared `__copy_ptrs`. One row writes a template member out, because engine/CVectorMap.h only declares it: 0x00CBC660 `CVectorMap::DeallocateMemory`, with the body of the landed row 0x004BB6B0.
- **0x00D68F00 and 0x00D80C30** are the constructors of `CQ_HangingTreeEvilScript` and `CQ_HeroSoulsBriarScript` with the signature of both PDBs (`CScriptDataBase*, CGameScriptInterfaceBase&`), 0x00D6ED60 and 0x00D83350 their implicit destructors, on the shared classes too. 0x00D69450 and 0x00D80E10 (`OnPersist`) and 0x00D6ED40 (the deleting destructor) now stand on them as well.
- **0x00E81D10 0x00E80CD0 0x00E80CF0** are private members of `NScript::CV_FishingCompetitionScript::CFishCompOrganiser` (`Initialize`, `AbortActiveConversation`, `SpeakConversationLine`). 0x00E80CD0 was called `CGuiWindow::OnResize`.

## 3. The village and the others

- **0x0065AC83 0x0065B598 0x0065C36E** are members of the shared `CTCVillage`, 0x0065FBE1 of `HasBuildingAsHomeOrWork`, whose shared header has the body. The destructor 0x0065B598 needs `GuardFollowingPlayer` with its type and the five virtual functions that the shared class did not declare: the switch `FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS`.
- **0x007ED2C0 and 0x0095F9A0** use the shared classes for all of their local ones (ten and eleven, enums not counted). `PTCOpinion` of `CIsOpinionSourceWithReaction` is a pointer to const in the type records of all three PDBs; the shared header had it without const. Fable.exe calls the const `LowerBound` 0x004365B0 for it.
- **0x00404A90 and 0x00405350** read and write `gIME` 0x013B7CD8, the global object of the shared class `NUISystem::CIME` (all three PDBs), and no longer separate variables (18 in the second row). The union `DefaultValue` for the defaults of the second row is gone too: plain temporaries give the bytes of Fable.exe.
- **0x00542140** reads `CMainGameComponent` and `CNewFrontendGameComponent`.

- **0x009A25D0** draws with `CStreamingFontBank::CFontVertex` and `CFontVertexMask`, nested classes with the members of Ego_r.pdb and the constructors of FableWin.pdb. The second one had a made-up name.

**Local classes that stay:** one, `CCpuInfo` in 0x00C52E40. No shared header has the record, and the four functions that take it (0x00C52AD0 0x00C52BB0 0x00C52C40 0x00C52C90, outside the kit) landed with this name. The kit adds no local class.

## 4. The shared headers

| Header (engine/) | Switch | What it gives | Rows that see the header | that differ with the switch off |
|---|---|---|---|---|
| CIsOpinionSourceWithReaction.h | `FABLE_RETAIL_CISOPINIONSOURCEWITHREACTION_CONST_OPINION` | `PTCOpinion` as a pointer to const | 2 | 0 |
| CQ_HangingTreeEvilScript.h | `FABLE_RETAIL_CQ_HANGINGTREEEVIL_DTOR_DECL` | the destructor, declared only | 8 | 0 |
| CQ_HangingTreeEvilScript.h | `FABLE_RETAIL_CQ_HANGINGTREEEVIL_EMIT_VFTABLE` | a constructor for scaffolding (row 0x00D6ED40) | 8 | 0 |
| CQ_HeroSoulsBriarScript.h | `FABLE_RETAIL_CQ_HEROSOULSBRIARSCRIPT_CTOR` | the constructor, and the destructor declared only | 5 | 0 |
| CRuntimeScriptedEntityPersist.h | `FABLE_RETAIL_CRUNTIMESCRIPTEDENTITYPERSIST_MEMBERS` | four member functions, one of them inline | 5202 | 0 |
| CSalCpuInfo.h | `FABLE_RETAIL_CSALCPUINFO_DATA` | the other static data | 27 | 0 |
| CStreamingFontBank.h | `FABLE_RETAIL_CSTREAMINGFONTBANK_FONTVERTEX` | the nested classes `CFontVertex` and `CFontVertexMask` | 61 | 0 |
| CTCVillage.h | `FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS` | the type of `GuardFollowingPlayer`, five virtual functions | 217 | 0 |
| CTCVillage.h | `FABLE_RETAIL_CTCVILLAGE_PEOPLE_LIST_DTORS_SPEED_BODY` | `~list` and `~_List_base` of the people list as speed code | 217 | 0 |
| CodaEnvironment.h | `FABLE_RETAIL_CCODAENVIRONMENT_SETTERS` | three setters | 27762 | 0 |
| HasBuildingAsHomeOrWork.h | `FABLE_RETAIL_HASBUILDINGASHOMEORWORK_INLINE` | the shared body, inline | 2 | 0 |

The text after the preprocessor was compared (logs/header_readers.txt). engine/CTCVillage.h was compared again on the text that C_NMIX_11 landed.

## 5. Evidence

- **Trial objects against Fable.exe alone** (logs/retail_trial.tsv): 62 of 62 rows EQUAL, all bytes, the target of every relocation, unwind blocks and strings; no name unknown.
- **The built objects against Fable.exe alone:** 62 of 62 rows equal in both programs (logs/retail.tsv, logs/exe.txt). Six names of 0x009A25D0 stand in an unnamed namespace, whose number follows from the folder of the compile; the programs read them from logs/names_here.tsv.
- **The build:** pre-check passed, 71 moves measured and 71 expected; 620 references, 0 wrong targets, 0 wrong values; step 6b 0 clashes and 3 HEAD debt; 62 of 62 tests pass (logs/kit_tests.log). Every function in the built objects is the same as in the trial objects.
- **Before the build:** call targets: 259 functions compared, 0 new differences. New local classes: 0. Step 6b: 0 clashes; 3 pairs of HEAD (below). Rows outside the kit that include a source of it: 0. Class tables: all as in Fable.exe, read with the names that this kit binds (logs/class_tables.txt, logs/leaf.txt).
- **Pairs of HEAD that the check before the build let through: 3 lines, two names.** `_FtoL` 0x00C6B240 is a strong copy in 0x00C6B260 and in 0x00C6B490, `floor(float)` 0x00689370 a pick-any copy beside its strong home in 0x009A25D0. One early check of this builder's own build line (clash_t.py) lets through only pairs that HEAD has with the same name, home, row and selections (the user's answer of 2026-12-28 for it: "Let old ones through"); the full gate is unchanged and knows no such list. Step 6b names the three as debt of HEAD and no clash (logs/STRONGDEF.txt).
- **Tests:** 62 of 62 pass (logs/pretest.txt). 59 link the row's own object and none of them links without it. The test of 0x009A25D0 compiles the row's source; 43 wrong versions of the source, one at a time: all 43 fail (logs/tests_009a25d0_wrong_versions.txt). Two are models. Every other test but that of the initialiser 0x01224C20 fills the stack below the call with a known pattern first.
- **Errors put into the objects:** 929 in the 55 rows of the first order, one at a time, in the own function; the tests notice 864. In 46 rows they notice all. What was changed: each conditional jump turned round, the offset of each `mov` that stores a register; in rows with few of those also one bit of every other offset and constant (logs/tests_controls.txt).
- **The four joined rows** 0x00D69450 0x00D6ED40 0x00D80E10 0x0066126B: 56 errors, all noticed (logs/tests_controls_joined.txt): each conditional jump turned round, each store taken out, one bit of each offset, four bits of each number.
- **The 65 errors that no test notices** have one reason each, place by place, in logs/tests_unnoticed.tsv:
  - 0x00C52E40, 52 places: 32 are never reached on the processor of the test (an Intel Xeon whose first cache descriptor is 0xFF): the comparison with other vendors, what only AMD, Cyrix or Centaur processors do, leading blanks of the name, the end of the descriptor loop. At the other 20 the wrong value gives the same answer on this processor, for instance because its highest leaf is above both limits, or because both feature bits are set. On another processor other places would go unnoticed.
  - 0x00542140 (2): the flag word of the temporary, of which only bit 1 is asked (2 and 6), and the answer of the `&&`, which is only compared with zero.
  - 0x00C6B490 (2): the second reading of the control word goes into free stack, and the variable still holds the same word from the first reading.
  - 0x00CD2EB6 and 0x00CD3119 (2 each): the null pointer for the distance type and the address of the empty tag, which `__copy` and `__copy_backward` never read.
  - 0x00CB97B0 (2): the neighbour of the magic number of the division by 24 gives the same quotient for every length below 2 GB; and a length is never negative, so its sign bit is 0 however far the shift goes.
  - 0x00C6B5D0 (1): padding that two jumps pass over. 0x00C888F0 (1): the store through ecx for eax, which are equal there. 0x00D80C30 (1): the 0 for the head of the tree lands on a word that was just cleared, and the head gets its block two instructions later.

## 6. Not checked

- The rows of the processor test on a processor without MMX, SSE or SSE2, or of AMD, Cyrix or Centaur.
- The tests of 0x00C6B260 0x00C6B3A0 0x00C6B490 0x00C6B5D0 0x00C74360 take the answers of `CSalCpuInfo` from the test, so they run every branch on any processor with SSE2; 0x00C52E40 asks the real processor.
- The errors of section 5 were put into the objects of the trial before the build, not into the built ones.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

1 in 1 rows, open work. The bytes of the copy equal Fable.exe; the name it calls is defined by no landed row.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x0065AD37 | `??$advance@U?$_List_iterator@V?$CIntelligentPointer@VCThingBuilding@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@` | `??$__advance@U?$_List_iterator@V?$CIntelligentPointer@VCThingBuilding@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingBuilding@@@@@std@` | 0x0065E8B8 `??$__advance@U?$_List_iterator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@H@std@@YAXAAU?$_List_iterator@V?$CIntelli` | yes |

## Copies that differ from their landed function at HEAD already

The kit changes none of these 5 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 4.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1?$CDefPointer@$$CBVCSimBuildingDef@@@@QAE@XZ` | 0x0050F890 | 1: 0x0065AD37 | none |
| `?Release@?$CDefPointer@$$CBVCSimBuildingDef@@@@QAEXXZ` | 0x0050C060 | 1: 0x0065AD37 | none |
| `??1?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@XZ` | 0x004AC8A0 | 1: 0x0065B598 | none |
| `??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z` | 0x004D6931 | 1: 0x006C1ED0 | 0x006C1ED0 |
| `?resize@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXI@Z` | 0x0049B760 | 1: 0x00E81D10 | none |

**After the gate:** C_NCURE_8 landed (32d9fa8267) and changed engine/CTCVillage.h. The text of this kit already stood on those lines when it was gated; main compared it with the landed header: only the lines of this kit are added, all behind switches that no landed file uses. FILES.tsv therefore names the landed header as its base; no stage file changed.

## Landing
- Queue subject: `land: the sound library's environment and processor rows, the script maps and the village get their real classes (C_NMIX_17)`
- Body: `62 rows. Stand-in classes and names go; three functions of the fishing competition's organiser get their homes, which C_WCURE_16 needs. No own function changes a byte.`
