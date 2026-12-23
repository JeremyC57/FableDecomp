# B_DSHOW_2: the DirectShow base classes get one model, and their class tables, slot functions and destructors their SDK names

Account B link-first kit (B4; sheets DSHOW_SLOTS and DSHOW_MODEL). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_DSHOW_2.tsv`, `logs/HAND.tsv`, `logs/edits_1.patch`, `logs/edits_2.patch`).
Built at __BASE__, with the new header files as one local commit in the builder's own clone. Gated at __GATED__. B_DSHOW_1 and 0x00CA7200 (~CRendererInputPin, a vendor-library row) have landed before it.

58 rows: 43 change, 14 get comment lines only, 1 gets a self line only.

**For the review first: seven library rows whose own class model moves into the shared headers.** 0x00CA6170, 0x00CA6180, 0x00CA6190, 0x00CAA720, 0x00CAA730, 0x00CAA740 and 0x00CAA770 are adjustor thunks, landed as hand-written C++ with a Vendor-proof line. Their comments quote the owner's answer of 2026-11-08, "Keep, label as library" (EXTRA_RULES.md).
Each modelled the pin classes itself, with an empty destructor written only to make the compiler emit the class tables. Now that the kit names the real destructors 0x00CA7200, 0x00CA71E0, 0x00CA9690 and 0x00CAB750, those stand-ins would be differing copies of them. The rows therefore include the unit that emits their thunk (Option S): the first three 0x00CA4F40, the other four 0x00CA9690.
- They stay landed as hand-written C++ with their grade, Vendor-proof line and library label. None becomes a stub. The owner's quote, Identity and Shape lines stay; the Shape line names the function that is now defined in the unit.
- The model stays readable in engine/CRendererInputPin.h, engine/CBasePin.h, engine/CBaseOutputPin.h, engine/CDynamicOutputPin.h, engine/CBaseVideoRenderer.h, engine/CEnumPins.h and engine/CMemAllocator.h. The seven texts (two models, one for each parent) were compared with them. What the models had and the headers did not, all added as comments:

| What the removed models had | Where it stands now |
|---|---|
| slot numbers and parameter names of IPin (3 to 17) | engine/CBasePin.h |
| CBasePin: the offsets of its bases and 14 members, slot numbers 4 to 13 | engine/CBasePin.h |
| CBasePin: AttemptConnection, TryMediaTypes and AgreeMediaType with addresses, the small inline members, E_NOTIMPL from QueryInternalConnections | engine/CBasePin.h, note above the class |
| slots of IEnumMediaTypes; addresses of six CMediaType and media-type functions | the same note |
| CBaseOutputPin: two member offsets, slot numbers and parameter names 14 to 22 | engine/CBaseOutputPin.h |
| slot numbers of IEnumPins | engine/CEnumPins.h |
| CDynamicOutputPin: slots 23 to 25, Block's slot and parameters, member offsets by name, eight more member functions (six protected, five of them with addresses) | the row 0x00CA9690; this kit does not change engine/CDynamicOutputPin.h |

- The seven Vendor-proof claims were proven again with lib_verify.py on the new texts: `logs/thunk_verify.txt`, seven MATCH.
- The COMDAT of each thunk in the row's HEAD object was compared with the one in the parent's new object, and with the one in the row's own new object: selection (pick-any on both sides), size, bytes and relocation are equal in all 14 comparisons, `logs/thunk_comdat.txt`.
- One thing was not carried over: the old text gave m_pRenderer the offset +0x110. Retail has it at +0xD8 (0x00CA7210 reads it at +0x40 of the IMemInputPin part, which is at +0x98), as the header says.
- To take the seven rows out again: drop their lines from FILES.tsv, OWNERS.tsv, OPTION_S.tsv, CATALOG_EDITS.tsv and SELF_SYMBOLS.tsv, and book their seven names in NOHOME_BOOK.tsv like the other thunks. No other row depends on them.

**What was wrong.** The deleting destructors of six DirectShow classes are landed under made-up names, so the class tables that use the library's names find no definition. Their rows modelled the classes locally and incompletely: the tables in their objects held pure functions, or fewer slots, where retail has functions.

**Where the names come from.** The vendor objects renbase.obj and amfilter.obj (BaseClasses of the DirectX SDK Summer 2004) hold the same tables with the same slot counts as retail; slot k there names slot k here. CTextureRenderer is the game's own class (RTTI): 45 of its 49 slots are those of CBaseVideoRenderer.

| Class | Tables | Rows of the kit |
|---|---|---|
| CBaseRenderer | 0x012BF498 (45 slots) 0x012BF458 (15) 0x012BF444 (5) | 0x00CA6370 0x00CA7340 0x00CA6620 0x00CA6A30 |
| CBaseVideoRenderer | 0x012BF5D8 (49) 0x012BF598 (15) 0x012BF584 (5) 0x012BF560 (9) 0x012BF54C (5) | 0x00CA7310 0x00CA73D0 0x00CA6080 |
| CTextureRenderer | 0x0129D08C (49) 0x0129D04C (15) 0x0129D030 (5) 0x0129D008 (9) 0x0129CFF0 (5) | 0x00A3B970 0x00A3BDC0 0x00A3B5F0 |
| CEnumPins | 0x012BF69C (8) | 0x00CA7A20 0x00CAAF90 0x00CABE00 |
| CDynamicOutputPin | 0x012BF7A8 (26) 0x012BF760 (18) 0x012BF748 (5) 0x012BF738 (4) | 0x00CA9690 0x00CAB750 |
| CMemAllocator | 0x012BF83C (6) 0x012BF810 (11) | 0x00CAA410 0x00CABC60 0x00CAA290 |
| CRendererInputPin | 0x012BF408 (15) 0x012BF3C0 (18) 0x012BF3AC (5) 0x012BF388 (9) | 0x00CA4F40 0x00CA71E0 |
| the bases (AM_NOVTABLE, no table in retail) | | CBaseFilter 0x00CAAAC0 0x00CA7620 0x00CA77F0; CBasePin 0x00CA8420 0x00CA8590; CBaseInputPin 0x00CAC260 0x00CA53C0 0x00CA53F0 0x00CA5510 0x00CA8E70 0x00CA8EC0; CBaseAllocator 0x00CA9EC0 |

Every table in every object of the kit is OK slot by slot (`logs/vtgate2.txt`).

**Why one kit.** 36 rows with a change, 14 with comment lines only and 7 owners whose source does not change. Slot 7 of the renderer tables, GetPin 0x00CA6A30, calls the constructor of CRendererInputPin 0x00CA4F40, whose own IPin table shares 0x00CA8420 with CDynamicOutputPin's. The two groups need each other.

**Moved bindings** (the BINDING_BY_KIT lines). 0x012BF69C is bound at HEAD as ??_7CTCGraphicAppearanceAnimatedMesh_00ca7a20 and ??_7CVsyncCallbackTimer_00cabe00, now ??_7CEnumPins@@6B@; stored at 0x00CA7A3D and 0x00CABE29. 0x012BF408, 0x012BF3C0, 0x012BF3AC and 0x012BF388 are bound at HEAD as the four tables of CEnginePrimitiveTypeInfoOwned_00ca4f40, now those of CRendererInputPin; stored by the constructor at 0x00CA4F67, 0x00CA4F6D, 0x00CA4F74 and 0x00CA4F7B.

**Shared headers.** One opt-in, FABLE_RETAIL_STRMBASE_TABLES, off by default: the interface overrides of the filter and pin classes, the SDK's tag names in their signatures (_FilterInfo, _FilterState, _AMOVIESETUP_FILTER) and `novtable` on the abstract bases and interfaces. It is in engine/CBaseVideoRenderer.h, CTextureRenderer.h, CBasePin.h and CBaseOutputPin.h; without it their text preprocesses as before. It sets FABLE_RETAIL_CBASEVIDEORENDERER_SETUP_TAG of 0x00A3BCD0.
Three new headers: engine/CEnumPins.h, engine/CMemAllocator.h (with CBaseAllocator) and engine/CRendererInputPin.h (with CBaseInputPin). The slot rows now use these headers instead of row-local copies of the library's classes.

**Local declarations that stay** (REVIEW lines of `logs/local_models.log`). 0x00CA6370 keeps the empty interfaces IMediaSeeking, IDispatch and IMediaPosition, which give CPosPassThru its layout for the first delete; no header has them, and they were there at HEAD. 0x00CA77F0 defines the vendor's struct _FilterInfo and its member type IFilterGraph; the shared header only declares both by name, and no other row reads their members.

**CBasePin or CBaseInputPin.** 0x00CA53C0 QueryInterface and 0x00CA53F0 AddRef were landed as CBasePin's. The only reference to each in the file is its slot in CRendererInputPin's IPin table 0x012BF3C0, where the vendor object has CBaseInputPin's functions, and the landed thunks 0x00CA6170 to 0x00CA6190 of CBaseInputPin jump there. CDynamicOutputPin has three of its own (0x00CA96F0 to 0x00CA9710). 0x00CA5510 beside them is CBaseInputPin::Release. All three are inline in the vendor's amfilter.h (DECLARE_IUNKNOWN), and three landed thunk rows already emit equal pick-any copies of them; they are now emitted by the unit that stores the table, as in retail.

**One old name for two functions.** At HEAD ??1CMember_00ca7a20 stood for two retail functions: the destructor 0x00CA7A20 calls 0x00CB1890, ~CBaseList; its funclet 0x01216C00 jumps to 0x00CA7A10, ~CGenericList<CBasePin>. The row now names each. LEAFEQ.tsv can give one new name per old one, so the line of 0x01216C00 has ~CBaseList, which the parent's body needs. The funclet's own call has its line in LEAFEQ_SITE.tsv: 0x01216C00, section 1 (.text$x), offset 7, ??1CMember_00ca7a20@@QAE@XZ to ??1?$CGenericList@VCBasePin@@@@QAE@XZ. The funclet rows 0x01216AD0 and 0x01216AD8 have a line for the funclet's own callee, ??1CSectionLock_00ca6a30 to ??1CAutoLock (0x00CA48C0).

**The lock's destructor (0x00CA48C0) and 0x00CA98E0.** 0x00CA48C0 was landed as ~CScopedSectionLock, a descriptive name; its own vendor proof says ??1CAutoLock@@QAE@XZ. Nothing but unwind funclets jumps to it. Two of the kit's funclets, 0x01216AD0 and 0x01216AD8, name it ~CAutoLock, and the funclet 0x01216D00 named it ~CAutoLock_00ca98e0, so the address would have had three names.
0x00CA48C0 now includes 0x00CA6A30, whose object emits it (Option S, as the constructor 0x00CA48A0 does with 0x00CA7210). It keeps its Leaf, Retail, Vendor-proof, Library and Identity lines and its grade; `logs/lib_verify_00ca48c0.txt` proves the vendor claim again. It goes from strong to pick-any.
0x00CA98E0, CDynamicOutputPin::StartUsingOutputPin, had local models of the class and of the lock. It uses engine/CDynamicOutputPin.h as that header is. Its call to 0x00CB0BC0 gets the vendor object's name, ?AmGetLastErrorToHResult@@YGJXZ, instead of LastErrorToHResult_00ca98e0. The row 0x00CB0BC0 itself is landed as _AmGetLastErrorToHResult@0 and is not in this kit (see Left). 0x01216D00 includes 0x00CA98E0 and gets comment lines only.
One funclet still uses the old name: 0x012172C0, of 0x00CAF820 (see Left).

**Self lines of five funclet rows.** 0x01216AD0, 0x01216AD8, 0x01216C00, 0x01216E60 and 0x01217020 had the old names of their parents in self_symbols.tsv; the lines get the parents' new names (SELF_SYMBOLS.tsv). SELF_MULTI_OK.tsv names these pairs of a function and its funclets, and 0x00CA7210 with its two. SELF_MULTI_OK.tsv has one entry for each of five names that stand at more than one address:
- ?GetPin@CBaseRenderer@@UAEPAVCBasePin@@H@Z: 0x00CA6A30 is the function, 0x01216AD0 and 0x01216AD8 its unwind funclets.
- ??1CEnumPins@@UAE@XZ: 0x00CA7A20 is the function, 0x01216C00 its funclet.
- ??1CBaseFilter@@UAE@XZ: 0x00CAAAC0 is the function, 0x01216E60 its funclet.
- ??0CEnumPins@@QAE@PAVCBaseFilter@@PAV0@@Z: 0x00CABE00 is the function, 0x01217020 its funclet.
- ?Receive@CRendererInputPin@@UAGJPAUIMediaSample@@@Z: 0x00CA7210 is the function, which had no self line; 0x01216B80 and 0x01216B88 are its funclets and carry the name at HEAD.
The reason is the same for all: a funclet row only includes the source of its function and is graded in that object, so its self is the function's name. At HEAD both rows of each pair share the old name, except 0x00CA7210. A funclet row makes no binding at its own address.

**Compiler flags** (twenty changes in CATALOG_EDITS.tsv, all to /EHsc, the flag of the vendor's own build).

| Row | What retail shows |
|---|---|
| 0x00CA4F40, 0x00CA71E0 | 0x00CA71E0 calls the destructor 0x00CA7200; only with /EHsc does the compiler keep that call instead of expanding it |
| 0x00CA53C0, 0x00CA53F0, 0x00CA5510, 0x00CA6170, 0x00CA6180, 0x00CA6190 | nothing in their own bytes (no EH frame); they are emitted by the unit of 0x00CA4F40 and compiled as it is |
| 0x00CA48A0 | nothing in its own bytes; it is emitted by the unit of the landed 0x00CA7210, which has an EH frame in retail and /EHsc at HEAD |
| 0x00CA48C0 | nothing in its own bytes; only unwind funclets call it, and the compiler writes those only with /EHsc |
| 0x00CA7310, 0x00CA7340, 0x00CA73D0, 0x00CAAF90, 0x00CAB750, 0x00CABC60, 0x00CAA720, 0x00CAA730, 0x00CAA740, 0x00CAA770 | nothing in their own bytes; they belong to the units of 0x00CA6370, 0x00CA7A20, 0x00CA9690 and 0x00CAA410, whose destructors have an EH frame in retail |

**Include rows (Option S, OPTION_S.tsv).** 0x00CA53C0, 0x00CA53F0, 0x00CA5510 and the thunks 0x00CA6170, 0x00CA6180 and 0x00CA6190 include 0x00CA4F40; the thunks 0x00CAA720, 0x00CAA730, 0x00CAA740 and 0x00CAA770 include 0x00CA9690. 0x00A3BD00 CBaseVideoRenderer::QueryInterface includes 0x00A3B970; its own model of the library's classes goes. HEAD's object emits ??_7CUnknown@@6B@, which retail never had (PHANTOM_TABLES.tsv); the new object does not: `logs/vtgate2.txt` shows for this row the five tables of CTextureRenderer, all OK, and none of CUnknown. VT_ACCEPT.tsv has no line. 0x00CA48A0 CAutoLock's constructor includes 0x00CA7210, its only caller in retail, whose object already emits it; this turns a strong copy into the pick-any one of the vendor's inline function, so that the copy in GetPin 0x00CA6A30 no longer meets a strong definition.
Seven deleting destructors include the unit that stores their class's table: 0x00A3BDC0 of 0x00A3B970, 0x00CA71E0 of 0x00CA4F40, 0x00CA7340 of 0x00CA6370, 0x00CA73D0 of 0x00CA7310, 0x00CAAF90 of 0x00CA7A20, 0x00CAB750 of 0x00CA9690, 0x00CABC60 of 0x00CAA410. Each stands only in the destructor slot of its class's table.

**Comment lines only (14 rows).** The unwind funclets that include a changed row: 0x012169F0, 0x012169F8, 0x01216A03, 0x01216A0E, 0x01216A19, 0x01216A24 and 0x01216A32 (0x00CA6370), 0x01216AD0 and 0x01216AD8 (0x00CA6A30), 0x01216C00 (0x00CA7A20), 0x01216DC0 (0x00CAA410), 0x01216E60 (0x00CAAAC0), 0x01217020 (0x00CABE00), 0x01216D00 (0x00CA98E0). Their objects change with the parent, so they are owner rows; their text gets a `// Leaf:` and a `// Flags:` line, as 0x01216230 has, and nothing else.

