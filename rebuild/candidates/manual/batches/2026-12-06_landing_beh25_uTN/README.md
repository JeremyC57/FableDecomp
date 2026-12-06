# Landing BEH25 (2026-12-06): uTN (CThingTrackNode ctor unit) and n838580 (new row)

| record | rows | kind |
|---|---|---|
| this (uTN) | 0x00837C70 CThingTrackNode ctor (now calls 0x005296B0 as `??0CThingPhysical@@QAE@K@Z`, includes the dtor row: Option S); 0x00836D00 ~CThingTrackNode; 0x00838500 thin `??_GCThingTrackNode` of the dtor row; 0x00837CE0 SerialiseGameState, 0x008384F0 WorldUpdate, 0x00837040 DrawIsDrawable from made-up non-virtual QAE spellings to the PDB virtuals; add-only `FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES` in engine/CThingTrackNode.h; TABLE_CHANGES deletes the made-up `?GetDisplayEngine@CThingTrackNode@@...` binder of 0x004C7A70; relabel fixes 0x00837B30's module | port x6 |
| `..._beh25_n838580` | 0x00838580 `?ConstructFromParams@CThingNoise@@AAE_NJABVC3DVector@@@Z` (Ego_r + FableWin) as a new thin row of the Create row 0x008385B0 (beh24 ruling 2); new manifest row (MANIFEST_ROW.tsv) | new row |

Coordinator checks: CThingTrackNode.h base unchanged since the agent's worktree (47dbacaa66); the diff adds 23 lines inside a new `#ifdef`
(hdrcheck2 every existing macro `=same`; BEH25's includer proof 23 files, 0 differ). uTN: land_check pre PASS; land 6, 0 held; pk 0 NEQ (HEAD's
own six objects had 3 NEQ, now cured); witness OK (7 of 7 control lines). Slot lines: the agent's 6 `??_7CThingTrackNode` slots plus 3 the
witness pass derived for the run's own selves; two `??_E` lines skipped; each target's manifest name checked. Tracker exactly the 4 expected
moves. n838580 (new-row recipe): manifest row appended, oracle from the exe, strict vland RELOCATION_MATCH PASS (owner's `/Gr`), objcheck9
0 bad, landed; no binding change; the address reads agree_pdb. agree_pdb 33,594 after both. Evidence disassembly stripped to address +
mnemonic. T3 nf310 line 0x006A5AF0 stays open: 0x00837CE0 was one of its binders, 0x0083C230 / 0x0083D940 remain.

## Rulings on RULINGS_NEEDED.tsv
1. **0x00837C70 may include the dtor row as a second definer of `??1CThingTrackNode@@UAE@XZ`** (as beh24 ruling 1 for `??3CThing`): retail's
   TU holds ctor, dtor and `??_G`; with the include all three objects carry one identical 47-byte `??_G` copy and pk finds no NEQ.
2. **Each ctor run carries its own slot respells, as uTN did.** A ctor that emits a `??_7` lands only when every slot binds a PDB, bound or
   landed name in its PDB spelling (ruling 9); a made-up landed self in a slot is respelt in the same run, so no new code relocates to a
   made-up name. The Switch (0x00529B00) and Object (0x007031C0) ctors go as 6-row units.

## Name fixes (queued `PRIORITY beh26`)
0x004C7A70's five made-up binder spellings -> the self `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ`; 0x00411010 non-template
`Transfer` self -> `??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z` (Ego_r + FableWin); 0x00529B00 / 0x007031C0 still
call 0x005296B0 as `??0CThing@@QAE@J@Z` (their ctor units).

Worktree HEAD at hand-back 47dbacaa66; landed on 6f1b1ad560.
