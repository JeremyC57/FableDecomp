# DSHOW_MODEL: class tables of the DirectShow base classes, for B_DSHOW_2

20 retail tables, 309 slots, every slot in tables.tsv. Rows and claims: rows.tsv. Drafts: src/. Headers: include/engine/. All of it as one patch: edits.patch (dry run clean).

## Result
- COMPILED: the ten rows and three parents (00ca6370, 00ca9690, 00a3b970) on the draft headers. Every leaf equals retail (12 RELOCATION_MATCH, 00a3bd00 MATCH). 91 copies of slot functions, thunks and parent bodies in the 13 objects equal their retail address. The ten funclet blocks of 00ca6370, 00caa410, 00caaac0 and 00ca7a20 equal retail.
- COMPILED: vtgate2 says OK for every table of all 13 objects (40 of 40) once three things are given: the draft headers, the gate change below, and the new names of the slot rows. The names were given as a trial list; the rows that must carry them are not landed.
- vtbetter: nine of the ten rows pass. 00a3bd00 stops on one line (open point 1).

## Where the right names come from
- READ: the vendor objects renbase.obj and amfilter.obj (dxsdk-sum2004, /opt/fable_lane/thirdparty/obj) hold the same tables under the same symbols with the same slot counts as retail. Slot k there names slot k here. tables.tsv also marks where the vendor function has a byte proof at that address.
- CTextureRenderer is the game's class: its table has 49 slots; 45 are those of CBaseVideoRenderer, four are its own (3, 36, 43, 44; RTTI, landed rows).
- CUnknown, CBaseFilter, CBasePin, CBaseOutputPin and CBaseAllocator are AM_NOVTABLE: no table of their own in retail or in the vendor objects.

## Per class
| Class | Tables | Header | What was wrong |
|---|---|---|---|
| CBaseRenderer | 012bf498 (45) 012bf458 (15) 012bf444 (5) | CBaseVideoRenderer.h | row-local model without the overrides |
| CBaseVideoRenderer | 012bf5d8 (49) 012bf598 (15) 012bf584 (5) 012bf560 (9) 012bf54c (5) | CBaseVideoRenderer.h | the same |
| CTextureRenderer | 0129d08c (49) 0129d04c (15) 0129d030 (5) 0129d008 (9) 0129cff0 (5) | CTextureRenderer.h | the same |
| CEnumPins | 012bf69c (8) | none: draft CEnumPins.h | table name not bound (BINDINGS.tsv) |
| CDynamicOutputPin | 012bf7a8 (26) 012bf760 (18) 012bf748 (5) 012bf738 (4) | CDynamicOutputPin.h, CBasePin.h, CBaseOutputPin.h: already complete | row-local model without the overrides |
| CMemAllocator | 012bf83c (6) 012bf810 (11) | none: draft CMemAllocator.h (with CBaseAllocator) | the same; its CUnknown table lacked Free and Alloc |

## What must change
1. Headers. One new opt-in, FABLE_RETAIL_STRMBASE_TABLES: the interface overrides, the SDK tag names (_FilterInfo, _FilterState, _AMOVIESETUP_FILTER) and novtable on the abstract bases. Without the opt-in nothing changes: all 163 row sources that name one of these headers directly, or CVideoSys.h, CSystemManager.h or CBaseMediaFilter.h, preprocess to the same text before and after.
2. Gate. 30 slot addresses are Vendor-library rows. They have the right name in their proof line but no Leaf line, and vtgate2 reads only the latter. gate_vtgate2.diff (3 lines) reads both. No row needs a claim for these. Result is the same as giving the 30 names by hand.
3. Twelve landed slot rows need another name: 00a3b5f0 00a3bcd0 00a3bdc0 00ca6080 00ca6620 00ca6a30 00ca7620 00ca77f0 00ca8420 00ca8590 00ca9ec0 00caa290. No direct call or jump goes to any of them, no landed row binds them; only the tables hold them. Drafts in src/ are INFERRED, not compiled (outside the permission given). For 00a3bdc0 the function itself is proven: the copy in 00a3b970's object equals retail.
4. Four more slot names are B4's (B_DSHOW_1, src/ unchanged): 00ca8880 00ca8890 00ca88a0 00caa3b0. They must be in the same or an earlier kit.
5. Flags: 00ca7310 00ca7340 00ca73d0 00caaf90 00cab750 00cabc60 get /EHsc (B4's list). 00a3bd00 stays without.
6. 00a3bd00 becomes an include row of 00a3b970 (as the deleting destructors are): the three IUnknown forwarders are inline in renbase.h and stand in the CTextureRenderer unit. 00a3bdc0 the same.

## Open
1. 00a3bd00: HEAD's object holds ??_7CUnknown@@6B@, a table that retail does not have. It is gone now, and vtbetter asks for a row that emits it; there is none. Needs a decision on the gate.
2. 00a3bcd0 is on account A's in-flight list. Without its new name slot 8 stays wrong in four of the ten rows (00ca7340 00ca73d0 00ca7310 00a3bd00) and in the parents 00ca6370 and 00a3b970.
3. 00ca6a30 calls 00ca4f40, landed under a made-up class; its vendor name is ??0CRendererInputPin@@QAE@PAVCBaseRenderer@@PAJPBG@Z. The draft binds that name; the row should follow.
4. 00cabe00 (constructor of CEnumPins) still names 012bf69c by a made-up class.
5. 00ca7d60, 00caa750 and 00caa760 are LIBRARY_MISMATCH in self_symbols.tsv, with an undecorated name. Vendor line and vendor table agree on the name; why the status differs was not looked into.
6. 00a3b510 (constructor of CTextureRenderer) and the other rows with row-local models of these classes were not checked.
7. Not run: kit gates, tests of the changed rows (the tests are stand-alone models and include no row source), the funclet rows as rows.

STATUS: ready for B_DSHOW_2 with the claims in rows.tsv.
CHECKED AT 0b6fa7be943a8576a9299a84469aabc7be996d7c
