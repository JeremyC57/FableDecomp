# wfm4 landing (2026-12-02): unit SFX, new row 0x00881C90 InsertScreenFilterEntry + 3 co-rows

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`; hand-back `pending/2026-12-01_wfm4_handback/SFX/`.

- New row 0x00881C90 `?InsertScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@...` (PDB), flag /Gr: RELOCATION_MATCH
  strict on top of the co-row unit, test PASS on the engine headers. Its old block (R-WFM2-DUP: a new pick-any ~CScreenFilterEntry pair)
  is gone because the owner now emits the same pick-any.
- Co-rows (land_all run `2026-12-02_landing_wfm4_sfx_sfx`, header opt-in in engine/NScreenEffect_CScreenEffectPriorityStack.h, add-only
  plus one #ifdef/#else around the CDisplacementMonochromeEffectColourEntry definition with every includer shown equal):
  0x00884B60 ~CScreenFilterEntry ported onto the header's inline destructor (leaf raw-equal, NoDuplicates -> Any); 0x00881780
  InsertDisplacementEntry ported off its row-local CKeySet onto the header's FULL branch; 0x00883F10 respelled to STLport
  list::_M_create_node. This closes the old 0x00883FD0 split instead of booking it as debt.
- Tracker: 0x00883F10 and 0x00883FD0 split_unknown -> agree_std, 0x01277FF8 split_fixable -> agree_pdb (agree_pdb 32,886,
  agree_std 5,357); the new row adds no move.
- Not tabled: three vftable slot pairs whose targets are stand-ins (RN-B1-1 / R527-1); the derived SLOT_TABLE_CHANGES add file.
- Verifier: landable, may_land 0x00884B60 0x00881780 0x00883F10 0x00881C90; notes only.
