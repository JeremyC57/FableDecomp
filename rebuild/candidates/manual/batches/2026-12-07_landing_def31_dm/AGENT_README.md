# runs/dm (DEF31, BRIEF_DEF31 scope 2): CTCInventory::DeleteMenuComponents 0x00587A41 port (1 row; independent of gl)

| row | self | was |
|---|---|---|
| 0x00587A41 (338 B, /Os with a frame pointer) | ?DeleteMenuComponents@CTCInventory@@QAEXXZ (Ego_r + FableWin; leaf given in full now, HEAD's was the bare `DeleteMenuComponents`) | a row-local model: CThing / CVectorMap / bitset / CManager / CTCInventory stand-ins, made-up CEditBoxList::clear, CRetailVector<CComponent*>::erase, CListRegistry::clear and g_ListRegistry (0x013B8A98), an empty made-up inline `Nothing()` for case 1 |

- **Port** onto the shared headers in the landed ClosePCInventory 0x00587847 form: the same 39 opt-in defines, include order and pragmas
  (CVectorMap owner include before `optimize("y", off)` + `("s", on)`), plus five STLport opt-ins of the landed 0x005ACEDA / 0x00577AC0 set
  (STLP_COPY_TRIVIAL_OUTOFLINE, STLP_FILL_N_FASTCALL, STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY, STLP_FILL_N_NUISYSTEM_CCOMPONENT_SIZE_BODY,
  STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26; `rebuild_abi.h` first for FABLE_FASTCALL). No header change. Members PMouse_Pointer +0x214 / PTop_Level_List
  +0x218 / CurrentOpenMenu +0x21C (Ego_r.pdb, engine/CTCInventory.h PASS22 class). ClearBastardChild / ClearActionParams = CManager slots 37 / 29.
- **Case 1 is ClosePCSkillsMenu().** CurrentOpenMenu values from the retail stores (`mov [reg+21Ch],N`): OpenPCSkillsMenu 0x00587C0F 1,
  OpenPCInventoryMenu 3, OpenPCOptionsMenu 4, OpenPCPhotojournal 5, OpenPCMapMenu 6, OpenPCStatusMenu 7. Ego_r.pdb `release\tc_inventory.obj`
  (ghidra_out/egor_obj_functions.tsv) holds ?ClosePCSkillsMenu@CTCInventory@@QAEXXZ as a 1-byte function (object index 19) in the same object as
  DeleteMenuComponents (index 81); ClosePCStatusMenu / ClosePCOptionsMenu are 1-byte too. Retail keeps an empty `case 1` (`dec eax ; je` to the
  switch end), which a plain `case 1: break;` does not give (VC7.1 folds it into the default: `sub eax,3`, first attempt). The row therefore
  defines the empty `CTCInventory::ClosePCSkillsMenu()` before DeleteMenuComponents (the TU slice retail compiled; VC7.1 expands it in place).
  The object carries it as a 1-byte NOADDR strong definition (TLC gives it no address: no manifest or table row). An `inline` definition was
  compiled too: same leaf bytes, still emitted (1-byte pick-any COMDAT). Unexplained by Ego_r: retail has no case 7 (status) though
  ClosePCStatusMenu is 1 byte in Ego_r, and case 4 (options) closes the in-game menu though Ego_r ClosePCOptionsMenu is 1 byte (TLC's
  tc_inventory.cpp is a later revision). RULINGS_NEEDED R31-1 asks whether this form is accepted: **READY pending R31-1**.
- **Grades:** strict headers + leaf RELOCATION_MATCH PASS, no warning (evidence/grade_new_st.txt); HEAD strict HEADER_POLICY. HEAD's test kept
  (PASS; it spells its own CListRegistry model: tests do not bind).
- **pk_all v HEAD (evidence/PK.txt):** HEAD's leaf-referenced NEQ (the row-local strong LowerBound 64 v 60) is gone. One gained NEQ pick-any copy,
  ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z 0x004118C0 (12 v 58), neither leaf-referenced nor reachable: symeq-identical to the copy in the landed
  ClosePCInventory 0x00587847 object (evidence/SYMEQ_HASTC.txt). push_back 0x00486024, _M_insert_overflow 0x00485DBC (137 v 137) and fill_n
  0x0048514C read EQ. (First form, without the five STLport opt-ins: _M_insert_overflow 140 v 137 NEQ, reachable through push_back; two
  attempts at the end-of-TU pragma state were worse, 142 / 216 bytes.)
- relsym 0 problems; no vftable emitted; ppcheck same.
- **TABLE_CHANGES:** 4 deletes of made-up spellings only this row emitted (CEditBoxList::clear, CListRegistry::clear, CRetailVector erase,
  g_ListRegistry); the port's STLport / PDB spellings are all bound already. ClosePCMapMenu / ClosePCScoreboard keep their 0x00587A41 witness.
- **EXPECTED_MOVES (gen/trkruns.sh dm v the worktree):** 1 move, 0x004855A3 split_unknown -> agree_std. gl + dm gives exactly gl's and dm's moves
  (evidence/MOVES.txt). 0x013B8A98 stays split (campaign runs 4-5 still bind made-up spellings there).
- land_check pre: evidence/land_check_pre.txt (claim check) + land_check_rest.txt. Catalog flags (no FLAGS.tsv).
