# B_REVERB_3A: GameCODA's reverb engines and their parts come from three sources with the library's own classes

Account B link-first kit (B7, third of the reverb kits, after B_REVERB_1 and B_REVERB_2). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_REVERB_3A.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 7b48d21c42. Gated at 884ad22ae2.

| Source (row) | SDK object | Rows it gives |
|---|---|---|
| 0x00C77440 | ReverbDspEngine.obj | CReverbDspEngine: 0x00C77410 StartFading, 0x00C77430 StopFading, 0x00C77440 constructor, 0x00C77470 DestroyParameterBuffers, 0x00C774A0 Commit, 0x00C774F0 Process, 0x00C77590 Clear, 0x00C775A0 destructor, 0x00C775E0 CreateParameterBuffers, 0x00C77650 deleting destructor (10) |
| 0x00C6A650 | FloatReverbDspEngine.obj | CFloatReverbDspEngine: 0x00C6A3D0 Destroy, 0x00C6A650 constructor, 0x00C6A780 destructor, 0x00C6A8B0 Create, 0x00C6A9F0 deleting destructor; the parts 0x00C69660 to 0x00C69A10, 0x00C6A280, 0x00C6A2E0, 0x00C6A340 and 0x00C6A3B0 (27) |
| 0x00C75980 | FloatLongReverb.obj | CFloatLongReverb: 0x00C75980 constructor, 0x00C75A00 deleting destructor; CFloatLongReverbModule: 0x00C75530 constructor, 0x00C75590 deleting destructor (4) |

One more row, 0x00C6AFC0, only calls these functions. That makes 42 rows with code, and 30 unwind funclets apart from them: their source is one include of the parent, and only the first comment line changes, which named a wrong class (0x01216710 stands as it was).

**Problem.** The engines and their parts stood as local models under thirteen descriptive or wrong class names (CReverbProcessor, CVtable_012bf0c8, CDspGain, CReverbDelay and others; 0x00C6A8B0 as BufferState::Configure, 0x00C775E0 as CMixerStream::AllocatePlanes). GameCODA's own rows bind the real names, so the two sides could not be linked.

**Ground.** GameCODA SDK 2.10: symbols and bytes of CODAApi.lib, type records of CODAApiDbg.lib. The bodies are written against the shared GameCODA headers, and each source gives its rows at retail's bytes.

**Names.** One source, the SDK (`one-source:gamecoda-sdk` in DESCRIPTIVE.tsv).
- Members with bytes of their own: the SDK function has the same bytes with the relocations masked.
- Parts whose bytes fit several classes (the constructors, destructors and deleting destructors of the filter, the echo, the pitch shifter, the reflection and the modules): the name rests on the order of FloatReverbDspEngine.obj. Retail has that object's functions in the same order from 0x00C69660 to 0x00C6A9F0. The neighbours that fix the order have bytes that fit one name only: 0x00C695E0 (CFloatCyclicBuffer::AddWriteCursor) before the filter, 0x00C696C0 and 0x00C696F0 (the two MatchToken) between the filter and the echo, 0x00C69840 (CFloatReverbConstants constructor) between the pitch shifter and the reflection, 0x00C69A30 to 0x00C6A200 between the modules and the short reverb, and 0x00C6A3D0 after it.
- A deleting destructor also needs its class table: slot 0 of the table that the constructor of the same class stores (0x012B9578 to 0x012B9594, 0x012BF07C, 0x012BF080, 0x012BF0C8).

**`/EHsc`.** All three sources need it: the constructors with parts have EH frames in retail. In the unit of 0x00C77440 the reason is 0x00C77650: retail's deleting destructor calls the destructor 0x00C775A0. Without the flag the compiler expands it there. CATALOG_EDITS.tsv gives the thin rows the flag of the source they include.

**Compiler-generated, five rows by name.** 0x00C69870 (destructor of CFloatReverbConstants), 0x00C69880, 0x00C698D0, 0x00C6A280 and 0x00C75530 (default constructors of CFloatReflection, CFloatShortReverbModule, CFloatShortReverb and CFloatLongReverbModule) were written out and now come from the compiler. The owner allowed these five by name (EXTRA_RULES, 2026-12-22, "Allow all five"). For each of them:
1. The type record of the class in CODAApiDbg.lib, FloatReverbEngine.obj, lists the function as compiler-generated.
2. The retail bytes fit. 0x00C69870 stores only the base class table 0x012B89C4, not a table of its own class. The four constructors construct the base and the members and store the class table, nothing else.
3. RELOCATION_MATCH; gate step 5, the strong-definition step and the owner-link step are clean.
4. The spelling is the SDK's symbol.
HOME_CHANGE.tsv holds these five rows for the funclet proof. The constructor 0x00C69840 stays written out in the header.

