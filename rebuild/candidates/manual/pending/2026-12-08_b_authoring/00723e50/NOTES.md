# 00723e50 CTCPhysicsStandard::SetRHSetAsFlushOnNormal -- B12A run 3 (2026-12-08)
Name settled: ?SetRHSetAsFlushOnNormal@CTCPhysicsStandard@@UAEXABVC3DVector@@@Z -- FableWin.pdb 0x02526F60 (fablewin_pdb_names.tsv)
+ Ego_r public (AUTH26 TERMINAL.md), CTCPhysicsStandard vtable slot 77. The manifest label "CCharacter_UpdateOrientation" is a
descriptive catalog label; the draft's Leaf is right.
Lessons (AUTH26/AUTH27 TERMINAL.md, pending/2026-11-25_auth26/00723e50/, Codex pass26 156+ grades):
- Best legal base g18.cpp (Ego_d locals exact; every opt-in landed-evidenced or FableWin-backed): DIFFER(310v310), FRONT pair only
  (`mov eax,[esp+1Ch]` and `mov edi,17Ch` one slot late after the GetFacingAngleXY call). Tail closed.
- The front needs the first x87 node NOT ready in the cycle after the call: an edge from the normal-pointer load into the x87 chain,
  which no Ego_d statement or landed inline body provides. Call-site order/grouping, literal widths, return type, identity,
  intrinsic pragma, Normalise / Newton / InitialiseFromAngles bodies: all measured, front unchanged.
- Owner decision 2026-11-25: "Set aside" after round 4; AUTH30 (2026-11-27) did not grade it for the same reason.
## Run 3: 1 grade
- v/g18.cpp regraded on today's headers: DIFFER(310v310) hunks=4 (front pair + the table reloc normalisation hunk) -- unchanged.
Decision: BLOCKED (owner set-aside + no new evidence since; see BLOCKED.md).
