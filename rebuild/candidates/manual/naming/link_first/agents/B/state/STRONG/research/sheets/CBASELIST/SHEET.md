# CBASELIST: ~CBaseList (strmbase wxlist) and the lists on it

## Names
- 00cb1890 ??1CBaseList@@QAE@XZ (right at HEAD). Sources: strmbase vendor object (98 bytes verified), landed 00caf580.

## Rows to edit (4; symbols and opt-ins: rows.tsv)
- 00caeea0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CBASELIST/src/00caeea0.cpp): implicit destructor of CGenericList<CDeferredCommand>; new self.
- 00cb0ca0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CBASELIST/src/00cb0ca0.cpp): the same form for CMsg (replaces the ForwardTarget call); self unchanged.
- 00cb0f10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CBASELIST/src/00cb0f10.cpp): the queue member becomes CGenericList<CMsg> over CBaseList: the destructor then calls ~CBaseList directly and its funclet 012173a0 the out-of-line ~CGenericList<CMsg>, as retail does.
- 00ca7a20 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CBASELIST/src/00ca7a20.cpp): class = CEnumPins (vendor proof in the row, 88 bytes), its list m_PinCache = CGenericList<CBasePin>; new self.

## Settled: do not decide again
- ~CGenericList is implicit in wxlist.h, so its copies are pick-any and equal (a 5-byte jump).
- `list->~CGenericList()` through a helper in an anonymous namespace is the form of the landed 00c3d0e0.
- CEnumPins has a virtual destructor behind the four IEnumPins slots; the row keeps one placeholder slot because its vftable is only stored. If the vftable symbol ??_7CEnumPins@@6B@ is bound with its slots, keep the count as at HEAD.

## Read or inferred
- Read: sources, vendor symbol lists, retail jumps.
- Inferred: that VC7.1 expands the implicit destructor in 00cb0f10 and 00ca7a20 (it does so in the landed 00caf580).

STATUS: READY TO TRY (compile 00cb0f10 and 00ca7a20; 00ca7a10 waits for A)
