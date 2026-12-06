# runs/getdatapackage (agent DEF2, 2026-12-06): 0x009F17A0 respelt to CGameEvent::GetDataPackage (the stand-in behind DEF's held tier-1b rows)

land_scripted run dir, 1 row, worktree 4ee81c6689. One add-only header opt-in (HEADERS.txt: engine/CGameEventDataPackage.h
FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_FRIEND_CGAMEEVENT, `friend class CGameEvent;`: the package's members are private and retail's GetDataPackage
fills them in place). CGameEvent*.h is in neither agent's header list; the opt-in is a friend declaration only (no layout or symbol change).
- **0x009F17A0:** HEAD defined the made-up ?CopyToBuffer@CEventPacket@@QAEJPAUSPacketBuffer_009f17a0@@@Z (long return, row-local models). Ported onto
  engine/CGameEvent.h (FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE declares GetDataPackage; Data +0x05, EndPos +0x25) and engine/CGameEventDataPackage.h
  (Data +0x00, Length +0x20, StartPos +0x24, EndPos +0x28). The PDB return is void: the `xor eax,eax` is only the zero for the two stores.
- **Name:** Ego_r.pdb 0x00B453F0 / FableWin.pdb 0x030A1AA0 ?GetDataPackage@CGameEvent@@QBEXPAVCGameEventDataPackage@@@Z. The table already binds it
  (witness 0x004165E8) and 23 landed rows call it; no landed source emits the old spelling (census: SPacketBuffer_009f17a0 / CEventPacket appear only
  in this row).
- **Grades:** HEAD strict LEAF_MISMATCH (the prefix leaf) -> new ns / strict MATCH PASS; 1 WARN STANDIN_LEAF from the catalog label
  CGameEvent::GetData, which relabel.tsv corrects (CGameEvent::GetDataPackage).
- **Table:** no change. **pk_all:** no pick-any copy. **.drectve** equal. **Test:** unchanged (HEAD's self-contained test).
- **Unblocks (partly):** DEF t1b R5_TRIAGE 0x0062D3D0, 0x0062B5B0, 0x0062B8E0, 0x0062A180 call it; each still waits on CCreatureAction_* /
  CCombatAction ctor or dtor stand-ins in BEH4's header set (NOTES.md).
