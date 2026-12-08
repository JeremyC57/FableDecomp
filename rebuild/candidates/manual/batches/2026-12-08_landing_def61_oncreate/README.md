# Landing def61_oncreate (2026-12-08): 0x00582944 CTCInventory::OnCreate onto the shared headers (D60-6)

Agent DEF61 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF61.md`, queue `PRIORITY def61`), coordinator account A. Agent README: AGENT_README.md.

## Row (1 port, self unchanged)
- The row now uses the shared headers in place of its local models: CTCInventory, NInventory_CTCInventoryBase, CThing, CCreatureDef, CDefPointer,
  CPlayerGui, NHeroInformationScreens_CManager, and CDefClassBase_GetSubDef.h with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE.
- RELOCATION_MATCH strict and non-strict (HEAD strict was HEADER_POLICY). No header change.
- D60-6's premise was wrong. Retail's untested `dec [edi+4] ; jne` at 0x005829BD comes from the ordinary null-testing CDefPointer destructor:
  the pointer is dereferenced first, so VC7.1 drops the test (probe/pA_generic_dtor.cpp, EQ). Added to GOTCHAS.

## Landing
- Lander: 1 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 1 expected move (0x005C0121 split_fixable -> agree_pdb).
- reloc_bindings: 2 stand-in lines deleted (TABLE_CHANGES.tsv); the real pairs already exist. Not B's.
- pk: no NEQ. HEAD's strong 27-byte stand-in `GetSubDef<CCreatureDef>` (NEQ at 0x00485815, the RN564-2 debt of def60_inv) becomes the shared
  template's pick-any copy, which is EQ. Witness: 0 of 1 rows miss a pair.