**Headers.** Add-only opt-ins, off by default, in engine/CReverbDspEngine.h, CFloatReverbDspEngine.h, CFloatFilter.h, CFloatEcho.h, CFloatPitch.h, CFloatReflection.h, CFloatShortReverbModule.h, CFloatShortReverb.h, CFloatLongReverbModule.h, CFloatLongReverb.h and CFloatReverbConstants.h. FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS gives the parts the inline or undeclared members of the SDK's headers.

**Class tables.** Eleven tables get the SDK's names. Every address was bound as a class table at HEAD under the old class name; the old spellings are gone (VT_GONE.tsv).

**Copies.** `logs/ALLCOPIES.txt`. At HEAD 0x00C75A00 emits its own destructor of 80 bytes, which differs from the home 0x00C6A340 (109 bytes) and is called in its object. As an include row of 0x00C75980 it now emits the 109-byte body of the home; the differing copy is gone.

**Home changes, strong -> pick-any.** Sixteen homes, in three groups. The SDK (CODAApi.lib) defines each of the sixteen pick-any too, COMDAT selection 2 in the object named. Every copy is identical to its home (`logs/ALLCOPIES.txt`). The copies stand in the units named; the thin rows compile those units again. Step 6b compares 60 landed copies outside the kit: 60 are IDENTICAL to their homes.

1. Compiler-generated, allowed by name (see above), in HOME_CHANGE.tsv:
   - 0x00C69870 ??1CFloatReverbConstants (FloatReverbDspEngine.obj): unit 0x00C6A650, 0x00C6AFC0
   - 0x00C69880 ??0CFloatReflection, 0x00C698D0 ??0CFloatShortReverbModule, 0x00C6A280 ??0CFloatShortReverb (FloatReverbDspEngine.obj): unit 0x00C6A650
   - 0x00C75530 ??0CFloatLongReverbModule (FloatLongReverb.obj): unit 0x00C75980
2. Inline in the class, written out there as in the SDK's header. Rule 3 with an approved shape (EXTRA_RULES, 2026-12-19: in-class form and Option S thin form):
   - 0x00C69660 ??0CFloatFilter, 0x00C69680 ??1CFloatFilter (FloatReverbDspEngine.obj, FloatLongReverb.obj): units 0x00C6A650 and 0x00C75980
   - 0x00C69720 ??0CFloatEcho, 0x00C69740 ??1CFloatEcho, 0x00C697A0 ??0CFloatPitch, 0x00C697C0 ??1CFloatPitch (FloatReverbDspEngine.obj): unit 0x00C6A650
3. Deleting destructors. HEAD had a stand-in name with a hand-written body; now the compiler makes the `??_G` of the shared class, as at 0x00C55820:

| Row | At HEAD | Now | Calls in the exe | Slot 0 of | Copies in |
|---|---|---|---|---|---|
| 0x00C699F0 | CLandscapeBackgroundPatch_vector_deleting_destructor | ??_GCFloatReflection | 0x00C698A0 ~CFloatReflection | 0x012B9588 | unit 0x00C6A650 |
| 0x00C69A10 | T::VecDel | ??_GCFloatShortReverbModule | 0x00C69930 ~CFloatShortReverbModule | 0x012B958C | unit 0x00C6A650 |
| 0x00C6A3B0 | CLandscapeBackgroundPatch_vector_deleting_destructor | ??_GCFloatShortReverb | 0x00C6A2E0 ~CFloatShortReverb | 0x012B9590 | unit 0x00C6A650 |
| 0x00C75590 | CLandscapeBackgroundPatch_vector_deleting_destructor | ??_GCFloatLongReverbModule | 0x00C69990 ~CFloatLongReverbModule | 0x012BF07C | unit 0x00C75980 |
| 0x00C77650 | T::VecDel | ??_GCReverbDspEngine | 0x00C775A0 ~CReverbDspEngine | 0x012BF0C8 | unit 0x00C77440 |

Six more deleting destructors were pick-any `??_G` homes at HEAD already, under a wrong class name. They become include rows of the units because the class gets its real name and the shared header; their selection stays pick-any. In each the function has HEAD's bytes, with the destructor renamed, and all copies are identical:

