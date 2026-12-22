# DSHOW_SLOTS: DirectShow base classes: four deleting destructors, four slot functions, three destructors get their own names

Settles 9 of the 10 "wrong use" rows 00ca66d0 .. 00cac170 only together with the request to A below; the 10 other homes are settled by this kit alone.
Replaces the row 00ca7a20 of sheet CBASELIST (its other three rows stay there).

## Names (every one: vendor object of dxsdk-sum2004 BaseClasses with equal bytes, and the place in retail)
- 00ca7340 ??_GCBaseRenderer, 00ca73d0 ??_GCBaseVideoRenderer, 00cabc60 ??_GCMemAllocator: slot 3 of 012bf498 / 012bf5d8 / 012bf83c; each calls the landed destructor of that class.
- 00caaf90 ??_GCEnumPins: slot 7 of 012bf69c, whose slots 0 to 6 are landed CEnumPins methods; calls 00ca7a20 = ??1CEnumPins (vendor proof in that row).
- 00ca8880 / 00ca8890 / 00ca88a0 EndOfStream / BeginFlush / EndFlush of CBaseOutputPin: slots 14 to 16 of 012bf760; the IPin order separates the three equal bodies.
- 00caa3b0 CMemAllocator::Free: slot 4 of 012bf83c, before the landed Alloc.
- 00caaac0 ??1CBaseFilter: vendor proof in the row; all three callers use the name.
- 00cacd60 ??1CBaseDispatch and 00caa6e0 ??1?$QzCComPtr@UIPinConnection@@: 13-byte twins; each has one caller, a funclet that names it.

## Rows to edit (12 sources, all in src/, NOT compiled; two thin funclets follow)
- Include rows: 00ca7340 00ca73d0 00cabc60 00caaf90 (form of the landed 00c3cb00 and 00c08790). OPTION_S.tsv lines: 00ca7340 -> 00ca6370, 00ca73d0 -> 00ca7310, 00cabc60 -> 00caa410, 00caaf90 -> 00ca7a20.
- 00ca7a20: true class on engine/CBasePin.h and engine/CBaseList.h. Compile this one first.
- 00ca8880 00ca8890 00ca88a0: member definitions on engine/CBaseOutputPin.h. 00caa3b0 00cacd60 00caa6e0 00caaac0: small texts, no header edit anywhere.
- Tests stay as they are (none includes its row).

## The six filter methods and the four others with "wrong uses": nothing to rename
- The rows that share their names (0121xxxx) are unwind funclets: thin include rows of the method, self = parent name by the landed form of 1,327 funclet rows in 01/21. No adjustor thunk is among them. They own no object.
- The "wrong uses" are class-table slots: 00a3b510 00a3b970 00a3bd00, 00ca61d0 00ca6370, 00ca7310 00ca7360 declare CBaseFilter with pure interface slots, so their copies of the tables say __purecall. Example: 012bf458 slot 3 to 9.
- Every slot of these tables is a landed row with its own name after this kit and A's 00a3bcd0, except slots that are vendor stubs (grade toolchain_library, 47 rows, list in vendor_stubs.tsv).
  gen_cut.py writes a table from the exe only when a library or a --loose object gives those names, and it is given none for strmbase.
- **Request to A:** pass the strmbase objects (renbase, amfilter, ctlutil of tag strmbase-dxsdk-sum2004, built by gen_vendor_objs.py) as loose objects, cut down to the 47 stub names so that they do not define landed rows a second time.
  Then 012bf444 012bf458 012bf498 012bf54c 012bf560 012bf584 012bf598 012bf5d8 and the five tables of CTextureRenderer can be written, and the wrong copies go. No row edit can do it as cheaply: the alternative is one full
  header model of CBaseFilter / CBaseRenderer / CBaseVideoRenderer with the inline bodies of amfilter.h and renbase.h in seven rows.

## Read or inferred
- Read: all retail calls and pointers to the homes, the vendor bytes, table contents, sources. Inferred: that the emitted ??_G copies are the 30-byte form (they are in the unit of the vftable, speed setting), and that the class-table rule
  of A's scripts is as their text says (not run).
- Not touched: 00cab750, 00ca71e0, 00a3bcd0, 00ca7a10 (A_INFLIGHT); 00ca5510 (private name, alias: ?Release@CBaseInputPin@@UAGKXZ).

STATUS: READY TO TRY (compile 00ca7a20 and 00caaf90; the rest is respelling)
