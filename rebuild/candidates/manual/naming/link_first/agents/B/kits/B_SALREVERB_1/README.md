# B_SALREVERB_1: the software and the OpenAL reverb of GameCODA use their shared classes and take their SDK names

Account B link-first kit (B4; sheet SALREVERB). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_SALREVERB_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at dc5d55518ee. Gated at 59f1af8b3e. It needs no other open kit. 40 rows: 31 landed function rows, the new row 0x00C69840 and eight unwind funclet rows.

**Problem.** The reverb classes behind CSalPlatform were landed under stand-ins: CAudioContextEAX, CAIStateGroupBase_00c54090, CScriptDefinitionManager_00c54110, CDecodedStream, C3DSoundSource, CSoundOutput00c6afc0, CVsyncCallbackTimer_00c6ae90, CStreamProgressMonitor, CReverbSettings00c6adb0, and once under CSimpleMemoryPool, a real engine class that has nothing to do with this code. Their class tables and constructor chains bind names that nothing defines. All rows use the shared headers now.

**Names.** GameCODA SDK 2.10, CODAApi.lib (SalBaseReverb.obj, SalOpenALReverb.obj, SalSwReverb.obj, FloatReverbEngine.obj, FloatReverbParameterTranslator.obj, FloatReverbDspEngine.obj). No PDB has these classes, so each name has its line in DESCRIPTIVE.tsv. One name is descriptive: CHLRvbParams::SetDefaults (part 2).

## Part 1: CSalReverb, CSalBaseReverb, CSalOpenALReverb

| Row | Name | Evidence in retail |
|---|---|---|
| 0x00C6AC20 | CSalReverb::~CSalReverb | called by 0x00C6AC30 |
| 0x00C6AC30 | CSalReverb deleting destructor | slot 0 of 0x012B95A8 |
| 0x00C6ABF0 | CSalReverb::Create | slot 1 of 0x012B95A8 and 0x012B95C4 |
| 0x00C6AD70 | CSalBaseReverb::CSalBaseReverb | stores 0x012B95C4; called by 0x00C71710 and 0x00C54090 |
| 0x00C6AC50 | CSalBaseReverb::~CSalBaseReverb | called by 0x00C71CF0, 0x00C54110 and 0x00C6AD90 |
| 0x00C6AD90 | CSalBaseReverb deleting destructor | slot 0 of 0x012B95C4 |
| 0x00C71710 | CSalOpenALReverb::CSalOpenALReverb | calls 0x00C6AD70, then stores 0x012BEDF4 |
| 0x00C71CF0 | CSalOpenALReverb::~CSalOpenALReverb | stores 0x012BEDF4 |
| 0x00C71CD0 | CSalOpenALReverb deleting destructor | slot 0 of 0x012BEDF4 |
| 0x00C71730 | CSalOpenALReverb::Create | slot 1; the SDK body is the same |
| 0x00C71820 | CSalOpenALReverb::Release | slot 2; the SDK body is the same |
| 0x00C71750 | CSalOpenALReverb::GetFrame | slot 7, by position: the SDK body copies without the clamp |
| 0x00C55F00 | CSalOpenAL::CreateReverb | keeps its name; it is `new CSalOpenALReverb` on the shared header |

**The destructor of CSalReverb.** Retail's ~CSalBaseReverb 0x00C6AC50 has it expanded, and slot 0 of CSalReverb 0x00C6AC30 calls it at 0x00C6AC20. The kit writes `virtual ~CSalReverb() { }` out in the class, under FABLE_RETAIL_CSALREVERB_INLINE_DTOR, which 0x00C6AC50 sets. Its object emits the copy, and 0x00C6AC20 is an include row of it. The unit of 0x00C6AD70 only declares the destructor: with the body in sight the deleting destructor has 31 bytes, retail's has 30 and the call. The SDK's type record flags ~CSalReverb as compiler-generated; the kit writes it out all the same.

**0x00C6AD70** sets FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR as well. Without it the object holds a copy of the deleting destructor of CCodaObjectBase that differs from its home 0x00C3C840.

## Part 2: CSalSwReverb and CHLRvbParams

