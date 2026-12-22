# LIPSYNC_DELETEDATA: CCountedPointer<CLipSyncDataBank>::DeleteData

## Names
- 00991e10 ?DeleteData@?$CCountedPointer@VCLipSyncDataBank@@@@SIXPAX@Z. Sources: FableWin CCountedPointer<T>::DeleteData (static fastcall), landed 00992220 stores this address under this name.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 00991e10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIPSYNC_DELETEDATA/src/00991e10.cpp): explicit instantiation of the shared member on the header class (form of landed 0085a5a0); new self.

## Settled: do not decide again
- strong -> pick-any by the shared header (rule 3). Retail reads the vtable of the object, so the draft takes the polymorphic class (FABLE_RETAIL_CLIPSYNCDATABANK_CLASS : CBankFileAsync : CBankFile, virtual destructors); its opt-ins are a subset of landed 00a42980. If the include chain fails, take that row's whole preamble.

## Read or inferred
- Read: retail bytes, 00992220, 0085a5a0.
- Inferred: the include chain compiles with this subset of opt-ins; the implicit destructor of CLipSyncDataBank is not emitted (the delete goes through the vtable).

## Check against the present HEAD (SR26)
- The row is unchanged and not held; engine/CBankFile.h changed with B_SH_RETYPE_1 (compile check only). Fits in one kit with STLHOMES_1.

STATUS: READY TO TRY (compile it)
CHECKED AT 5af3fec296
