# runs/uWB (agent BEH33, 2026-12-07): 0x0082FD90 CThingAICreature::WorldUpdateBulletTime ported (uUA in-place debt) -- READY (HEAD alone)

| address | change | grade |
|---|---|---|
| 0x0082FD90 | `?WorldUpdateBulletTime@CThingAICreature@@UAEXXZ` (self unchanged) full port: the row-local C3DVector / CCamera / CThingPhysical / CThing / CThingCreatureBase / CThingAICreature models -> the shared headers, on the landed WorldUpdate 0x00834760 recipe (GetWorld 0x004C7AA0 + CWorld slot 8 GetGameLODCentre; HEAD's `(CCamera*)&GetWorld()` cast is gone) | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test); 108 / 108 bytes (cmp.sh EQ) |

Header (add-only, declaration only, overlay HEADERS/; BEH's engine/CThing*.h set, not in BRIEF_DEF27's): CThingAICreature.h
`FABLE_RETAIL_CTHINGAICREATURE_WORLDUPDATEBULLETTIME` (`virtual void WorldUpdateBulletTime();`, Ego_r 0x00536B40 + FableWin 0x01D727E0, the slot-20
override). The CThing slot-20 virtual comes from CThing.h's existing `FABLE_RETAIL_CTHING_LOADSINGLE` + `_DRAWABLE` branch (as FrameUpdate 0x0074C130),
so the override adds no slot. hdrcheck2: default + 52 macro checks `=same`. Includer proof: 649 includers, 649 SAME / 0 DIFF / 0 ERR. Diff: logs/CThingAICreature.h.diff.
Distance: C3DVector.h `FABLE_RETAIL_C3DVECTOR_MAGNITUDE_X_THEN_YZ` (`X*X+(Y*Y+Z*Z)`) gives retail's x87 order (`fld st(0)` / `fld st(2)` / `fld st(3)`);
the default GetMagnitude gives st(0) / st(3) / st(2) (DIFFER 108v108, first 0x4a).

Checks: pk EQ=0 NEQ=1 NOADDR=4: the NEQ is the gained pick-any COMDAT `?GetMagnitude@C3DVector@@QBEMXZ` (leaf=n, reach=n; retail self 0x00C25970).
symeq (logs/symeq_GetMagnitude.txt): our copy is identical (sha a28ac33c7985, 16 insns) to the copy the landed rows 0x00986210 and 0x008E5D40 emit
under the same macro, so the run adds no new body for that name. GATE2 OK 1/1; relocation symbols all DEF / bound (XCHECK OK).
land_check pre (no-claim copy, overlay HEADERS/): PASS. No table change (the one line witnessed by 0x0082FD90, UpdateAnimation, is still emitted),
no relabel, no move.
