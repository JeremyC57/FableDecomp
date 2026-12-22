# CARRY

## Name
- 006a2220 CTCCarrying::GetAllCarriedThings(std::vector<CThing*>&) const: right at HEAD (Ego_r 006c6970 + FableWin 02217ee0); 16 landed rows bind it. Strong, stays strong.

## Rows to edit: one Option S unit, owner 006a2220 (symbols: rows.tsv)
- 006a2220: SR11 recipes/ca_006a2220.cpp: the three bodies.
- 006a2370, 006a23e0: thin rows, drafts/. The self of 006a23e0 loses the row-local namespace NRemap006a23e0 (Ego_r 006c70b0 + FableWin 022188c0); its binders 006a2520 and 00705d40 already use the right name.
- 006a2f00 CThingGraphicArgPasser(CThing*, bool) (joins the kit; claim it): strong -> pick-any with drafts/006a2f00.cpp (the body is in engine/NScreenEffect_CScreenEffectPriorityStack.h). Reason: the unit holds a pick-any copy. Landed 0079d360, 0079d7e0, 008a9880 and 008a99f0 hold one too, so the clash is there today; compare those four with the new home.

## Settled: do not decide again
- Why a unit: with the callee only declared, both callers differ (DECL_REST_DIFF, SR11).
- 006b83e0: the unit calls it CEnvironmentSpellEffectInterpolator::ScreenFilterSetFlags, which is its landed self. 00881a40 has the same member name in another class (CScreenEffectPriorityStack); do not mix them up.
- 006a3950, 006a3c70, 006a3770, 006a3130 and 006a3180: pick-any copies equal to retail, homes pick-any.
- Fallback if the draft of 006a2f00 does not grade: the unit waits; do not land it beside a strong 006a2f00.

## Read or inferred
- Read: recipe objects (all three functions equal retail), HEAD objects, bindings, header. Not measured: HEAD copies of 006a2f00 in the four landed rows.

STATUS: READY TO TRY (compile drafts/006a2f00.cpp; the unit graded)
