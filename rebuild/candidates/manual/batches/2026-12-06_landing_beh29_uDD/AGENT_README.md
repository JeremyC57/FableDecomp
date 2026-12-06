# runs/uDD (agent BEH29, 2026-12-06): the last three 0x004C7A70 GetDisplayEngine@CThing binders onto the shared headers -- READY (after uWF)

Worktree HEAD 712c26e952. The uWF TABLE_CHANGES delete of `?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ -> 0x004C7A70` (BEH28's, witness
0x00702C60) was wrong alone: callsites.py on 0x004C7A70 finds three more landed rows whose local `class CThing { CDisplayEngine* GetDisplayEngine()
const; }` models emit that pair. This run ports them, in the form of BEH27's landed twin 0x0083B3B0 CThingVillage::DrawIsDrawable, and carries the
delete. **Land after uWF** (which ports the fourth emitter, 0x00702C60).

| address | role | self (unchanged) | grade (overlay = HEADERS/) |
|---|---|---|---|
| 0x0083BE50 | port | `?DrawIsDrawable@CThingSwitch@@UBE_NXZ` | RELOCATION_MATCH PASS, strict headers + strict leaf |
| 0x0083B9F0 | port | `?DrawIsDrawable@CThingHolySite@@UBE_NXZ` | RELOCATION_MATCH PASS, strict |
| 0x0083D100 | port | `?DrawIsDrawable@CThingMarker@@UBE_NXZ` | RELOCATION_MATCH PASS, strict |

Each calls 0x004C7A70 as Ego_r + FableWin `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ`, its slot 9 as `?IsEditorActive@CMainGameComponent@@UBE_NXZ`
(FableWin only: one PDB set, as in 0x0083B3B0 / 0x00837040; FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR), and `?DrawIsDrawable@CThing@@UBE_NXZ` 0x004C7790
non-virtually. The selves are Ego_r + FableWin (pdbq.sh); the old Leaf lines were the truncated `DrawIsDrawable` (0x0083D100 had none). Tests: HEAD's
(PassPatterns `<addr>_TEST PASS`). Log: `logs/vland_s3.log`.

Headers (both CThing family, in BEH29's set, not in BRIEF_DEF23's): add-only `FABLE_RETAIL_CTHINGHOLYSITE_DRAWISDRAWABLE` (engine/CThingHolySite.h) and
`FABLE_RETAIL_CTHINGMARKER_DRAWISDRAWABLE` (engine/CThingMarker.h), the override declaration only (no slot, no layout; the size asserts are already
pinned AT(45) / AT(66)). CThingSwitch.h's existing BEH26 `_OVERRIDES` declares the third. hdrcheck2 (`logs/hdrcheck2.txt`): both `default=same`, every
existing macro `=same`, only the new macros DIFF. Includer proof (`logs/ppid.txt`): 47 includers, 0 differ, 0 preprocess errors. Diffs: `logs/*.h.diff`.

Checks: relocation symbols (`logs/relocs.txt`): XCHECK OK x3. pk_all (`PK_post.tsv`): 0 NEQ. vtgate2: GATE2 OK x3. land_check pre (no-claim copy,
`logs/land_check_pre_noclaim.log`): PASS. holds: no T3 line names the rows.

Tables: TABLE_CHANGES deletes `?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ 004c7a70 00702c60` (after uWF and this run no landed row emits it). No
derived add (PeekComponent already has its line, witness 0x00728000). EXPECTED_MOVES (cumulative uWF + uDD at HEAD, `work` measurement): nothing beyond
uWF's 0x00415FD3; 0x004C7A70 stays split_fixable on its two shop binders 0x00849700 / 0x00849380 (HELD.tsv).
