# CXD_C9_DirectShowRenderer_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2. Twenty proposed names and nine parent-dependent cleanup records. The pending check passed for all twenty proposals against 184 records and 35 prospective rows. No staged files, header claim or verified movement.

## DirectShow SDK evidence

I compared retail code against the Summer 2004 DirectShow BaseClasses COFF files in `thirdparty/obj/strmbase-dxsdk-sum2004-ce5ecc757e88a256`. Ten bodies match outside relocation fields. The DECISIONS rows give the lengths and relocation counts. The validated map also confirms 00ca4f40, 00ca7a20, 00ca8940, 00caefb0 and 00cafd90. The two five-byte destructor jumps are identified separately by the SDK callees and matching retail targets. The CEnumPins unwind handlers both reference the CGenericList<CBasePin> destructor.

| Retail operand | Table | SDK symbol |
|---|---|---|
| 00ca4f69 | 012bf408 | `??_7CRendererInputPin@@6BCUnknown@@@` |
| 00ca4f70 | 012bf3c0 | `??_7CRendererInputPin@@6BIPin@@@` |
| 00ca4f77 | 012bf3ac | `??_7CRendererInputPin@@6BIQualityControl@@@` |
| 00ca4f81 | 012bf388 | `??_7CRendererInputPin@@6B@` |
| 00ca7a3f | 012bf69c | `??_7CEnumPins@@6B@` |

## Lower-confidence interface constructors

The four vcall thunks at 00caef40–00caef70 have the same order as the adjacent ctlutil.obj symbols. Three of the remaining COM interface constructors follow those thunks in that object, in the order IMediaControl, IMediaEventEx and IBasicVideo2. The first two occur immediately after the thunks. IBasicVideo2 occurs later, so its assignment to 00caefa0 is weaker. All three return this in identical three-byte bodies without direct calls in the image. These three decisions use object order as a best guess.

## Application boundary

Pipeline5 routed all twenty proposals H. The binder set includes parked deleting thunks 00ca71e0, 00caaf90 and 00cafd70 and producer rows 00cabe00, 00caf070 and 01217020. None of these is a target. The automation screen excluded 00cafd90 because of 00cafd70. This handback preserves the validated renderer pass-through destructor spelling as a decision only. The two _Forward wrappers at 00ca7200 and 00ca7a10 require an individual port before source application.

## Additional address references

- 00ca6a30  `?GetPin@CBaseRenderer@@UAEPAVCBasePin@@H@Z`  
  sdk:DirectShow Summer 2004 renbase.obj. 207 bytes match outside 11 relocation fields. GetPin calls the renderer input constructor at 00ca6a9c.
- 00caef80  `??0IMediaControl@@QAE@XZ`  
  one-source:DirectShow ctlutil.obj COM constructor order. Inferred from the three remaining empty interface constructors following the four matching vcall thunks at 00caef40 through 00caef70. The IMediaControl constructor returns this in three bytes. No direct retail caller distinguishes these copies.
- 00caef90  `??0IMediaEventEx@@QAE@XZ`  
  one-source:DirectShow ctlutil.obj COM constructor order. Inferred from the three remaining empty interface constructors following the four matching vcall thunks at 00caef40 through 00caef70. The IMediaEventEx constructor returns this in three bytes. No direct retail caller distinguishes these copies.
- 00caf680  `?New@CCmdQueue@@UAEJPAPAVCDeferredCommand@@PAUIUnknown@@NPAU_GUID@@JFJPAUtagVARIANT@@3PAFH@Z`  
  sdk:DirectShow Summer 2004 ctlutil.obj. 208 bytes match outside 8 relocation fields. The queue allocates and constructs the deferred command with the SDK parameter sequence.
- 00caf820  `?Run@CCmdQueue@@UAEJ_J@Z`  
  sdk:DirectShow Summer 2004 ctlutil.obj. 104 bytes match outside 7 relocation fields. The queue records the 64-bit stream time offset and restarts its time advice.
- 00caff70  `?Remove@CCmdQueue@@UAEJPAVCDeferredCommand@@@Z`  
  sdk:DirectShow Summer 2004 ctlutil.obj. 194 bytes match outside 10 relocation fields. The queue removes the specified CDeferredCommand while holding its lock.
- 00cb0040  `?SetSyncSource@CCmdQueue@@UAEJPAUIReferenceClock@@@Z`  
  sdk:DirectShow Summer 2004 ctlutil.obj. 140 bytes match outside 7 relocation fields. The queue changes its IReferenceClock and updates the advice.
