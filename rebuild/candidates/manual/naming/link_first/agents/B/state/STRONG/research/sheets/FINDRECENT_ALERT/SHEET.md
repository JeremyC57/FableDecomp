# FINDRECENT_ALERT: CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, CanBeSeenOrHeard>>

## Names
- 00746260 ??$FindMostRecentMessage@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_CanBeSeenOrHeard@@@@@CMessageEventManager@@QBEPBVCMessageEvent@@ABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_CanBeSeenOrHeard@@@@@Z. Ego_r 00758b90 and FableWin 0258faf0. Same shape as landed 008d46d0 (IsOfType + IsTargettedAtThing).

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00746260 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDRECENT_ALERT/src/00746260.cpp): const member template returning a const event; new self.
- 00744d00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDRECENT_ALERT/src/00744d00.cpp): class CFilter_Bind2; const member template declared; the noinline stand-in body and its sink are deleted.
- 0090f110 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDRECENT_ALERT/src/0090f110.cpp): the second filter is CMessageEventFilter_CanBeSeenOrHeard; const member template.

## Settled: do not decide again
- The stand-in body in 00744d00 told the compiler what the callee does with its argument. If 00744d00 differs without it, put the real template body (text of 00746260, both filter operators declared) in its place under the same auto_inline(off): a pick-any copy identical to the home, never the sink again.
- The filter constructors stay as each row has them (the PDB one takes const CThingAICreature&; inline, so no name is bound).

## Read or inferred
- Read: three sources, PDB names, landed 008d46d0.
- Inferred: 00744d00 keeps its register choice without the visible body.

STATUS: READY TO TRY (compile 00744d00 without the stand-in body)