| Row | At HEAD | Now | Calls in the exe, bound by the copy | Slot 0 of | Copies in |
|---|---|---|---|---|---|
| 0x00C696A0 | ??_GCDspGain | ??_GCFloatFilter | 0x00C69680 ~CFloatFilter | 0x012B9578 | 0x00C6A650 and 0x00C75980 |
| 0x00C69780 | ??_GCReverbDelay | ??_GCFloatEcho | 0x00C69740 ~CFloatEcho | 0x012B957C | 0x00C6A650 |
| 0x00C69800 | ??_GCReverbPreDelay | ??_GCFloatPitch | 0x00C697C0 ~CFloatPitch | 0x012B9580 | 0x00C6A650 |
| 0x00C698B0 | ??_GCVtable_012b9584 | ??_GCFloatReverbConstants | 0x00C69870 ~CFloatReverbConstants | 0x012B9584 | 0x00C6A650, 0x00C6AFC0 |
| 0x00C6A9F0 | ??_GCReverbProcessor | ??_GCFloatReverbDspEngine | 0x00C6A780 ~CFloatReverbDspEngine | 0x012B9594 | 0x00C6A650 |
| 0x00C75A00 | ??_GCReverbDiffuser | ??_GCFloatLongReverb | 0x00C6A340 ~CFloatLongReverb | 0x012BF080 | 0x00C75980 |

**Funclets.** Their parents join a unit, so the whole objects cannot be equal to HEAD's. They are proven with `leafeq.py --eh` (LEAFEQ.tsv). Their self lines become the parent's new name; SELF_MULTI_OK.tsv allows the shared symbol, as in B_LOGICERROR_1.

**Left.**
- 0x00C6AFC0 gets the shared header for the engine and the constants member only. Its class name (CFloatReverbEngine), the translator 0x00C77770 and the rest of the row come with the next kit, and so do 0x00C6AE90 and 0x00C54170.
- 0x00C69840, the CFloatReverbConstants constructor, comes out of the source 0x00C6A650 at retail's bytes; it has no row yet, and no function calls it.
- Small inline functions of the same SDK object without a row: 0x00C69630, 0x00C696C0, 0x00C696F0, 0x00C69750, 0x00C697D0, 0x00C69A30, 0x00C69A60, 0x00C6A410.

**Seen in the checks.** `local_models.py` prints no REVIEW line. The gate lists 216 inline copies without a landed home that these units now emit; no section refers to them (NOHOME_gained.txt).

**EXPECTED_MOVES (75).**
- standin to agree_unverified: 0x00C5F51C.
- agree_unverified to agree_descriptive: 0x00C69660, 0x00C698D0, 0x00C6A280, 0x00C6A650, 0x00C75530, 0x00C75980, 0x012B9578, 0x012B958C, 0x012B9590, 0x012B9594, 0x012BF07C, 0x012BF080.
- standin to agree_descriptive: 0x00C69680, 0x00C69870, 0x00C698B0, 0x00C699F0, 0x00C69A10, 0x00C6A3B0, 0x00C75590, 0x00C77410, 0x00C77430, 0x00C77440, 0x00C77470, 0x00C774A0, 0x00C774F0, 0x00C77650, 0x012B9584, 0x012BF0C8.
- agree_std to agree_descriptive: 0x00C696A0, 0x00C69780, 0x00C69800, 0x00C6A9F0, 0x00C75A00.
- split_unknown to agree_descriptive: 0x00C698A0, 0x00C69930, 0x00C69990, 0x00C6A2E0, 0x00C6A340, 0x00C6A8B0, 0x00C775A0, 0x00C775E0.
- split_unknown to agree_unverified: 0x00C6A460, 0x0143CCDC, 0x0143CCE0.
- generated_linkonly to agree_descriptive: 0x00C77590.
- agree_unverified to agree_std: 0x012164E0, 0x01216500, 0x01216520, 0x01216540, 0x01216560, 0x01216580, 0x01216588, 0x012165B0, 0x012165B8, 0x012165C3, 0x012165CE, 0x012165DC, 0x012165EA, 0x012165F8, 0x01216606, 0x0121661E, 0x012167F0, 0x01216810, 0x01216818.
- - to agree_unverified: 0x012164E8, 0x01216508, 0x01216528, 0x01216548, 0x01216568, 0x0121659E, 0x0121662C, 0x012166CA, 0x012167F8, 0x0121682E.
Nothing gets worse.

**Tests.** Unchanged (`logs/kit_tests.log`). They still use local models under the old class names; the last reverb kit (tests only) changes that.

## Landing

- Queue subject: land: B_REVERB_3A, GameCODA's reverb engines and their parts come from three sources with the library's own classes, 72 rows
- Body: 42 rows with code (three sources, 38 thin rows, one caller) and 30 comment-only funclets. Thirteen local models under descriptive or wrong names are gone. Five rows are compiler-generated as the owner allowed by name. Add-only opt-ins in eleven engine headers. After B_REVERB_2.