| Row | Name | Evidence in retail |
|---|---|---|
| 0x00C54090 | CSalSwReverb::CSalSwReverb | stores 0x012B89C8; base 0x00C6AD70, engine at +0x2F8 0x00C6AFC0 |
| 0x00C54110 | CSalSwReverb::~CSalSwReverb | stores 0x012B89C8; called by slot 0 |
| 0x00C54780 | CSalSwReverb deleting destructor | slot 0 of 0x012B89C8 |
| 0x00C547A0 | CSalSwReverb::Create | slot 1 |
| 0x00C54170 | CSalSwReverb::Release | slot 2; closes the engine, CFloatReverbDspEngine::Destroy 0x00C6A3D0 |
| 0x00C54100 | CSalSwReverb::IsSoftware | slot 3 |
| 0x00C54190 | CSalSwReverb::Update | slot 5; 889 bytes in the SDK too |
| 0x00C546E0 | CSalSwReverb::Process | slot 6 |
| 0x00C54510 | CSalSwReverb::Initialize | called by Create only |
| 0x00C53D50 | CSalSwReverb::SetReflectionsPan | first call of Update |
| 0x00C53E40 | CSalSwReverb::SetReverbPan | second call of Update |
| 0x00C53400 | CHLRvbParams::CHLRvbParams | keeps its name; include row of 0x00C54090 |
| 0x00C6ADB0 | CHLRvbParams::SetDefaults | called by 0x00C6B050 only |

**CHLRvbParams has an empty constructor in retail.** 0x00C53400 is `mov eax,ecx ; ret`. The constructor of CSalSwReverb makes no call for its CHLRvbParams member at +0x290, and CFloatReverbEngine::Create 0x00C6B050 makes none for its local one: it calls 0x00C6ADB0. HEAD bound that call as ??0CHLRvbParams@@QAE@XZ, but 0x00C6ADB0 is a void function: at its end eax is this+0x58, not `this`. SDK 2.10 sets the same defaults in the constructor. So the row is a void member here, SetDefaults, a descriptive name (what it does). The binding of the constructor's name at 0x00C6ADB0 goes; 0x00C6B050 was its only binder.

**C3DSoundSource leaves the tables.** Its two names, SetPosition and SetVelocity, were made up, bound by 0x00C54190 alone, and the class stands nowhere else. Their descriptive lines are replaced by the names above.

## Part 3: CFloatReverbEngine

| Row | Name | Evidence in retail |
|---|---|---|
| 0x00C6AFC0 | CFloatReverbEngine::CFloatReverbEngine | called by 0x00C54090 for +0x2F8 |
| 0x00C6AE90 | CFloatReverbEngine::~CFloatReverbEngine | called by 0x00C54110 for +0x2F8 |
| 0x00C6AF50 | CFloatReverbEngine::Process | called by CSalSwReverb::Process only |
| 0x00C6B050 | CFloatReverbEngine::Create | keeps its name; its callee is SetDefaults now |
| 0x00C77770 | CFloatReverbParameterTranslator::CFloatReverbParameterTranslator | called by 0x00C6AFC0 for +0x260 |
| 0x00C69840 | CFloatReverbConstants::CFloatReverbConstants | new row |

**New row 0x00C69840** (NEW_ROWS.tsv, BOUNDS.tsv). 37 bytes, no caller: 0x00C6A650 and 0x00C6AFC0 have the constructor expanded, and this is the copy the linker kept. It is an include row of 0x00C6A650, whose text does not change. The copies in the objects of 0x00C6A650 and 0x00C6AFC0 were compared with it: identical in both, bytes and relocation (one, the class table 0x012B9584 at +0x20); the function has no callees.

## All parts

**Constructors and destructors of the rows, and their form.** None is compiler-generated.
- Written out of line: 0x00C6AD70, 0x00C6AC50, 0x00C71710, 0x00C71CF0, 0x00C54090, 0x00C54110, 0x00C6AFC0, 0x00C6AE90, 0x00C77770.
- Written out in the class: 0x00C6AC20 (`virtual ~CSalReverb() { }`), 0x00C53400 (`CHLRvbParams() {}`), 0x00C69840 (`CFloatReverbConstants() {}`, at HEAD already).
- The four deleting destructors 0x00C6AC30, 0x00C6AD90, 0x00C71CD0 and 0x00C54780 come with the class tables.

**Class tables.** No type descriptor. The tables of CSalBaseReverb, CSalSwReverb and CSalOpenALReverb are bound by the address their constructors store.

| Slot | 0x012B95A8 CSalReverb | 0x012B95C4 CSalBaseReverb | 0x012B89C8 CSalSwReverb | 0x012BEDF4 CSalOpenALReverb |
|---|---|---|---|---|
| 0 deleting destructor | 0x00C6AC30 | 0x00C6AD90 | 0x00C54780 | 0x00C71CD0 |
| 1 Create | 0x00C6ABF0 | 0x00C6ABF0 | 0x00C547A0 | 0x00C71730 |
| 2 Release | 0x00C6AC00 | 0x00C6AC00 | 0x00C54170 | 0x00C71820 |
| 3 IsSoftware | 0x00C6AC10 | 0x00C6AC10 | 0x00C54100 | 0x00C6AC10 |
| 4 AddSwInput | 0x00C540E0 | 0x00C540E0 | 0x00C540E0 | 0x00C540E0 |
| 5 Update | pure | pure | 0x00C54190 | 0x00C71870 |
| 6 Process | pure | pure | 0x00C546E0 | 0x00C71740 |
| 7 GetFrame | none | 0x00C540F0 | 0x00C540F0 | 0x00C71750 |

