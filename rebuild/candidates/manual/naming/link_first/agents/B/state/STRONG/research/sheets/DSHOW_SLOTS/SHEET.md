# DSHOW_SLOTS: DirectShow base classes: five deleting destructors, four slot functions, five destructors get their own names

Settles 9 of the 10 "wrong use" rows 00ca66d0 .. 00cac170 only together with the request to A below; the 10 other homes are settled by this kit alone.
Replaces the whole sheet CBASELIST: 00ca7a20 and 00caeea0 are here, 00cb0ca0 and 00cb0f10 need no edit under the alias rule of 14:45.

## Names (every one: vendor object of dxsdk-sum2004 BaseClasses with equal bytes, and the place in retail)
- 00ca7340 ??_GCBaseRenderer, 00ca73d0 ??_GCBaseVideoRenderer, 00cabc60 ??_GCMemAllocator: slot 3 of 012bf498 / 012bf5d8 / 012bf83c; each calls the landed destructor of that class.
- 00cab750 ??_GCDynamicOutputPin: slot 3 of 012bf7a8; calls the landed destructor 00ca9690. A released it on 2026-12-22.
- 00caeea0 ~CGenericList<CDeferredCommand>: vendor ctlutil.obj; the four callers are funclets of CCmdQueue.
- 00caaf90 ??_GCEnumPins: slot 7 of 012bf69c, whose slots 0 to 6 are landed CEnumPins methods; calls 00ca7a20 = ??1CEnumPins (vendor proof in that row).
- 00ca8880 / 00ca8890 / 00ca88a0 EndOfStream / BeginFlush / EndFlush of CBaseOutputPin: slots 14 to 16 of 012bf760; the IPin order separates the three equal bodies.
- 00caa3b0 CMemAllocator::Free: slot 4 of 012bf83c, before the landed Alloc.
- 00caaac0 ??1CBaseFilter: vendor proof in the row; all three callers use the name.
- 00cacd60 ??1CBaseDispatch and 00caa6e0 ??1?$QzCComPtr@UIPinConnection@@: 13-byte twins; each has one caller, a funclet that names it.

## Rows to edit (14 sources, all in src/, NOT compiled; two thin funclets follow)
- Include rows: 00ca7340 00ca73d0 00cabc60 00caaf90 00cab750 (form of the landed 00c3cb00 and 00c08790). OPTION_S.tsv lines: 00ca7340 -> 00ca6370, 00ca73d0 -> 00ca7310, 00cabc60 -> 00caa410, 00caaf90 -> 00ca7a20, 00cab750 -> 00ca9690.
- 00ca7a20: true class on engine/CBasePin.h and engine/CBaseList.h. Compile this one first.
- 00ca8880 00ca8890 00ca88a0: member definitions on engine/CBaseOutputPin.h. 00caa3b0 00cacd60 00caa6e0 00caaac0 00caeea0: small texts, no header edit anywhere.
- Tests stay as they are (none includes its row).

## The six filter methods and the four others with "wrong uses": nothing to rename
- The rows that share their names (0121xxxx) are unwind funclets: thin include rows of the method, self = parent name by the landed form of 1,327 funclet rows in 01/21. No adjustor thunk is among them. They own no object.
- The "wrong uses" are class-table slots: 00a3b510 00a3b970 00a3bd00, 00ca61d0 00ca6370, 00ca7310 00ca7360 declare CBaseFilter with pure interface slots, so their copies of the tables say __purecall. Example: 012bf458 slot 3 to 9.
- Every slot of these tables is a landed row with its own name after this kit and A's 00a3bcd0, except slots that are vendor stubs (grade toolchain_library, 47 rows, list in vendor_stubs.tsv).
  gen_cut.py writes a table from the exe only when a library or a --loose object gives those names, and it is given none for strmbase.
- Granted by A (14:45), was a request: pass the strmbase objects (renbase, amfilter, ctlutil of tag strmbase-dxsdk-sum2004, built by gen_vendor_objs.py) as loose objects, cut down to the 47 stub names so that they do not define landed rows a second time.
  Then 012bf444 012bf458 012bf498 012bf54c 012bf560 012bf584 012bf598 012bf5d8 and the five tables of CTextureRenderer can be written, and the wrong copies go. No row edit can do it as cheaply: the alternative is one full
  header model of CBaseFilter / CBaseRenderer / CBaseVideoRenderer with the inline bodies of amfilter.h and renbase.h in seven rows.

## Read or inferred
- Read: all retail calls and pointers to the homes, the vendor bytes, table contents, sources. Inferred: that the emitted ??_G copies are the 30-byte form (they are in the unit of the vftable, speed setting), and that the class-table rule
  of A's scripts is as their text says (not run).
- Not touched: 00ca71e0, 00a3bcd0, 00ca7a10 (A_INFLIGHT); 00ca5510 (private name, alias: ?Release@CBaseInputPin@@UAGKXZ).

STATUS: READY TO TRY (compile 00ca7a20 and 00caaf90; the rest is respelling)
- 14:45 (A): one-row grants for thin ??_G: 00ca7340 of 00ca6370, 00ca73d0 of 00ca7310, 00cabc60 of 00caa410, 00caaf90 of 00ca7a20. Conditions: parent emits the 30-byte copy, 00ca7a20 = ??1CEnumPins in the same kit, OPTION_S.tsv has the lines. A gives the link the strmbase objects; the ten filter / pin rows are settled; the seven rows with pure interface slots stay as they are.
- 14:51 (A): 00cab750 of 00ca9690 granted too, under the standing permission. Facts of the five thin rows: each stands only in its destructor slot (listed above), calls the landed destructor of its class, and its parent is the row in the OPTION_S line.