**Landed rows without a self line (9).** The class tables name adjustor thunks and forwarders of the inline IUnknown functions. 0x00CA6170, 0x00CA6180, 0x00CA6190, 0x00CAA720, 0x00CAA730, 0x00CAA740 and 0x00CAA770 are landed under exactly these names, but self_symbols.tsv has no line for them; they get it here. 0x00A3BD00 gets its line too. 0x00CA7210 (CRendererInputPin::Receive) joins as an owner for its line only: without it, the copy in 0x00CA48A0 is compared with the two unwind funclets that carry the same name. Its source does not change (HDR_AS_HEAD.txt: it models the classes itself, as at HEAD). Two sources for each name of a thunk, the Vendor-proof line of the row (the thunk in renbase.obj or amfilter.obj, equal bytes) and its slot in retail:

| Rows | Slots | Thunk, read in the exe |
|---|---|---|
| 0x00CA6170, 0x00CA6180, 0x00CA6190 | 0, 1, 2 of CRendererInputPin's IQualityControl table 0x012BF3AC | this -4, jump to 0x00CA53C0, 0x00CA53F0, 0x00CA5510 |
| 0x00CAA720, 0x00CAA730, 0x00CAA740 | 0, 1, 2 of CDynamicOutputPin's IQualityControl table 0x012BF748 | this -4, jump to 0x00CA96F0, 0x00CA9700, 0x00CA9710 |
| 0x00CAA770 | 2 of its IPinFlowControl table 0x012BF738 | this -148, jump to 0x00CA9710 |

