# MC2_FEL_1: NUISystem::CFrontEndList::AddScrollingChildAndSetOffsets 0x0054D170

Gated KIT_MC2_FEL_1_GATES_PASS on origin/FullDecomp e74232b6a8 (logs/land_check.log). Results: regrade 1/1, pk_all NEQ 0 with 5 PK_DEBT copies object-identical, 0 LNK2005, moves 1 expected 1.

- New row 0x0054D170 CFrontEndList::AddScrollingChildAndSetOffsets: 1259 B, RELOCATION_MATCH, test PASS.
- Identity:
  - It is in CFrontEndList's primary vtable 0x01249224, slot 152 (0x01249484), as the header already records.
  - It is in the Ego_r.pdb 0x005C7010 and FableWin.pdb name sets.
- Shared headers: engine/NUISystem_CFrontEndList.h, NUISystem_CList.h (FABLE_RETAIL_CLIST) and NUISystem_CUIState.h. No header change.
  - The body follows the landed UI_1 sibling CSpellContainerList::AddChildAndSetOffsets 0x005453D0.
  - Retail calls the qualified CComponent::AddChild 0x00533B50.
  - push_back gets `child.Get()` (retail passes a temporary).
  - FABLE_RETAIL_STLP_MAP keeps the operator[] body visible, as UI_1 does. That way the key is stored after the argument push, and retail still calls 0x0042D5B1 out of line.
- PK_DEBT (5 entries):
  - Three are the map copies (pair ctor, insert, operator[]), against emitter 00546320. They are the same three UI_1 booked.
  - Two are the vector<CComponent*> push_back / _M_insert_overflow copies, against emitter 0055FEC0.
  - Each was checked object-identical by comdat_cmp before gating.
- Tracker: 0054d170 - -> agree_pdb.

## Landing
- Queue subject: `land: MC2_FEL_1, the front-end list's scrolling-child placement gets its body, 1 row (missing-code kit MC2_FEL_1)`
- Body: `Adds NUISystem::CFrontEndList::AddScrollingChildAndSetOffsets 0x0054D170 (vtable slot 152, both PDBs), RELOCATION_MATCH with a passing test, on the shared CFrontEndList / CList headers with no header change. Five STLport pick-any copies are booked as PK_DEBT, object-identical to landed emitters 00546320 and 0055FEC0. Move: 0054d170 - -> agree_pdb.`
