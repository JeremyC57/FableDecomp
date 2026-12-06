# runs/cuiicons (agent DEF7, 2026-12-06): three def-class stand-in selfs onto their PDB spellings (NAME_FIXES_QUEUE PRIORITY def9)

land_scripted run dir, 3 rows, worktree wt_DEF7 64f2559611. BEST BEFORE batches/b1 (0x00432E00 CUIIconsDef::Alloc, held by landing def6_b1 ruling 1 on slot 20).

| row | old self | new self | sources |
|---|---|---|---|
| 00431c20 | ?GetSizeofClass@CUIIconsDef@@QAEHXZ (global stand-in struct) | ?GetSizeofClass@CUIIconsDef@NUISystem@@UAEKXZ | FableWin.pdb + Ego_r.pdb; retail vftable 0x01230F54 slot 20 |
| 00431dd0 | ?ScalarDeletingDestructor@CUIIconsDef@@QAEPAXI@Z (global stand-in struct) | ??_GCUIIconsDef@NUISystem@@UAEPAXI@Z | Ego_r.pdb + FableWin.pdb; slot 0 |
| 00456948 | ?CHeroPostcardGeneratorDef_scalar_deleting_destructor@@YIPAXPAVCHeroPostcardGeneratorDef@@HI@Z (free stand-in) | ??_GCHeroPostcardGeneratorDef@@UAEPAXI@Z | both PDB sets; vftable 0x01233CB4 slot 0 |

- **Forms.** 0x00431C20: a minimal local slot declaration (precedent: landed CHeroPostcardGeneratorDef::GetSizeofClass 0x0045687F; no engine header
  models NUISystem::CUIIconsDef). 0x00431DD0: DEF6's 0x00432E00 class model (shared engine/CParentDefClassBase.h + the Ego_r members; R1: no special
  member declared, both PDBs mark all four compiler-generated) and an anonymous-namespace `delete new CUIIconsDef` emitter (gdtor precedent
  0x0062E0B0 / 0x0062D920, NF526-1 / NF528-2). The class's landed out-of-line ctor 0x00431BE0 cannot host a thin row: its local data-only base model
  would inline the base dtors in ??_G (retail calls ~CParentDefClassBase 0x00430300). 0x00456948: thin row `#include` of the landed vptr-storing
  Alloc 0x0045D613 (/Os, as retail's `pop ecx`; precedent 0x004340B0 CEngineDef ??_G). The table's ??_7CHeroPostcardGeneratorDef witness, the
  landed ctor 0x0045686D, is not the host: its local model declares a stand-in `virtual void v00()` (its vftable would fail ruling 9).
- **Grades (gen/grade_run2.sh, vland --recheck-landed):** HEAD strict LEAF_MISMATCH x3 (the stand-in selfs); new strict: 0x00431C20 MATCH,
  0x00431DD0 / 0x00456948 RELOCATION_MATCH, all PASS. WARN: STANDIN_LEAF on the two ??_G rows = the catalog underscore (relabel.tsv, as BEH6 gdtor);
  0x00456948 gains that WARN (HEAD's free stand-in had none) and loses it with the relabel; HEAD's RELOC_NAME on 0x00431DD0
  (?Dtor@CUIIconsDef stand-in -> 0x00430300) is gone. Include closure (gen/inclosure.sh): every reached header = repo.
- **Ruling 9 (evidence/VTGATE.txt):** every emitted ??_7 slot is PDB-set / bound / landed / ??_E: 0 unbound (0x00431DD0: 4 vftables, 85 slots;
  0x00456948: 1, 25). vtcheck v retail: CUIIconsDef 25 slots, 0 mismatch; the 4 "unnamed" (no table line at the retail address) are slot 0 ??_E
  (this run's 0x00431DD0), 18 Transfer 0x00431C30 and 19 Copy 0x00432C60 (landed Leafs equal ours), 20 GetSizeofClass (this run's 0x00431C20).
  CHeroPostcardGeneratorDef 25 slots, 0 mismatch, 1 unnamed (slot 0 = this run's 0x00456948).
- **pk_all --leaf (evidence/pk_*):** HEAD and new 0 NEQ; gained copies EQ at their addresses (0x00430300, 0x00430370, 0x0042D9xx, 0x0045D613) or
  NOADDR (the anonymous emitter is a NOADDR strong local). relsym: 0 problems.
- **Table:** no change (no old self is a table line; ??_7CUIIconsDef / ??_7CHeroPostcardGeneratorDef already bound). **Tracker:** not measured; EXPECTED_MOVES
  asserts no move (comment: older-base statuses, likely -> agree_pdb).
- **land_check pre:** PASS (evidence/land_check_pre.md).
