SW='with switches that exist already or that are named in the paragraph on headers'
SOURCE="the hand-over of account B, kit B_CALLERNAMES_5 (B7), applied to today's text. What this kit changes in B's text stands in item 1 to 3"
HEADERS='Seven shared headers get add-only edits, off by default, no layout change (see Headers).'
TITLE="camera keys, danger list, hero modifiers, texture decals and AI creature searches take their real names, and three classes write retail's class tables, NROWS rows"
PROBLEM='Each group bound or defined its functions through a local model, so a link found no body for the names that the callers use. All groups are on the shared headers now. In addition, five constructor and destructor rows modelled the second base of their class with only a destructor, or listed its virtual functions in alphabetical order, so the class tables they wrote were not those of Fable.exe.'
ITEMS=['''**0x0070B240, two used copies that differed from retail are cured** (`_M_insert_overflow` of `std::vector<CEngineTextureDecal>`). B's text left its copies of 0x0070AA50 (`std::__uninitialized_copy`, 60 bytes instead of 155) and 0x0070AAF0 (`std::__uninitialized_fill_n`, 56 instead of 135) as at HEAD, because no spelling had been found in which the function calls the copy constructor of the blend list 0x005BB346 while the two algorithms expand it. Now both have a body in the row that copies the element through a plain struct of the same layout in an unnamed namespace, marked as scaffolding; with the body of 0x005BAF28 in view (in size mode, as its home) the compiler puts the tag temporary where retail has it. All three copies are byte-equal to their homes. The row is on the shared headers, and its own name is the full one, protected as in STLport: before, the caller 0x0070A570 bound that name and 0x0070B350 another one.''',
'''**The other homes that go from strong to pick-any (rule 3)** are templates and compiler-written functions: 0x00748AF0, 0x0075F130, 0x0075FAA0, 0x00916EF0, 0x00709030, 0x00709090, 0x00709510, 0x00709580, 0x00850240, 0x00616870, 0x00A37850, 0x009D31B0, 0x0067CC50, 0x00BEF9C0, 0x00BEFBC0, 0x00B2EF70, 0x00709970.''',
'''**Class tables of three engine classes.** The constructors and destructors list the virtual functions in retail's order now:

| Table | Fable.exe | At HEAD | Now |
|---|---|---|---|
| `C3DAnimation2`, base `C3DAnimationStats` | 0x0129D548, 7 slots | 0x00A4EEC0: slots 2 to 6 in alphabetical order; 0x00A4EE10: one slot | retail's order in both rows |
| `C3DAnimation2`, base `CMovableResource` | 0x0129D534, 4 slots | 0x00A4EE10: one slot | all slots |
| `CEnginePrimitiveRenderer`, base `CEngineComponent` | 0x012A1348, 13 slots | 0x00B33520: one slot; 0x00B33B50: slots of the overrides named as the base class's | all slots; engine/CEngineComponent.h in 0x00B33520 |
| `CEngineSubPrimitiveRenderer`, base `CEngineComponent` | 0x012A3A28, 13 slots | 0x00B84390: one slot | all slots; engine/CEngineComponent.h |

Tables read slot by slot in Fable.exe; the functions and their order from the virtual function records of Ego_r.pdb and FableWin.pdb.''',
'''**The deleting destructors and their thunks are thin rows.** 0x00A555C0, 0x00B38D10 and 0x00B866A0 stand on 0x00A4EEC0, 0x00B33520 and 0x00B84390. The thunks 0x00A55400 (adjustor 44), 0x00B38CC0 (616) and 0x00B86510 (4) used invented classes (`CMulti_...`) and are thin rows of the same parents. Slot 0 of the second table of each class holds the thunk's address; the bytes subtract the offset of that base and jump to the deleting destructor. Ego_d.pdb has the thunks of the two renderers under these names; its thunk of `C3DAnimation2` has another offset because the debug layout is larger.''',
'''**0x00705FE0 is `CTCHeroAttachableAppearanceModifiers::HandleMessage`** (both PDBs), slot 27 of the class table; at HEAD a free function with an invented name on a local class. 0x00706E00 writes the three tables of the class with all slots (28, 5 and 5 instead of 1 each). 0x00709970, slot 0, is a thin row of it, as `??_GCTCHeroAttachableAppearanceModifiers` (both PDBs). The test of 0x00705FE0 is written again on the shared header: it checks what the old one checked (message type 3 sets the byte at +0x14, type 5 does not) and in addition a third type, a byte that is set before, that the type is asked once, and that no other byte of the object changes.''',
'''**0x0051F980 `SetSuspendAllAI` and 0x0051FA00 `SetAllBossesToBossPhase`** are private static members of CThingManager that take the vector of script variables (both PDBs). 0x0075E460 is `CTCCameraPointScriptedSpline::EditUpdateInsert` (both PDBs); at HEAD it was named `CLipSyncDataBank_0075e460::InsertSample`. The element of the camera key vector is the nested `CTCCameraPointScriptedSpline::CKeyCamera`; at HEAD a global `CKeyCamera`.''',
'''**0x006CADE0** (`std::vector<CCompositeBlendDesc>::operator=`) had the flag `/Gr` in the catalog and matches with the default flags on the shared headers (`CATALOG_EDITS.tsv`).''',
'''**0x006B4900** stores the class table 0x0125D53C (`CEnvironment`). Its local class declares all six slots by their PDB names, as engine/CEnvironment.h does; at HEAD two. Its copy of `??_GCEnvironment` is booked at 0x006B7360 (`NOHOME_BOOK.tsv`), because that row is landed under a private name.''',
'''**Headers.** All edits are add-only and off by default:

| Header (engine/) | Switch | What it does |
|---|---|---|
| CTCCameraPointScriptedSpline.h | `FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS` | declares the two constructors and `operator=` of CKeyCamera |
| CTCCameraPointScriptedSpline.h | `FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_EDITUPDATEINSERT` | declares `EditUpdateInsert` |
| CTCHeroAttachableAppearanceModifiers.h | `FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ENTRY_ACCESS` | the nested CModifierEntry can be named in explicit instances |
| CTCHeroAttachableAppearanceModifiers.h | `FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HANDLEMESSAGE` | declares the override of slot 27 |
| NGraphicAppearance_CMeshInfo.h | `FABLE_RETAIL_CMESHINFO_CTOR` | the constructor of CMeshInfo (FableWin.pdb), which retail expands |
| CTCTextureDecal.h | `FABLE_RETAIL_CTCTEXTUREDECAL_PEEKENGINEDECALS` | declares `PeekEngineDecals` (both PDBs) |
| CEngineTextureDecal_STLHelpers.h | `FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_NOINLINE` | keeps the copy constructor of `std::vector<CCompositeBlendDesc>` a call with its body in view |
| CEnginePrimitiveRenderer.h | `FABLE_RETAIL_CENGINEPRIMITIVERENDERER_VIRTUAL_MODEL` | `FrameStart`, `FrameEnd`, `GetConsoleEnableFunctionName` and the destructor |
| CEngineSubPrimitiveRenderer.h | `FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_CTOR` (landed) | the destructor is declared inside this switch now |

EQTLINE''',
'''**Two unused copies are new and equal to their homes** (`PK_DEBT.tsv`, with the landed emitters): `~CAFile` in 0x005177E0 and the copy constructor of CEngineTextureMorph in 0x00B2EF70. 0x009D31B0 gains the unused `clear()` of the tree (home 0x005795C3, a size copy).''']
DIRECTION='DIRLINE'
SIGS='SIGLINE'
OPEN='0x006CADE0 and 0x005BB346 are still bound by private names in 0x00BEE420, 0x00BEE4E0 and 0x00BEE7B0. 0x005BB346 has differing copies under its right name in 0x006CA8C0, 0x006CB390, 0x006CB470, 0x0070AEA0 and 0x00BEEA00, as at HEAD; these rows are not in the kit. 0x0086DA30 calls 0x0086D0C0 by a private name. 0x00B33B50 writes three more tables (`CEnginePrimitiveOcclusionGroupManager` 0x012A1308, `CPixelShader` 0x0129A054, `CShaderBase` 0x0129A030) with names other than the homes\', word for word as at HEAD. 0x00A0BAC0 (0x0099A2F0) and 0x009F9A50 (0x00451B4B) keep their private callee names. COPYLINE'
SUBJECT="camera keys, danger list, hero modifiers, decals and creature searches take their real names, and three classes have retail's tables, NROWS rows"
BODY='NROWS rows, seven headers with add-only edits, one catalog flag. From the hand-over of account B (B_CALLERNAMES_5). Two used copies in the decal vector that differed from Fable.exe are byte-equal now.'
