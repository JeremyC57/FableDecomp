# runs/stl (agent DEF13, 2026-12-06): 0x00746EB0 CTCStealth::IsAbleToSneak respell (def11_b1 ruling 4)

1 row, wt_DEF13 3e0ee609b4, no header change. ?IsAbleToSneak@CTCStealth@@QBE_NXZ (Ego_r.pdb + FableWin.pdb; engine/CTCStealth.h declares it). Identification:
the address opens the CTCStealth TU (after NStealth::GetStabPosOnThing 0x00746DB0, before CTCStealth::GetPositionToMoveToForStabOn 0x00746EC0), and both PDBs place
IsAbleToSneak at that seam (FableWin.pdb 0x02591C30 between GetStabPosOnThing 0x025916F0 and GetPositionToMoveToForStabOn 0x02591DF0; Ego_r.pdb 0x00759430 just
before GetStabPosOnThing 0x00759480 / GetPositionToMoveToForStabOn 0x00759570); the only callers,
CWorld::EAControlledCreatureStopSneaking / StartSneaking 0x0062AA70 / 0x0062AB00 (unlanded), call it on the TCI_STEALTH component; the body is a const bool test of
the parent thing, `!NCreatureMode::IsCarryingTooHeavyWeapon(thing)`, the remaining CTCStealth "IsAbleTo..." predicate (IsAbleToFlourishDangerThings is landed at
0x007471A0). I listed every CTCStealth member in the Ego_r / FableWin / Ego_d name sets; of the no-argument const bool members only IsAbleToSneak sits at this seam in
both PDBs (the others' PDB addresses were not each checked). `? false : true` gives retail's `sbb al,al ; inc al` (`!x` gives sbb eax,eax). Was the free stand-in
?EditWorldUpdate@@YI_NPAUS@@@Z; relabel.tsv / CATALOG.tsv replace the propagated catalog label CThingPlayerCreature::EditWorldUpdate.
Checks: HEAD strict HEADER_POLICY (WARN GENERIC_STRUCT) -> new strict RELOCATION_MATCH PASS (one WARN STANDIN_LEAF: the catalog label); HEAD test (self-contained)
PASS; pk 0 NEQ; relsym 0; ppcheck same; tracker = EXPECTED_MOVES (1); land_check pre to the claim, lcrest PASS.
The callers 0x0062AA70 / 0x0062AB00 are not authored (NOT RUN): when authored they bind this spelling.
