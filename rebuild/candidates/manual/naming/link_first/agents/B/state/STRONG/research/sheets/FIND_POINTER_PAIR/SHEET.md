# FIND_POINTER_PAIR: two std::__find instances with stand-in names

## Names
- 006bcc10 ??$__find@PBJJ@std@@YIPBJPBJ0ABJABUrandom_access_iterator_tag@0@@Z. Sources: STLport 4.6, landed binders 006bbfa0 007ca800.
- 00a7d050 ??$__find@PAPBVCANavQuadTreeNode@@PAVCNavNavigableLeafNode@@@std@@YIPAPBVCANavQuadTreeNode@@PAPBV1@0ABQAVCNavNavigableLeafNode@@ABUrandom_access_iterator_tag@0@@Z. Sources: STLport 4.6, landed binder 00a780b0.

## Rows to edit (4; symbols and opt-ins: rows.tsv)
- 006bcc10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FIND_POINTER_PAIR/src/006bcc10.cpp): explicit instantiation of the shared __find (form of landed 0050e540); strong -> pick-any; new self.
- 00a7d050 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FIND_POINTER_PAIR/src/00a7d050.cpp): the same for const CANavQuadTreeNode** / CNavNavigableLeafNode*; the nav headers as landed 00a780b0 includes them.
- 006d7e10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FIND_POINTER_PAIR/src/006d7e10.cpp): the row's own Find body goes; it calls the shared noinline std::__find with the same argument list.
- 00a76a80 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FIND_POINTER_PAIR/src/00a76a80.cpp): the row's own find body goes; the shared noinline std::__find is called with `this` (T = CNavNavigableLeafNode*).

## Settled: do not decide again
- Both homes and their callers in one kit. The shared body is the one landed 0050e540 matches with.
- desc lines: basis one-source:caller-binding for both names.

## Read or inferred
- Read: sources, header body, binders.
- Inferred: 006d7e10 keeps its argument order (its old note says the empty tag's address goes first; the call is written the same way).

STATUS: READY TO TRY (compile 006d7e10 and 00a76a80)