0x00C540E0, 0x00C540F0, 0x00C6AC00, 0x00C6AC10, 0x00C71740 and 0x00C71870 have these names at HEAD and are not in the kit.

**The record for 0x012B95C4 (VT_ACCEPT.tsv).** 0x00C6AC30, 0x00C6AD70 and 0x00C6AD90 emit ??_7CSalBaseReverb@@6B@, and vtgate2 has one fault for each: "the address 012b95c4 is no landed class table: only the kit binds it". HEAD does bind the address, for 0x00C6AD70 too, but under the data name ?CSimpleMemoryPool_vtbl@@3QAXA, which the check does not read as a class table. One word in Fable.exe holds the address: the store at 0x00C6AD78 in the constructor. The eight slots of the kit's table were read against retail and are equal, as in the column above (5 and 6 are __purecall 0x00BFEA08); the next word is 0. Logs: `logs/vt_<address>.expected` (vtgate2), `logs/vtnortti_<address>.txt` (vtnortti.py).
The same three objects hold ??_7CSalReverb@@6B@, which the check notes as "retail vftable not found", because no row stores 0x012B95A8. The one word that holds that address is at 0x00C6ABE4, in the constructor of CSalReverb 0x00C6ABE0, which has no row. Its seven slots were compared by hand with the column above and are equal.

**The data name goes.** TABLE_CHANGES.tsv replaces ?CSimpleMemoryPool_vtbl@@3QAXA by the class table's name; 0x00C6AD70 was its only binder, and no other source, header, test or table of HEAD uses it except `rebuild/oracles/data_vas.tsv`. That file is generated from the bindings at the landing (`crawl/build_data_vas.py`, called by `c32/fin.sh`), and ORACLE_EDITS.tsv edits auto-re-candidates.tsv only, so the kit holds no line for it. Generated with the kit's tables, the line reads `0x012B95C4 .rdata bound ??_7CSalBaseReverb@@6B@ (witness 00c6ad70)`. Four other lines change with it, all to names of this kit: 0x012B89C4, 0x012B89C8, 0x012B89F8 and 0x012BEDF4.

**Shared headers.** Six headers, add-only opt-ins, off by default. Users:
- engine/CSalOpenALReverb.h: FABLE_RETAIL_CSALREVERB_INLINE_DTOR (0x00C6AC50), FABLE_RETAIL_CSALBASEREVERB_CTOR (0x00C6AD70, 0x00C71710, 0x00C54090), FABLE_RETAIL_CSALOPENALREVERB_CTOR (0x00C71710, 0x00C55F00).
- engine/CSalSwReverb.h: FABLE_RETAIL_CSALSWREVERB_MEMBERS (0x00C54090, 0x00C54110, 0x00C547A0, 0x00C54170, 0x00C54190, 0x00C546E0, 0x00C54510, 0x00C53D50, 0x00C53E40).
- engine/CFloatReverbEngine.h: FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME (the same nine, 0x00C6AFC0, 0x00C6AE90, 0x00C6AF50).
- engine/CFloatReverbParameterTranslator.h: FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_CTOR (0x00C6AFC0, 0x00C77770).
- engine/CHLRvbParams.h: FABLE_RETAIL_CHLRVBPARAMS_INLINE_CTOR (0x00C54090, 0x00C6ADB0, 0x00C6B050).
- engine/CSalPlatform.h: FABLE_RETAIL_CSALPLATFORM_GETMIXER (0x00C547A0).

Include rows and funclet rows set what their parent sets.

**Include rows (Option S, OPTION_S.tsv).** 0x00C71CD0 of 0x00C71710; 0x00C6AD90 and 0x00C6AC30 of 0x00C6AD70; 0x00C6AC20 of 0x00C6AC50; 0x00C54780 and 0x00C53400 of 0x00C54090; 0x00C69840 of 0x00C6A650.

