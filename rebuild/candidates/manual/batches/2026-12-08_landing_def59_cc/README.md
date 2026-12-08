# Landing DEF59 cc (2026-12-08): two new rows, the unreferenced ~map stubs of CTCIdleScheduler's maps

See `../2026-12-08_landing_def59_cb/README.md` (cc lands after cb: its jump targets are cb's tree destructor selves).
- 0x004DFAA2 `??1?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@...@std@@QAE@XZ` and 0x004DFAC0 `??1?$map@W4EIdleStateGroup@@PAVCAIStateGroupBase@@...@std@@QAE@XZ`. FableWin.pdb only (one PDB set): no descriptive line.
- `session_kit/batch_template.sh`: MANIFEST_ROW lines inserted into functions.tsv; `vland --land` strict 2 / 2 (`logs/vland_land.log`, exe oracle cut at land, not committed); objcheck9 0 bad; no table lines; multi-target 21 → 21.
- Tracker: 2 moves, None → agree_pdb.
- Agent gates: `AGENT_README.md`, `evidence/`.
