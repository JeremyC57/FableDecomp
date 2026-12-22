# CMULTI_ENGINE: three adjustor thunks of engine deleting destructors

## Names
- 00a555c0 ??_GC3DAnimation2@@UAEPAXI@Z (right at HEAD). Sources: RTTI vftable slot 0 and the PDB sets; thunk names: Ego_d ??_E.. at its own offset (C3DAnimation2, CEnginePrimitiveRenderer), landed objects emit exactly the retail offset.
- 00b38d10 ??_GCEnginePrimitiveRenderer@@UAEPAXI@Z (right at HEAD). Sources: RTTI vftable slot 0 and the PDB sets; thunk names: Ego_d ??_E.. at its own offset (C3DAnimation2, CEnginePrimitiveRenderer), landed objects emit exactly the retail offset.
- 00b866a0 ??_GCEngineSubPrimitiveRenderer@@UAEPAXI@Z (right at HEAD). Sources: RTTI vftable slot 0 and the PDB sets; thunk names: Ego_d ??_E.. at its own offset (C3DAnimation2, CEnginePrimitiveRenderer), landed objects emit exactly the retail offset.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00a55400 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_ENGINE/src/00a55400.cpp): thin row of 00a4eec0, whose object already defines ??_EC3DAnimation2@@WCM@AEPAXI@Z (symbol index, read); new self.
- 00b38cc0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_ENGINE/src/00b38cc0.cpp): thin row of 00b33b50, whose object already defines ??_ECEnginePrimitiveRenderer@@WCGI@AEPAXI@Z (symbol index, read); new self.
- 00b86510 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_ENGINE/src/00b86510.cpp): thin row of 00b84470, whose object already defines ??_ECEngineSubPrimitiveRenderer@@W3AEPAXI@Z (symbol index, read); new self.

## Settled: do not decide again
- No owner text changes; the owners are not staged. Thunk rows keep ??_E, as landed 0053ce87.
- 00a555c0 and 00b866a0 keep their own small rows (selves right).

## Read or inferred
- Read: defs index of the owner objects, thunk rows, vftable slots in the exe.
- Inferred: nothing; the thunk is in the owner's object today. Check its adjustor (44 / 616 / 4) with one graded build.

STATUS: READY