**Bookings (NOHOME_BOOK.tsv, 19 lines).** The other thunks and forwarders are vendor-library rows, which have no compiled object. Each line has the address, the class table and slot that hold it, and the jump target read in the exe: every thunk goes to the function its name says.

**Copies.** `logs/copies.txt` (kit rows) and `logs/strongdef.log` (landed rows that emit one of the new names, step 6b). `DIFFCOPY_OK.txt` names the one outside copy that differs, ??_GCTextureRenderer in 0x00A3B510. Its body would run only the base destructor. No code calls it; the class table of that object reaches it. The home 0x00A3BDC0 is at catalog position 7689 and the copy at 33115, so a link in catalog order keeps the home's body. The row is not in this kit (see Left).

**Left.** 0x00A3B510, the constructor of CTextureRenderer: its own model of the class declares no destructor, so its copy of ??_GCTextureRenderer destroys only the base part. If a link took that copy instead of the home's, the texture renderer would be destroyed without ~CTextureRenderer. One declaration in the row's model makes the copy equal to the home and leaves the constructor's bytes as they are (tried, not in this kit).
0x00CB0BC0, AmGetLastErrorToHResult: landed as extern "C", while its vendor proof has the C++ name. Seven more landed rows call it under two other spellings. All of them go into the next DirectShow kit.
0x00CAF820, landed as CLockedUpdater_00caf820::Set: its vendor proof is CCmdQueue::Run (ctlutil.cpp). It has a local lock class CScopedSectionLock, so its funclet 0x012172C0 binds 0x00CA48C0 under that old name. The class has no shared header yet; it goes into the next DirectShow kit too.

