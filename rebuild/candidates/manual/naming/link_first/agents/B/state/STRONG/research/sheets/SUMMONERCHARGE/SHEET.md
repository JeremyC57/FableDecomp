# SUMMONERCHARGE: two actions named CCreatureAction_SummonerChargeSuccess (00970420, 00970370)

## Names
- 00970420 ??0CCreatureAction_SummonerChargeSuccess@?A0xffec7bd4@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (right at HEAD). Sources: Ego_r.pdb ??0CCreatureAction_SummonerChargeSuccess@?A0x..@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z; its vtable is the anonymous-namespace class.

## Rows to edit (0; symbols and opt-ins: rows.tsv)

## Settled: do not decide again
- Nothing to edit in the home. The one binder row is held by another kit: hand it this edit as a review note.
- The second constructor 00970370 has the self ??0CCreatureAction_SummonerChargeSuccess@@QAE@PAVCThingCreatureBase@@@Z (global, pointer): it must become ??0CCreatureAction_SummonerChargeSuccess@?A0x..@@QAE@AAVCThingCreatureBase@@@Z in the same edit, else the two constructors name two classes.
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.

## Read or inferred
- Read: 0096ff10 at HEAD and its SR10 recipe, both selves.
- Inferred: that 00970370 belongs to the same file-local class (the landed self already has the class name).

STATUS: WAITS (for B_STRONG_30 / the claim on 0096ff10)
