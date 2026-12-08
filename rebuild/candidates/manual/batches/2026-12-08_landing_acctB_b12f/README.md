# B12F escalation landings, 2026-12-08 (Account B)

Two rows that earlier passes had spent 50+ grades on (Codex pass 24 and others), matched by B12F, B's escalation agent
(`pending/2026-12-08_b_authoring/BRIEF.md`). Both RELOCATION_MATCH + `<addr>_TEST PASS` on cl 13.10.3077, strict vland self-check
and landing run; no header overlay, only opt-ins already in the repo headers. Per-row notes: `NOTES_<addr>.md`.

| row | grades this run | what made it match |
|---|---|---|
| 0x00879070 NCameraModes::CProjectileWeapon::GetHeightParamForPostionWithPhi | 30 (match at 8) | FableWin (0x029C9E90) has no named f.Z*f.Z float: it calls `GFSqr(f.Z)` twice and retail's frame slot is a CSE temporary. Matches with the existing `FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23` opt-in (`return (n*n);` stops VC7.1 reassociating the chain). Body rewritten to FableWin's statements; locals from FableWin.pdb (one PDB set). |
| 0x009552C0 CAIStateGroup_MazeShieldedChase::Update | 12 | FableWin (0x02BF7590) has the out-of-range arm as an early `return` instead of a nesting else; the source order of returns decides which inline CDefPointer release copy lands at which exit. Locals from FableWin.pdb module 791 (one PDB set); the two max_distance names were swapped in the old draft. |

**Debt (2026-11-21 pick-any rule for new rows: not leaf-bound, bound at HEAD -> queued, not a hold):** 0x00879070's object emits a
`?Cross@C3DVector@@QBE?BV1@ABV1@@Z` copy that differs from the landed owner 0x00C25860 (the leaf inlines the all-grouped Cross text; the
owner row uses a mixed operand spelling no header text has). 0x009552C0's pick-any copies are all equal (GetMagnitude 0x00C25970,
GFRandom 0x004CDAE0, converting ctor 0x007C2930, GetSubDef<CMazeBattleDef> 0x008C3510).

**Warning left (explained):** 0x009552C0 `RELOC_NAME` on the CIntelligentPointer converting constructor at 0x007C2930: the emitted symbol is
FableWin's exact name and reloc_bindings.tsv already binds it there from landed sibling 0x00955C90; only the display label differs. No NAME_FIXES.
