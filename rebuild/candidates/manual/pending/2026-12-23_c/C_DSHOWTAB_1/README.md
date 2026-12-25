# C_DSHOWTAB_1: the DirectShow base classes have whole class tables

Account C link-first kit, 19 rows (13 edited, 6 unwind rows of edited parents). It cures 17 tables of A's list of faulty class tables that no other kit plans. The classes come from the DirectShow BaseClasses of the DirectX 9 SDK, Summer 2004 (dxsdk-sum2004), which the game links as strmbase. The names of all slots stand in the vendor's own objects, compiled from the unmodified sources (tools/decomp_pipeline/libsig); the landed rows cite them in their `// Vendor-proof:` lines.

- table rows: 0x00CA61D0 (CBaseRenderer constructor), 0x00CA62D0 (CBaseFilter::QueryInterface), 0x00CA7360 (CBaseVideoRenderer constructor), 0x00CAB120 (CEnumMediaTypes deleting destructor), 0x00CAB6D0 (CMediaSample deleting destructor), 0x00CAC9D0 (CMemAllocator::CreateInstance), 0x00CAFCE0 (CRendererPosPassThru constructor)
- rows whose own name a table or a table row needs: 0x00CAD300 (CMediaPosition::Invoke), 0x00CB1F20 (DeleteMediaType)
- 0x00CAC570 (the constructor of CBaseAllocator) becomes a thin row of 0x00CAC9D0: CreateInstance expands that constructor, so its file has to define it, and one constructor may not stand in two objects as a strong function. In amfilter.cpp both stand in one file as well. The file of 0x00CAC9D0 is compiled with /EHsc (its unwind row is 0x01217140), so 0x00CAC570 gets the same flag in the catalog (CATALOG_EDITS.tsv: CompilerFlags, none before, now /O2 /Oy /W3 /EHsc). Its own 130 bytes are equal with it; without it the object would hold a CreateInstance without the exception frame that Fable.exe has. For the build alone the flag stood in a local commit that was dropped; the pre-check and the gate read it from CATALOG_EDITS.tsv.
- rows that expand one of the two new classes and had a class of their own for it: 0x00CABF70 (the constructor of CEnumMediaTypes), 0x00CAC170 (CBasePin::EnumMediaTypes), 0x00CAC640 (CMemAllocator::Alloc). They stand on the shared headers now, so their copies of the two deleting destructors are the homes' own
- unwind rows that include an edited parent and are not edited themselves: 0x012169C0, 0x012169C8, 0x012169D3 (of 0x00CA61D0), 0x012170A0 (of 0x00CAC170), 0x01217100 (of 0x00CAC640), 0x01217140 (of 0x00CAC9D0)

## The class tables

| Class | Tables (slots in Fable.exe) | Row | Before | Now |
|---|---|---|---|---|
| CBaseRenderer | 0x012BF498 (45), 0x012BF458 (15), 0x012BF444 (5) | 0x00CA61D0, 0x00CA62D0 | 4 slots of 45 in the first, wrong slot names in the others | all right |
| CBaseVideoRenderer | 0x012BF5D8 (49), 0x012BF598 (15), 0x012BF584 (5), 0x012BF560 (9), 0x012BF54C (5) | 0x00CA7360 | 5 slots of 49 in the first, wrong slot names in the others | all right |
| CEnumMediaTypes | 0x012BF6BC (8) | 0x00CAB120, 0x00CABF70, 0x00CAC170 | 2 slots under a stand-in name in 0x00CAB120, right in the other two | all right |
| CMediaSample | 0x012BF6E0 (22) | 0x00CAB6D0, 0x00CAC640 | 2 slots under a stand-in name in 0x00CAB6D0, right in 0x00CAC640 | all right |
| CMemAllocator | 0x012BF83C (6), 0x012BF810 (11) | 0x00CAC9D0 | 4 of 6; the second had no fault | all right |
| CPosPassThru | 0x012BF940 (21), 0x012BF8F8 (18), 0x012BF8E4 (4) | 0x00CAFCE0 | 1, 1 and 3 slots | all right |
| CRendererPosPassThru | 0x012BF9F0 (21), 0x012BF9A8 (18), 0x012BF994 (4) | 0x00CAFCE0 | 1, 1 and 3 slots | all right |

