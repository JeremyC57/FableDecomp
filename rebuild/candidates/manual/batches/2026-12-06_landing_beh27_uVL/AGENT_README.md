# runs/uVL (agent BEH27, 2026-12-06): 0x0083B3B0 CThingVillage::DrawIsDrawable onto PeekComponent (one of 0x004C7A70's five made-up binders)

Worktree HEAD a97a0180b1. Grade: vland strict headers + strict leaf, `--recheck-landed` (`logs/vland_new.log`): RELOCATION_MATCH, test PASS (HEAD's
test and registered PassPattern), 0 WARN. No header change (FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR declares slot 9; CThingVillage.h _OVERRIDES
declares DrawIsDrawable).

| address | role | old self | new self | grade |
|---|---|---|---|---|
| 0x0083B3B0 | slot 27 (port) | `?DrawIsDrawable@CThingVillage@@UBE_NXZ` | same (Ego_r + FableWin; Leaf line was truncated) | RELOCATION_MATCH |

Port as the landed 0x00837040 CThingTrackNode::DrawIsDrawable: `return PeekComponent().IsEditorActive() && CThing::DrawIsDrawable();` (EQ 41).

Checks: relocation symbols (`logs/relocs.txt`): ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (0x004C7A70 self, Ego_r + FableWin) and
?DrawIsDrawable@CThing@@UBE_NXZ (0x004C7790); slot 9 is the virtual ?IsEditorActive@CMainGameComponent@@UBE_NXZ (FableWin, one PDB set). pk_all 0 NEQ.
land_check pre: no-claim copy PASS (`logs/REPORT_pre_noclaim.md`). holds: none.

Tables: TABLE_CHANGES.tsv deletes `?GetDisplayEngine@@YAPAVCDisplayEngine@@XZ` 0x004C7A70 (witness 0x0083B3B0; in no PDB set).
EXPECTED_MOVES: none (0x0083B3B0 is already agree_pdb; 0x004C7A70 stays split while its other four made-up binders remain: 0x00702C60, 0x00849700,
0x00849380, 0x00833010, HELD.tsv). The run cures a strict-header local model and removes one of the five made-up binder lines.
