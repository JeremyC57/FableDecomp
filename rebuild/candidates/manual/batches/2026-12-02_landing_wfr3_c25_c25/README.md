# wfr3 landing (2026-12-02): closure pool C25, 1 binder row, 1 naming move

Hand-back: `pending/2026-12-01_wfr3_handback/C25/` (23 units: 1 ported, 1 header_lane, 21 held; VERDICTS one reason each). Ruling C25-R1 is in COORDINATOR_RULING.md there.

## Row

0x0091D120 `CAIStateGroup_MinionReactToApology::IsRunnable` (u21): the row-local CTCEntityEvents stand-in with its non-template `GetEvent(const CEventHitBy**, const CEventFilter_None&)` becomes engine/CTCEntityEvents.h (FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL, the public const member template). The call binds the PDB `??$GetEvent@VCEventApologyReceived@NEntityEvents@@...` (target 0x0091D0A0).

Gates: lander 1 landed; tracker exactly the 1 expected move; pk 0 NEQ; witness 1 of 1. Purity genuine.

## Move

0x0091D0A0 split_fixable -> agree_pdb (agree_pdb 33,006). T3 nf311 0x0091D0A0 closed (found by content: the batch named line 1136, the entry had moved to 1134).

## Ruling C25-R1: no

u17 (0x00738F90 -> 0x00738980) stays held: its `T**` -> `const T**` respell is .text-equal but changes the HEAD /alternatename PAPAV pair to PAPBV, so the .drectve differs. NF531-1 covers only a gained line; the nf315 T3 ruling stands.

## Debt

C25-D3 corrected at landing: engine/NEntityEvents_CEventApologyReceived.h exists; this row only forward-declares CEventApologyReceived as a pointee (no SHARED_HEADER_AVAILABLE). Six held units (u10 u15 u16 u19 u22 u23) need a load-bearing same-TU stand-in body replaced; only u22 was probed (DIFFER 293v293).