0x00CA62D0 is an inline member of CBaseFilter (amfilter.h, the DECLARE_IUNKNOWN macro). At HEAD its row held a class body of its own and an empty CBaseRenderer constructor only to emit it, and wrote short tables with it. Now it is a thin row of 0x00CA61D0: the tables of the CBaseRenderer constructor refer to the member, so the compiler writes it in that file. The file of 0x00CA61D0 is compiled with /EHsc, so 0x00CA62D0 gets the same flag in the catalog; its 15 bytes are equal with it. 0x00CA6370, 0x00CA7310 and 0x00CAA410 also write tables of these classes; they stand outside the kit and had them right. After the kit no landed row outside it holds a faulty form of one of these tables.

Three invented tables leave the objects (VT_GONE.tsv): `CVtable_012bf6bc` and `CReleasingRoot_00cab120` of 0x00CAB120, `CBufferedReader_00cab6d0` of 0x00CAB6D0. The first and the third stood for 0x012BF6BC and 0x012BF6E0. CReleasingRoot_00cab120 was an invented base in the place of the interface IEnumMediaTypes, which has no table in Fable.exe; its only table pointer is the one at +0, which holds 0x012BF6BC.

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

## Names

| Address | Before | Now | Source |
|---|---|---|---|
| 0x00CAB120 | `??_GCVtable_012bf6bc@@UAEPAXI@Z` | `??_GCEnumMediaTypes@@UAEPAXI@Z` | vendor object of amfilter.cpp, same symbol; amfilter.h |
| 0x00CAB6D0 | `??_GCBufferedReader_00cab6d0@@UAEPAXI@Z` | `??_GCMediaSample@@UAEPAXI@Z` | vendor object of amfilter.cpp, same symbol; amfilter.h |
| 0x00CAD300 | `?Invoke@CMediaPosition@@UAGJJABU_GUID@@KGPAUDISPPARAMS@@PAUVARIANT@@PAUEXCEPINFO@@PAI@Z` | `?Invoke@CMediaPosition@@UAGJJABU_GUID@@KGPAUtagDISPPARAMS@@PAUtagVARIANT@@PAUtagEXCEPINFO@@PAI@Z` | vendor object of ctlutil.cpp, same symbol; ctlutil.h |
| 0x00CB1F20 | `?FreeComRecord_00cb1f20@@YGXPAUSComRecord_00cb1f20@@@Z` | `?DeleteMediaType@@YGXPAU_AMMediaType@@@Z` | vendor object of mtype.cpp, same symbol; mtype.h |