**Copies.** Homes: 0x00C6AC20, 0x00C6AC30, 0x00C6AD90, 0x00C71CD0, 0x00C54780, 0x00C53400 go from strong to pick-any. Copies of these names and of 0x00C69840, all identical to the homes:
- In objects of the kit, seven, compared in step 6b: 0x00C53400 in 0x00C6B050; 0x00C54780 in 0x00C54110 and 0x01216120; 0x00C71CD0 in 0x00C71CF0 and 0x01216730; 0x00C69840 in 0x00C6AFC0 and 0x01216710.
- Outside the kit only the constructor 0x00C69840 has any: in the object of 0x00C6A650, which was compared, and in the 52 rows that include the same source, directly or through one more row. They hold it at HEAD already, and the kit does not change them.
Compared at HEAD's bindings, three rows show a differing (NEQ) copy, 0x00C54090, 0x00C54780 and 0x00C6B050: the 3-byte ??0CHLRvbParams@@QAE@XZ against 0x00C6ADB0, the wrong address HEAD binds. It is identical to its home 0x00C53400, and with the kit's tables no NEQ copy is left. No other row has one, neither at HEAD nor now.

**Inline copies without a home.** `logs/nohome_copies.txt` lists the 37 inline functions that the objects of the kit hold and that no row is the home of, with the sections that refer to each: none. cl expands them everywhere and leaves the copy. Among them are ??0CSalReverb@@QAE@XZ and ??0CCodaObjectBase@@QAE@XZ in the object of 0x00C6AD70 and its two include rows. These two are made by cl, as neither class has a written constructor. The only records in the object that name them are the frame records in .debug$F; no code or data section does. Retail has both, 0x00C6ABE0 and 0x00C3C890: `mov eax,ecx`, the store of the class table, `ret`, as in the object. Neither has a caller, a row or a name in the tables; they could become new rows later.

**Funclet rows.** 0x01216100 (0x00C54090), 0x01216120 (0x00C54110), 0x01216140 (0x00C54510), 0x01216230 (0x00C55F00), 0x01216710 (0x00C6AFC0), 0x012166E0 and 0x012166EE (0x00C6AE90), 0x01216730 (0x00C71CF0) only include their parent. They get a `// Leaf:` and a `// Flags:` line and the parent's name in the first comment line. The self lines of the renamed parents' funclets take the new names (SELF_SYMBOLS.tsv, SELF_MULTI_OK.tsv). What each one calls was read against retail: 0x01216100, 0x01216120 and 0x01216730 the destructor of CSalBaseReverb 0x00C6AC50, 0x01216140 ~CReverbConstants 0x00C53AD0, 0x01216230 CCodaObjectBase::operator delete 0x00C33100, 0x012166E0 and 0x01216710 ~CFloatReverbConstants 0x00C69870, 0x012166EE ~CFloatReverbDspEngine 0x00C6A780.

**Compiler flags.** 0x00C54780 and 0x00C53400 get /EHsc, the flag of their parent 0x00C54090 (CATALOG_EDITS.tsv). No /Gr change.

**Link order.** The rows that are not in LINK_BREAKING_OPEN are here because the class tables and constructors name them, or because they call a renamed row.

**Tests.** All 32 function rows have new tests that link with the row's object; the landed ones were models. The pass lines are unchanged. The funclet rows keep their landed tests. The builder notes `SHARED_HEADER_AVAILABLE` for 21 of these tests. They declare the class themselves on purpose: a test supplies the callees and checks the raw storage of the object, so it needs only the size and the members it calls. With the shared headers the test also emits the inline members and class tables of the header, and the DSP classes behind them would have to be supplied too (tried for the engine rows: the link stops with unresolved members). The test of 0x00C77770 uses `engine/CFloatReverbParameterTranslator.h`. Every row source uses the shared headers; the include rows get them from the source they include. `logs/kit_tests.log`.

**Stand-ins that remain.** In the source texts of the reverb code no CVtable_012b95.., CVtable_012bf0.. or CDspObject is left. CVtable_012bf014 (0x00C73EB0, 0x00C73EC0, 0x00C73EF0, 0x00C73F10, 0x00C73F80) is libpk's test tone stream, not reverb. Comments of 19 landed texts still say CDecodedStream or C3DSoundSource for the functions named here (the sixteen CHLRvbParams setters 0x00C53440 to 0x00C53A40, 0x00C53B60, 0x00C58520, 0x00C6AEF0) and engine/CReverbConstants.h line 10. The old stand-ins stay in landed tests of the DSP rows (0x00C69660 to 0x00C6A780, 0x00C74360 to 0x00C77440 and 0x00C775A0, 0x00C89110 to 0x00C89B60): those tests are models with classes of their own. None of these rows is in the kit.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SALREVERB_1, the software and OpenAL reverb of GameCODA use their shared classes and take their SDK names
- Body: 40 rows, one of them new. CSalReverb, CSalBaseReverb, CSalOpenALReverb, CSalSwReverb, CFloatReverbEngine and CHLRvbParams replace the made-up classes; the class tables 0x012B95A8, 0x012B95C4, 0x012B89C8 and 0x012BEDF4 have their names; CFloatReverbConstants::CFloatReverbConstants 0x00C69840 is a row now.
