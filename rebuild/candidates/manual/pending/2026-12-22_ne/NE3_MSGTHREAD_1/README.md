# NE3_MSGTHREAD_1: the message thread's destructor uses the SDK's list

Built at cf12d7ff77 with `respell_batch.py prep / build` (hand row edits: `logs/edits.patch`). Two rows; the function bytes do not change. No effect on the game: the same functions are called under their proper names.

**0x00CB0F10**, CMsgThread::~CMsgThread (wxutil.cpp). The queue is `CGenericList<CMsg>` of engine/CBaseList.h (opt-in FABLE_RETAIL_CBASELIST_POSITIONS) instead of a local model. Its three calls have the vendor's names CBaseList::GetNextI 0x00CB1380, RemoveAll 0x00CB1340 and ~CBaseList 0x00CB1890.

**0x00CB0CA0**, CGenericList<CMsg>::~CGenericList, is a thin row of 0x00CB0F10 now, whose object emits it as retail's wxutil.obj did. It had a hand-written body on a local class. Its only reference in Fable.exe is the unwind funclet 0x012173A0 of ~CMsgThread; the funclet in the new object names it too, where the old one named the local list's destructor.

0x00CB1890 had three names; only `??1CBaseList@@QAE@XZ` is left.

CMsgThread itself stays a local class here, as in the rows of 0x00CB0FC0 and 0x00CB1030. One shared header for the three would be a change of its own.

**Tests.** Both tests include the unit's source and run it. 10 wrong bodies were tried on 0x00CB0F10 and none passes (logs/mutants.log).

**Tracker.** Four moves to agree_std: 0x00CB1340, 0x00CB1380 and 0x00CB1890 from split_unknown, 0x012173E0 from agree_unverified (the funclet of ~CBaseList 0x00CB1890, which follows its parent).

## Landing
- Queue subject: `land: the message thread's destructor uses the SDK's list (NE3_MSGTHREAD_1)`
- Body: `0x00CB0F10 uses CGenericList of the DirectShow base classes and 0x00CB0CA0 comes from the same unit; 0x00CB1890 has one name.`
