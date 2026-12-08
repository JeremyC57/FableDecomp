# Landing DEF57 te (2026-12-08): two new rows, the unreferenced container-destructor stubs of CTCInventory's members

See `../2026-12-08_landing_def57_tc/README.md` for the landing (te lands after tc: 0x00593A08's jump target spelling is tc's add line).
- 0x00593EE9 `??1?$map@JPAVCComponent@NUISystem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@4@@std@@QAE@XZ`
  (retail `jmp 0x00593AC7`) and 0x00593A08 `??1?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE@XZ`
  (retail `jmp 0x005931F5`). FableWin.pdb only (one PDB set): no descriptive line.
- `session_kit/batch_template.sh`: MANIFEST_ROW lines appended to functions.tsv; `vland --land` strict RELOCATION_MATCH PASS 2 / 2
  (`logs/vland_land.log`, exe oracle cut at land, not committed); objcheck9 0 bad; no table lines (unreferenced); multi-target 21 → 21.
- Tracker: 2 moves, None → agree_pdb (0x00593A08, 0x00593EE9).
- Agent gates: `AGENT_README.md`, `evidence/`.
