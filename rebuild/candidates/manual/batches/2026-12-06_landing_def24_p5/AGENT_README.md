# runs/p5 (DEF24, BRIEF_DEF24 scope 1 + 0x013B8A98 campaign run 5): the public `2V` spelling of CList::GPreviousSelected retired

Worktree HEAD eea6211a71. No header changed (HEADERS/ empty; ppcheck `same` for every row and test). One unit (UNITS.tsv): the `2V` delete is
only valid with all five rows.

- 0x013B8A98 is NUISystem::CList::GPreviousSelected, the protected static (Ego_d carved `1V`; both raw PDBs protected storage plus the public
  FableWin fastcall getter GetPreviousSelected), already emitted by landed 0x0048573D / 0x0054AC90 / 0x005367F3 / 0x0041DA2D and the eight
  inventory close rows. The five rows here emitted the public `2V` (the header's #else path). Each now defines
  FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT (the opt-in that gives `1V`); the CList members (0x0053A0A1 ChangeState, 0x0053B321 RemoveChild)
  keep the bare name, the others (0x00549440 CTextSlider::ProcessEvent, 0x00555CF0 CScrollableList::ProcessEvent, 0x0041E6D3 CManager::Action)
  read the list through CList::GetPreviousSelected() (inline; the 0x0041DA2D form). Bytes unchanged.
- Grades (evidence/grade_*.txt): 0x0053A0A1 / 0x0053B321 / 0x00549440 strict RELOCATION_MATCH PASS at HEAD and new. 0x00555CF0 / 0x0041E6D3
  are strict HEADER_POLICY at HEAD and new (their pre-existing row-local types; unchanged by this run) and non-strict RELOCATION_MATCH PASS at
  HEAD and new. pk_all HEAD v new: identical NEQ sets for all five (3 / 12 / 3 / 3 / 32, newonly 0; PK.txt, ns/ for the two HEADER_POLICY rows).
  relsym: identical at HEAD and new (RELSYM_*_ns_full.txt). vtgate: no ??_7 except 0x0041E6D3's (CAnimFilterBase / CAnimFilterNoGroup /
  CSurface); vtgate and vtgate2 output identical at HEAD and new (VTGATE*_0041e6d3_*.txt, GATE2 BAD pre-existing).
- Emitter census (evidence/CENSUS_8A98.txt, every landed source naming a campaign token or including NUISystem_CList.h compiled at HEAD, 179
  objects, 0 NOOBJ): the `2V` symbol is emitted by exactly these five rows, so TABLE_CHANGES deletes its line (witness 0x0053A0A1); the `1V`
  line (witness 0x0054AC90) binds all of them.
- relabel.tsv: 0x00555CF0's catalog name `vfunc_1` is a stand-in -> ProcessEvent. Its self keeps the row-local `UAEXH` spelling (PDB:
  `UAEXW4EEvent@2@@Z`) and its base call the made-up `Observer` binder: NAME_FIXES.tsv, not fixed here (needs the row-local Observer retired).
- EXPECTED_MOVES: none (the four PDB-spelt rows stay agree_pdb; 0x00555CF0 stays agree_unverified on its self).
- land_check pre: stops only at the claim line; rest PASS (no T3 line, live lock or open claim; stale OK).
- **READY on ruling** (RULINGS_NEEDED.tsv line 2): 0x00555CF0 / 0x0041E6D3 stay strict HEADER_POLICY. Fallback if refused: land 0x0053A0A1 /
  0x0053B321 / 0x00549440 only, keep the `2V` line and re-witness it to 0x00555CF0 (still an emitter) instead of deleting it.
- Post-BEH29 check: orig/ equals the main tree; ppcheck rerun against the main tree's headers: all `same`.
