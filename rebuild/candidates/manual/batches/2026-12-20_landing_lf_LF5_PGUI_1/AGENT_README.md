# LF5_PGUI_1: CPlayerGui::ForceMiniMapToBeNotCentered and ClearTargetingHighlight define their PDB names instead of the shared T::Run stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_PGUI_1.tsv`, `logs/edits.patch`). Built at c9bfc93d27. Gated at c9bfc93d27: `KIT_LF5_PGUI_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x004378E0 `?ForceMiniMapToBeNotCentered@CPlayerGui@@QAEXXZ` (was `?Run@T@@QAEXXZ`), 0x00437FF0 `?ClearTargetingHighlight@CPlayerGui@@QAEXXZ` (was `?Run_00646709@Sub@@QAEXXZ`).

**Headers.** engine/CPlayerGui.h: guarded opt-in FABLE_RETAIL_CPLAYERGUI_LF5_FORWARDS (two declarations, no layout change). Callees through the shared engine/CDrawMiniMap.h and engine/NPlayerGui_CDrawHighlightingTargetingCursor.h opt-ins.

**Rows.** Two drawer forwards in the landed 0x004378C0 UpdateMiniMapMarkers form: 0x004378E0 PDrawMiniMap (+0x160) ->ForceToBeNotCentered() 0x00643EA2, 0x00437FF0 PDrawHighlightingTargetingCursor (+0x1F0) ->Clear() 0x00646709. Both RELOCATION_MATCH (`mov ecx,[ecx+d] ; jmp`); the callees keep their HEAD self spellings.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (2).** 0x004378E0 and 0x00437FF0 (group-1 collisions) leave the made-up stand-in `?Run@T@@QAEXXZ` and define their own PDB spellings.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 00646709 split_fixable -> agree_pdb; 004378e0 split_unknown -> split_fixable; 00437ff0 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CPlayerGui::ForceMiniMapToBeNotCentered and ClearTargetingHighlight define their PDB names instead of the shared T::Run stand-in, 2 rows, 3 tracker moves (LF3 kit LF5_PGUI_1)`
- Body: `CPlayerGui::ForceMiniMapToBeNotCentered 0x004378E0 and ClearTargetingHighlight 0x00437FF0 take their PDB names as drawer forwards on the shared headers. Built at c9bfc93d27: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
