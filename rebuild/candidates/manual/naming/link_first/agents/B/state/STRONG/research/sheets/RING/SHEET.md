# RING

## Name
- 006e8520 CDefendingCombatantInfo::CCombatWheel::GetRing(long) const, returning const CCombatRing* (nested classes): Ego_r + FableWin. Landed self ?GetRing@CCombatWheel@@QBEPBUCCombatRing@@J@Z is wrong (class not nested, struct key). Strong -> pick-any.
- Do not mix it up with 006e84e0, the non-const twin (QAE), bound by 006e9d90. Not in this kit.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv)
- 006e8520: SR11 recipes/homes/006e8520.cpp (shared body behind FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_GETRING_BODY, address helper).
- 006e94d0: SR11's recipe: its own strong GetRing body goes, the define comes.
- 006e93c0: SR11's recipe, with FABLE_RETAIL_CCOMBATRING_ISROTATING replaced by the existing FABLE_RETAIL_COMBATRING_ASSIGN_PASS27 (header kit "Recipe changes"). It respells both GetRing (006e8520) and the map find (006f0250).
- 006e89b0, 006f2c00, 006f2de0: one edit each: add the define, delete the row's own inline GetRing. Claim these three.

## Settled: do not decide again
- 006e8850 holds a pick-any copy with the right name, IDENTICAL, not called: no edit.
- Same row in two groups: 006e93c0 is also a caller in MFIND_006F0250 and is in the list of B_STRONG_34. Land it ONCE. If B_STRONG_34 lands first with 006e93c0, check that its GetRing is respelt too, and drop the row here. 006ea770, 006e9360 and 006f0250 belong to MFIND, not here.
- The old GetRing binding goes only when 006e93c0 is respelt.

## Read or inferred
- Read: recipe objects, HEAD objects, both PDB lists, bindings. Inferred: that the ISROTATING -> ASSIGN_PASS27 swap keeps 006e93c0's bytes (stated by the header kit's README).

STATUS: READY (one kit with, or after, B_STRONG_34: they share 006e8520, 006e94d0 and 006e93c0)
