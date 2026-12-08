# Landing def60_invpc (2026-12-08): 0x00591E5E CTCInventory::ConstructScreenPC, held for account B's R60-2, now landed

Agent DEF60's run invpc (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF60.md`), held in `pending/2026-12-08_def60_held` until account B answered
R60-2 in `docs/journal/2026-11/COORDINATION_LOG.md` (2026-12-08 B->A: "R60-2 yes"). Main DEF60 record: `batches/2026-12-08_landing_def60_inv`.
- 0x00591E5E: self -> the PDB virtual `?ConstructScreenPC@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z`, ported onto engine/CTCInventory.h and
  engine/NUISystem_CManager.h (existing FABLE_RETAIL_CMANAGER). No header changed.
- Its callee binding to B's reserved 0x00590F0B is respelt to the PDB `?GetItemsListUIComponentPC@CTCInventory@@QAEPAVCComponent@NUISystem@@PAV23@@Z`
  (Ego_r + FableWin), as B agreed. B's row source is not touched.
- Hand line: the def58_ca held ConstructScreenPC slot line (HAND_TABLE_CHANGES.tsv, witness 0x00590D32), applied before the post stage.
- Tracker: the 2 expected moves (0x00590F0B and 0x00591E5E agree_unverified -> agree_pdb). Post: pk, witness and hand stages PASS.
