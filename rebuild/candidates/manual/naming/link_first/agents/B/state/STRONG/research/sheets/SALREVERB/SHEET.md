# SALREVERB: class CSalOpenALReverb, vftable 012bedf4, all eight slots in one kit

Ten rows: the four of B7 (moved here from CODA_DTORS) and six slot rows. Slot 5 (00c71870) is landed and needs no edit. One header patch (engine/CSalOpenALReverb.h, the same as B7's).

## The table (SDK = GameCODA 2.10 CODAApi.lib, the table ??_7CSalOpenALReverb@@6B@ of SalOpenALReverb.obj)
| slot | row | present self | right name | evidence |
|---|---|---|---|---|
| 0 | 00c71cd0 | ?CLandscapeBackgroundPatch_vector_deleting_destructor@@.. | ??_GCSalOpenALReverb@@UAEPAXI@Z | calls 00c71cf0 and 00c3c370, read in the exe |
| 1 | 00c71730 | ?SetFlagReturnZero_00c71730@CClass_00c71730@@QAEJJ@Z | ?Create@CSalOpenALReverb@@UAEHPAVCSalPlatform@@@Z | SDK body the same, flag at +C there |
| 2 | 00c71820 | ?DisableReverb@CAudioContextEAX@@UAEXXZ | ?Release@CSalOpenALReverb@@UAEXXZ | SDK body the same (69 bytes), flag at +C there |
| 3 | 00c6ac10 | ?ReturnFalse_00c6ac10@T@@QAE_NXZ | ?IsSoftware@CSalReverb@@UBE_NXZ | SDK table holds this name; 32c0c3 |
| 4 | 00c540e0 | ?DoNothing_00c540e0@T@@QAEXH@Z | ?AddSwInput@CSalReverb@@UAEXPBH@Z | SDK table holds this name; c20400 |
| 5 | 00c71870 | ?Update@CSalOpenALReverb@@UAEXPBVCCodaEnvironment@@@Z | same | landed |
| 6 | 00c71740 | ?DoNothing_00c71740@T@@QAEXXZ | ?Process@CSalOpenALReverb@@UAEXXZ | SDK table; body c3 |
| 7 | 00c71750 | ?WriteOutput@CAudioContextEAX@@QAEXPAF@Z | ?GetFrame@CSalOpenALReverb@@UAEXPAF@Z | SDK's last slot; the body differs (the SDK copies without clamping) |
- The SDK table is longer (CCodaObject's Is.. slots, five MixSource / MixFrameClear slots) and has Release before Create. Retail has Create first: the two bodies cannot be confused.
- 00c71cf0 ??1CSalOpenALReverb is not a symbol of the SDK library (implicit there): the name follows from the class of the table it stores.
- Object of B7's 00c71710.cpp: its table holds exactly the right names above, in this order.

## Slots 3 and 4 are inherited, 6 is not
- Not folded by the linker: the SDK's tables of CSalReverb, CSalBaseReverb and CSalOpenALReverb all name IsSoftware@CSalReverb, and those three plus CSalSwReverb name AddSwInput@CSalReverb. Retail also keeps equal bodies apart (00c540e0 and 00c540f0; 00c6ac00 and 00c71740).
- Constructors: 00c71710 calls 00c6ad70, which stores 012b95c4 (CSalBaseReverb), then stores 012bedf4. 00c54090 also calls 00c6ad70 first, then 012b89c8 (CSalSwReverb). 012b95a8 is CSalReverb.
- The header is right already: CSalOpenALReverb does not declare them. Process is pure in both base tables, so 00c71740 is the class's own.

## Tables outside this kit
All of 012b95a8 (CSalReverb), 012b95c4 (CSalBaseReverb), 012b89c8 (CSalSwReverb) is outside, except their slots 3 and 4. No landed object emits a table that names the present names of slots 3 and 4, so nothing breaks there. Names for later:
- 00c6ac30 ??_GCSalReverb, 00c6abf0 ?Create@CSalReverb@@UAEHPAVCSalPlatform@@@Z, 00c6ac00 ?Release@CSalReverb@@UAEXXZ, 00c6ad90 ??_GCSalBaseReverb, 00c540f0 ?GetFrame@CSalBaseReverb@@UAEXPAF@Z, 00c54100 ?IsSoftware@CSalSwReverb@@UBE_NXZ.

## Users of the present names
None in any landed object but the rows themselves. The exe refers to the six slot rows only from these tables (the word at 00c224b3 that equals 00c71820 is the middle of an instruction).

## Build
1. header.patch, then the ten sources. No slot row has a constructor or destructor, so none emits a table. None of the six tests includes its row source: no test edit.
2. tables.tsv: the binding of ??0CSalBaseReverb to 00c6ad70 is required.
3. No RTTI: VT record from 00c71710's object.
- 00c71750: only the element type of the mix pointer changes (int, was long). If the bytes change, hand it back; the other nine then wait, because the table needs slot 7.

## Read or inferred
- Read: both tables, all bodies, all call targets, B7's objects. The four B7 rows were compiled by B7.
- Inferred: the six slot drafts keep their bytes; name of slot 7 by position. Claims: all rows for B (message of today).

STATUS: READY TO TRY (compile the six slot rows; 00c71750 and 00c71820 are the only ones with real code)
WISH OF A (15:50, main agrees): slots 3 and 4 are members of CSalReverb. They stand on ONE shared CSalReverb class that later rows of the tables 012b95a8 (CSalReverb), 012b95c4 (CSalBaseReverb) and 012b89c8 (CSalSwReverb) can use too: in a header of its own (engine/CSalReverb.h, included by engine/CSalOpenALReverb.h) if the class does not stand alone already. The README lists the three tables with every slot name known from the SDK (this sheet has six more rows).
(HEAD: engine/CSalOpenALReverb.h already holds CSalReverb, CSalBaseReverb and CSalOpenALReverb together; that is the one shared place, no new header needed.)
