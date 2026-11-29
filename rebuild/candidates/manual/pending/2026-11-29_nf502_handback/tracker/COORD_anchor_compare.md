# Coordinator checks of the initializer anchor (R502-4), 2026-11-29, at HEAD a6c8508d2a
- **Tracker, list v no-list** (the patched tracker with `rebuild/oracles/einit_anchors.tsv`, against the unpatched tracker at the same
  tree): exactly 15 changes, all stand-in -> agree_std, at the 15 listed rows. No other address moves.
- **Planted wrong-object control** (`anchor/einit_anchors_plant.tsv`, 0x0121E0C0 placed in dene_scripting_tools.obj): 14 move;
  0x0121E0C0 stays open.
- **One datum (admission check, `coordinator/anchor_witness.py`):** each of the 15 compiled objects defines exactly one file-static datum,
  and it is the line's `_X` (`COORD_anchor_witness.txt`). Planted control: 0x0121AB5A with a second anonymous-namespace datum added
  fails with two file-static datums (`COORD_anchor_witness_plant.txt`). The tracker trusts a line's row hash, so a row edited later to
  add a datum drops out of the anchor until its line is re-admitted.
- **Scope:** 12 rows declare their datum in an anonymous namespace and their PDB procs read `` `anonymous namespace'::`dynamic
  initializer for 'X'' `` in both sets; the 3 Engine_World_Map rows declare a file `static` and their procs carry no scope prefix.
- **vland `--recheck-landed`:** all 15 RELOCATION_MATCH PASS.
- **Address evidence (ANCHORS_all.tsv):** each row is key-matched, and both its neighbours in the initializer run are key-matched rows
  of the same object or of the adjacent one in Ego_r order (tc_inventory_base / tc_inventory_weapons / tc_inventory_stats, edit_world /
  tc_buyable_house / level_loader, tc_special_abilities / tc_door / tc_clock, Engine_World_Map / Engine_Weather_Renderer).
