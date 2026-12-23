# E1_OWNDTOR_1: the deleting destructors that 34 rows emit call the destructor retail calls

Built at 48b3b91d21 with `respell_batch.py prep / build --model --headers` (edits: `logs/edits.patch`). No function is renamed, no compiler flag or manifest line changes, no function byte changes. One shared header, engine/CCachedFile.h, gets two opt-ins; nothing changes in it without them.

**Problem.** Each of these rows holds a constructor (0x00A5B710: Clone) and a small local class. The object therefore also emits the class table and the deleting destructor of slot 0. The local class did not declare its destructor, so the compiler made one, and the deleting destructor called the destructor of a base class. VC7.1 marks the copy as pick-any: a link that takes it
would destroy an object without freeing its members. (RS5, group "own destructors".)

**Edit.** The class whose destructor retail calls declares it: `virtual ~X();`. For 13 actions that is CCombatActionBase, because their own destructor is compiler-generated in retail too.

**Evidence, read in Fable.exe for each row:** the table that the row's function stores, its slot 0, and the call in that deleting destructor.

| Row | deleting destructor (slot 0) | called before | calls now |
|---|---|---|---|
| 0x0045767E | 0x004576BF | `??1CParentDefClassBase@@UAE@XZ` | `??1CSpecialAbilitiesForcePushDef@@UAE@XZ` 0x004576DB |
| 0x004773F1 | 0x00477460 | `??1CParentDefClassBase@@UAE@XZ` | `??1CEngineLocalDetailLayerDef@@UAE@XZ` 0x0047747C |
| 0x00706D10 | 0x00709970 | `??1CTCBase@@UAE@XZ` | `??1CTCHeroAttachableAppearanceModifiers@@UAE@XZ` 0x00706E00 |
| 0x0071E180 | 0x007223B0 | `??1CTCBase@@UAE@XZ` | `??1CTCHeroMorph@@UAE@XZ` 0x007223D0 |
| 0x00778AE0 | 0x00778D00 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CTCFamilyMember@@UAE@XZ` 0x00778D20 |
| 0x00827040 | 0x008270C0 | `??1CBaseObject@@MAE@XZ` | `??1CScriptedMapBrush@@UAE@XZ` 0x0082E780 |
| 0x0082E600 | 0x008270C0 | `??1CBaseObject@@MAE@XZ` | `??1CScriptedMapBrush@@UAE@XZ` 0x0082E780 |
| 0x0085D370 | 0x0085ECF0 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CThingMap@NThingMap@@UAE@XZ` 0x0085D0A0 |
| 0x008B8A10 | 0x008B87C0 | `??1CCreatureActionBase@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x008C3810 | 0x008C3AF0 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x008C5410 | 0x008C5CF0 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x008CA680 | 0x008CAA00 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x008CA700 | 0x008CAA20 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x008E4A60 | 0x008E4DA0 | `??1CCreatureActionBase@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x009074C0 | 0x00907590 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x0096BF10 | 0x0096C0A0 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x0096BF90 | 0x0096C0C0 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x009771F0 | 0x009774A0 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x00977320 | 0x009774E0 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x0097CFF0 | 0x0097D150 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x0097D050 | 0x0097D170 | `??1CBaseClass@@UAE@XZ` | `??1CCombatActionBase@@UAE@XZ` 0x0062E900 |
| 0x0098AB00 | 0x0098DE90 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CShaderRenderManager@@UAE@XZ` 0x0098ABF0 |
| 0x009A7AC0 | 0x009AC870 | `??1CBaseClass@@UAE@XZ` | `??1CBankFileManager@@UAE@XZ` 0x009A7B70 |
| 0x009F8690 | 0x009F8AF0 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CGraphicBankManager@@UAE@XZ` 0x009F86C0 |
| 0x00A44E80 | 0x00A47020 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1C3DSkeletalMorph@@UAE@XZ` 0x00A44EB0 |
| 0x00A5B710 | 0x00826420 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CCachedFile@@UAE@XZ` 0x00826380 |
| 0x00A5F110 | 0x00A5F800 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CStreamingFontDataBankEntry@@UAE@XZ` 0x00A5F150 |
| 0x00A63440 | 0x00A63970 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CFontDataBankEntry@@UAE@XZ` 0x00A63480 |
| 0x00A98100 | 0x00A98450 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CDeviceIndependent@N3DPrimitive@@UAE@XZ` 0x00A98470 |
| 0x00B29720 | 0x00B29760 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CEngineLayerRenderer@@UAE@XZ` 0x00B29780 |
| 0x00B36CE0 | 0x00B37410 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CEnginePrimitiveRendererSharedData@@UAE@XZ` 0x00B36EC0 |
| 0x00BFC2E0 | 0x00BFC860 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CPatchTesselationEdgeStrip@@UAE@XZ` 0x00BFC410 |
| 0x00BFC370 | 0x00BFC860 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CPatchTesselationEdgeStrip@@UAE@XZ` 0x00BFC410 |
| 0x00B18020 | 0x00B18760 | `??1CBase@@UAE@XZ` | `??1CPSCAttractor@NParticleEngine@@UAE@XZ` 0x00B18780 |

**Two copies cured beside it.**
- 0x00778AE0 emitted its own ~CTCBase, different from the landed 0x00686830: the local CTCBase declares it now.
- 0x00A5B710 (CCachedFile::Clone) emitted a copy of CCachedFile's copy constructor that differed from the landed 0x00A5B760 in the order of three stores. It had a local class of its own; now it includes `engine/CCachedFile.h`, with the copy constructor inline behind `FABLE_RETAIL_CCACHEDFILE_COPY_CTOR_INLINE` and the destructor declared only behind `FABLE_RETAIL_CCACHEDFILE_DTOR_DECL_ONLY` (the inline one would clash with the strong home 0x00826380). Its bytes are equal, the copy is gone, and every slot of the CCachedFile table is filled.

**Measured on the 34 objects** (every function and table an object holds, against Fable.exe): the row's own function is equal in all 34; all 34 deleting destructors are equal to the one in slot 0 of retail's table and call the landed destructor of that address; no copy of a landed function differs any more.

**Not changed.** Other slots of two tables still name base functions where retail has an override: 0x00706D10 (CTCHeroAttachableAppearanceModifiers) and 0x0071E180 (CTCHeroMorph). They were so before and stand in no list for these rows. Several rows still bind constructors of vectors under local names.

**Left out of the group, with reasons.**
- 0x004E48A7 (CTCSearchableContainer): the prepared patch is wrong. It gives 0x004E3C6E the name ~CTCSearchableContainer. FableWin.pdb's tc_register.obj has ~CTCSearchableContainer, ~CTCContainerRewardHero and ~CTCContainer in a row; 0x004E3C6E is the last one: the class chain of the shared headers, compiled, gives ??1CTCContainer@@UAE@XZ equal to retail (19 bytes), and the two others are a single jump. The rows follow when ED3's header CTCContainerRewardHero.h has its constructor.
- 0x00458994 (CGlobalDef): its destructor 0x00458A4F has the wrong name @CGlobalDef_dtor@4 and is claimed by account B (K1_21).
- 87 rows of the group also stand in RS2, RS3 or PTRREF lists and go with those edits.

**Bookings (NOHOME_BOOK.tsv, 31 names).** The deleting destructors of these objects are reached through the class table, and their rows are landed under private names (X_scalar_deleting_destructor) or have no line in self_symbols.tsv. Gate step 5 asks for a retail address for such a copy: each is booked at the address in slot 0 and compared with retail there.

**Homes:** none change.

**Counts.** RS5 "own destructors": 34 of the 123 edits of ED1's rows.

**Checks.** strict leaf and strict headers 34 of 34; pre-check passed, no tracker move; kit tests 34 of 34; call targets 210 read, 0 bad (22 go through stand-in names, as before); class tables with the gate's own comparison (step 6): 12 objects OK, 22 with HEAD's verdict unchanged, none worse; strong definitions 0 clashes; pk_all 0 gained that differ, 33 booked copies graded equal, 17 unreached copies without a home listed. The names the new objects leave open are all names of landed rows; four of them (0x00778D20, 0x0085D0A0, 0x00B18780, 0x00B29780) stand only in the row's Leaf line, not in self_symbols.tsv.

**Not checked.** The behaviour tests are the landed ones, mostly models of the constructor; none calls the deleting destructor. The bytes and call targets above are the evidence.

## Landing
- Queue subject: `land: the deleting destructors that 34 rows emit call the destructor retail calls (E1_OWNDTOR_1)`
- Body: `Name-risk work, list RS5. The small class of each row now declares its destructor, so the pick-any copy of the deleting destructor no longer calls the base class's. No function byte or name changes.`