**Old names in the text of other rows (RESIDUAL_OK.tsv).** The old names of 0x00CA8590 and 0x00CA8EC0 were T::Get, a text that 23 landed rows outside the kit have too. The objects of all 23 were compiled: none contains either symbol (`logs/residual_get.txt`), and reloc_bindings.tsv has no line for them.

**Homes that change from strong to pick-any.** Deleting destructors are the compiler's own, and the five others are inline in the vendor's headers: pick-any COMDATs in retail.
Homes: 0x00CA48A0, 0x00CA48C0, 0x00CA53C0, 0x00CA53F0, 0x00CA5510, 0x00A3BDC0, 0x00CA71E0, 0x00CA7340, 0x00CA73D0, 0x00CAAF90, 0x00CAB750, 0x00CABC60.

**Link order.** The deleting destructors are in LINK_BREAKING_OPEN. The other rows are here because the class-table check reads every slot by the name of the row at its address, or because they call one of the renamed functions.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object.

**Tests.** `logs/kit_tests.log`. **Moves.** EXPECTED_MOVES.tsv (58).

## Landing

- Queue subject: land: B_DSHOW_2, the DirectShow base classes share one model and their class tables, slot functions and destructors get their SDK names
- Body: 58 rows, 14 of them comment lines only and 1 with a self line only. Seven deleting destructors close open table slots; 24 class tables now equal retail slot by slot.
