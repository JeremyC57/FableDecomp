# CMULTI_UI: deleting destructors and thunks of CYesNo, COk, CControllerDisconnect

## Names
- 004298f3 ??_GCYesNo@NUISystem@@UAEPAXI@Z. Sources: slot 0 of the RTTI vftable; Ego_d / FableWin ??_G / ??_E of the class (CYesNo and COk Ego_d, CControllerDisconnect FableWin).
- 0042990f ??_GCOk@NUISystem@@UAEPAXI@Z. Sources: slot 0 of the RTTI vftable; Ego_d / FableWin ??_G / ??_E of the class (CYesNo and COk Ego_d, CControllerDisconnect FableWin).
- 0042992b ??_GCControllerDisconnect@NUISystem@@UAEPAXI@Z. Sources: slot 0 of the RTTI vftable; Ego_d / FableWin ??_G / ??_E of the class (CYesNo and COk Ego_d, CControllerDisconnect FableWin).

## Rows to edit (13; symbols and opt-ins: rows.tsv)
- 0041cadc (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0041cadc.cpp): constructor of CYesNo, now on engine/NUISystem_CYesNo.h: the class gets its real virtual destructor, so the object also emits ??_GCYesNo@NUISystem@@UAEPAXI@Z and both adjustor thunks.
- 004298f3 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/004298f3.cpp): thin row of the constructor; new self.
- 0042983f (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0042983f.cpp): thin row of the constructor; new self (adjustor 4).
- 00429847 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/00429847.cpp): thin row of the constructor; new self (adjustor 24).
- 0041cb70 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0041cb70.cpp): constructor of COk, now on engine/NUISystem_COk.h: the class gets its real virtual destructor, so the object also emits ??_GCOk@NUISystem@@UAEPAXI@Z and both adjustor thunks.
- 0042990f (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0042990f.cpp): thin row of the constructor; new self.
- 0042984f (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0042984f.cpp): thin row of the constructor; new self (adjustor 4).
- 00429857 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/00429857.cpp): thin row of the constructor; new self (adjustor 24).
- 0041cbe4 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0041cbe4.cpp): constructor of CControllerDisconnect, now on engine/NUISystem_CControllerDisconnect.h: the class gets its real virtual destructor, so the object also emits ??_GCControllerDisconnect@NUISystem@@UAEPAXI@Z and both adjustor thunks.
- 0042992b (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0042992b.cpp): thin row of the constructor; new self.
- 0042982f (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0042982f.cpp): thin row of the constructor; new self (adjustor 4).
- 00429837 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/00429837.cpp): thin row of the constructor; new self (adjustor 24).
- 0041cc11 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CMULTI_UI/src/0041cc11.cpp): self only: the new vftable of CControllerDisconnect refers to this override. Put the empty body under the FableWin name (namespace, enum EEvent). FableWin.pdb 01ae797c (one PDB).

## Settled: do not decide again
- Recipe = the landed CList unit (0053b63e, 0053cfa6, 0053ce87, 0053ce8f), which did the same for the same base class. Three units, each can land alone.
- Thunks keep the ??_E spelling, the destructor itself is ??_G (0053ce87 header, NF424).
- The two new virtual declarations are needed so that the vftables name the overriding functions; they were compared slot by slot with the base vftable 0x01245DE4 (read from the exe): only slots 0, 48, 142 (and 143 for CYesNo) and ProcessEvent differ.
- Neither PDB places the ??_G in another object than the constructor; no row outside this sheet binds the old names.

## Read or inferred
- Read: nine thunk/home rows, three constructors, headers, vftables, disassembly (all three ??_G call 0x0052CCF0 directly).
- Inferred: that the shared headers keep the constructors' 52 / 45 / 45 bytes (member order: base, members, vptrs; the CList constructor does).

STATUS: READY TO TRY (compile the three constructors; the other nine rows come out of their objects)
