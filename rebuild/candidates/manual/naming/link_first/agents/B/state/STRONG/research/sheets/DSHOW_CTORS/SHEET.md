# DSHOW_CTORS: the two CUnknown constructors: which one is wide

## Names
- 00cacb80 ??0CUnknown@@QAE@PBDPAUIUnknown@@@Z (right at HEAD). Sources: strmbase-dxsdk-sum2004 combase.obj (vendor object on disk) has the order LoadOLEAut32, CUnknown(PBD), _GetInterface, CUnknown(PBG), NonDelegatingQueryInterface; retail has 00cacb20, 00cacb80, 00cacbe0, 00cacc80, 00caccb0. The selves are right, the callers were narrow/wide swapped.
- 00cacc80 ??0CUnknown@@QAE@PBGPAUIUnknown@@@Z (right at HEAD). Sources: strmbase-dxsdk-sum2004 combase.obj (vendor object on disk) has the order LoadOLEAut32, CUnknown(PBD), _GetInterface, CUnknown(PBG), NonDelegatingQueryInterface; retail has 00cacb20, 00cacb80, 00cacbe0, 00cacc80, 00caccb0. The selves are right, the callers were narrow/wide swapped.

## Rows to edit (9; symbols and opt-ins: rows.tsv)
- 00cab370 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00cab370.cpp): swap the object-name type of the class model to CHAR; new self = the vendor name.
- 00cac070 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00cac070.cpp): swap the object-name type of the class model to WCHAR (TCHAR of a UNICODE build); new self = the vendor name.
- 00cab770 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00cab770.cpp): swap the object-name type of the class model to CHAR; new self = the vendor name.
- 00cac300 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00cac300.cpp): swap the object-name type of the class model to WCHAR (TCHAR of a UNICODE build); new self = the vendor name.
- 00cabae0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00cabae0.cpp): swap the object-name type of the class model to CHAR; new self = the vendor name.
- 00cac570 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00cac570.cpp): swap the object-name type of the class model to WCHAR (TCHAR of a UNICODE build); new self = the vendor name.
- 00cac830 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00cac830.cpp): swap the object-name type of the class model to WCHAR (TCHAR of a UNICODE build); new self = the vendor name.
- 00cac9d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00cac9d0.cpp): swap the object-name type of the class model to WCHAR (TCHAR of a UNICODE build).
- 00caf230 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DSHOW_CTORS/src/00caf230.cpp): swap the object-name type of the class model to WCHAR (TCHAR of a UNICODE build).

## Settled: do not decide again
- Second proof: amfilter.obj order. ReleaseBuffer follows CBaseAllocator(PAD) and Alloc follows CBaseAllocator(PAG); retail 00cabb70 follows 00cabae0 and 00cac640 follows 00cac570. CDynamicOutputPin(PAD) stands right before AsynchronousBlockOutputPin, as 00cab770 does before 00cab870. vendor_signatures.tsv already has PAD / PAG / PBG for 00cab370 00cabae0 00cac070 00cac570 00cac830.
- Third: 00cac9d0, 00caf230 and 00cafce0 are TCHAR users in the vendor source and call 00cacc80; landed 00ca61d0 already calls 00cac830 with the wide name.
- All in one kit: the CBasePin rows and the CDynamicOutputPin rows bind each other. No byte can move, only pointer types of a parameter that is passed on.
- No new volatile (it is in the old text of 00cab370 and 00cac300 and stays as it is).

## Read or inferred
- Read: retail call targets of all callers (E8 scan), both vendor objects' symbol order, the sources.
- Inferred: nothing about names. Drafts not compiled.

STATUS: READY
