# LISTBASE_C3DVECTOR: ~_List_base<C3DVector>

## Names
- 0048ca60 ??1?$_List_base@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@XZ. Sources: five landed binders (0048d390 006fd9f0 00850330 00850360 008fac30) and the shared header's own note at FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 0048ca60 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LISTBASE_C3DVECTOR/src/0048ca60.cpp): explicit instantiation of the shared header (form of landed 006f09d0, the same 62 bytes); strong -> pick-any; new self.
- 006fe780 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LISTBASE_C3DVECTOR/src/006fe780.cpp): CList_0048ca60 becomes the shared std::list<C3DVector> (Ego_r: DrawCoordList, LocalThingPosList) with the base destructor visible and out of line.
- 008faa80 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LISTBASE_C3DVECTOR/src/008faa80.cpp): the local list model (CVectorList with a visible noinline body) becomes std::list<C3DVector> of the shared header with the same two properties.

## Settled: do not decide again
- The element type is the one the landed owners name; the header arm was made for this symbol.
- 008faa80: if the port does not match, keep its list body and only move it to `namespace std { template <class _Tp, class _Alloc> class _List_base }` with the element C3DVector: same size of model, right name.

## Read or inferred
- Read: retail bytes of 0048ca60 (62, equal in shape to 006f09d0), sources.
- Inferred: the inlining of push_back in 008faa80.

STATUS: READY TO TRY (compile 008faa80 and 006fe780)
NOTE (SR23, 2026-12-22): the three rows are unchanged since the sheet was written. By the 14:45 rule only the home 0048ca60 must change: 006fe780 binds a private stand-in (alias, leave) and 008faa80 binds the copy it defines itself. If one of the two ports does not match, leave that row and land the home. 00850240 is still on A's list: alias, leave.
CHECKED AT 5af3fec296