Fable.exe calls 0x00CB1F20 at five places. 0x00CA7E90, 0x00CA93F0 and 0x00CA9510 are landed and use the new name already, 0x00CAB6D0 gets it here, and the fifth, 0x00CA8FEE, stands in the unlanded function 0x00CA8FE0 (CMediaSample's destructor). Nothing calls 0x00CAD300 directly.

The two deleting-destructor rows expand their class's destructor, as Fable.exe does; the destructors' own copies (0x00CA7B90, 0x00CA8FE0) have no row yet.

## Headers

- new: engine/CEnumMediaTypes.h, engine/CMediaSample.h, engine/CPosPassThru.h (CMediaPosition, CPosPassThru, CRendererPosPassThru). They carry only declarations and the layouts that the rows 0x00CABF70, 0x00CAC640 and 0x00CAD680 had at HEAD.
- engine/CMemAllocator.h: opt-in `FABLE_RETAIL_CMEMALLOCATOR_CTORS` (CSampleList's constructor, CreateInstance, CreateSemaphoreW) and opt-in `FABLE_RETAIL_CMEMALLOCATOR_ALLOC` (CSampleList::Add, CBaseAllocator::NextSample, Alloc); IMemAllocator and IMemAllocatorCallbackTemp are marked FABLE_AM_NOVTABLE.
- engine/CBaseVideoRenderer.h: IQualityControl, IQualProp and IMediaSample are marked FABLE_AM_NOVTABLE; opt-in `FABLE_RETAIL_CBASEFILTER_QUERYINTERFACE_INLINE` (CBaseFilter::QueryInterface in the class, as in amfilter.h; only 0x00CA61D0 sets it).

FABLE_AM_NOVTABLE is empty unless a row sets FABLE_RETAIL_STRMBASE_TABLES, as before. In the SDK these interfaces are declared so that no table is written for them (the vendor's objects have none).

The three implicit destructors ~CMediaPosition, ~CPosPassThru and ~CRendererPosPassThru are declared in engine/CPosPassThru.h because Fable.exe calls their copies 0x00CAEFB0, 0x00CAF070 and 0x00CAFD90 from the deleting destructors.

The new headers and the two /EHsc lines stood in one local commit for the build only, never pushed; the pre-check and the gate read them from the kit. Four of the rows get their own self line for the first time although their unwind rows carry it already: SELF_MULTI_OK.tsv names them (0x00CA61D0, 0x00CAC170, 0x00CAC640, 0x00CAC9D0).

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py and vtown.py read the tables of each object against Fable.exe, slot by slot. slot0.py read the name of slot 0's home for every table: every home is the deleting destructor or, for the DirectShow tables, QueryInterface or NonDelegatingQueryInterface (the first slot of an IUnknown table) under its vendor name.
- **Copies that the rows use.** usedcopies.py compared every pick-any copy in the objects of the kit with Fable.exe (masked bytes and length): no used copy differs from its home. The two deleting destructors `??_GCPosPassThru` and `??_GCRendererPosPassThru` (30 bytes each) have no row; the adjustor thunks 0x00CAFCB0 and 0x00CAFD60 (slot 3 of 0x012BF8E4 and 0x012BF994) use them. A seeded comparison of eight rows with HEAD (stagecheck.sh) found no new differing copy.
- **Copies outside the kit (step 6b).** 11 self lines are new, 191 landed objects were read, 5 of them hold an identical pick-any copy; 0 clashes, 0 outside copies that differ.
- **Selection change (step 7d).** 19 rows measured, 0 changed. 0x00CA62D0 stays pick-any as an inline member of the class, which is why it is a thin row.
- **Tests.** The tests of all 88 rows that the build touched pass (kit_tests.py), the 19 rows of the kit included. No test was dropped or changed in its subject.
- **Rows that include the headers or a changed source (--headers).** 172 landed rows include one of the 14 headers and sources (the file list of --headers). 87 of their objects differ, all by relocation names or by copies of these classes; they joined the build, every one is still equal to Fable.exe, and their source files are not changed. Gate step 4b (hdreq.py) compared the preprocessor output of the landed rows that can reach the headers with the switches off.
- **Local models.** local_models.py: no new local class, no STOP line.

**Names closed.** In the tracker 0x00CAB120, 0x00CAB6D0 and 0x00CB1F20 go to agree_std, the table 0x012BF6BC to agree_unverified and the table 0x012BF6E0 to agree_descriptive. The two deleting destructors no longer have stand-in names.

**NONAME lines** (calls to a name without a home, in the objects of the rows): AddRef and Release of CBaseFilter (0x00CA62E0, 0x00CA62F0), CBaseVideoRenderer (0x00A3BD10, 0x00A3BD20) and CPosPassThru (0x00CAFC50, 0x00CAFC60). The calls stand in the adjustor thunks of 22 objects; these forwarders have no row, as at HEAD. No other line.

**Signature check** (pdb_sig_check.py): 0 names have another signature in a PDB.

**LEFT.tsv.** Empty.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 52567dff2d; stage sha a2b671ad58e1d524a07650551d3a3ef3095b97df.

## Landing

- Queue subject: land: the DirectShow base classes have whole class tables
- Body: 19 rows. 17 class tables of the renderer, media sample, allocator and seeking classes have all their slots under the vendor's names. Three new shared headers hold the classes; two existing ones change only for rows that set the DirectShow table switch. Four functions get the names of the vendor's objects, among them DeleteMediaType.
