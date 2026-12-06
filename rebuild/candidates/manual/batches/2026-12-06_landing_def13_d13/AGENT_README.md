# runs/d13 (agent DEF13, 2026-12-06): PRIORITY def13 respells 0x00434110 / 0x006314B0 / 0x00631510

3 rows, wt_DEF13 3e0ee609b4, no header change.
- 0x00434110 ?GetSizeofClass@CEngineVideoOptionsDef@@UAEKXZ (FableWin.pdb, one PDB set: proven; slot 20) over engine/CEngineVideoOptionsDef.h (the Alloc 0x00434540
  define set); was the made-up ?Get@T@@QAEHXZ.
- 0x006314B0 ?GetSizeofClass@CUIDef@NUISystem@@UAEKXZ (Ego_r + FableWin; slot 20) over engine/NUISystem_CUIDef.h (FABLE_RETAIL_CUIDEF); was the global stand-in
  ?GetSizeofClass@CUIDef@@QAEHXZ.
- 0x00631510 ??_GCUIDef@NUISystem@@UAEPAXI@Z (Ego_d carved names, one PDB set: proven; Ego_r / FableWin name the ??_E alias; slot 0): Option S thin row of the landed
  NUISystem::CUIDef::CUIDef 0x0062FE60 (byte compare 0 diffs: ~CUIDef 0x006301A0 out of line, as retail). relabel.tsv / CATALOG.tsv for its STANDIN_LEAF WARN.
Census (evidence/CENSUS.tsv): of 88 HEAD sources with CUIDef, 3 emit ??_GCUIDef@NUISystem, all 155e8b7311a3 (= this row).
Checks: new strict MATCH x2 + RELOCATION_MATCH; tests (HEAD's, print-only) PASS; pk 0 NEQ; relsym 0; vtgate 0 unbound; ppcheck same; tracker = EXPECTED_MOVES (3);
land_check pre to the claim, lcrest PASS. No caller binds the old names (??_G and GetSizeofClass are reached through the vftables only).
