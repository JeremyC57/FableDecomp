# pk retro-check of the letter respells (coordinator, 2026-11-29; R506-4): 12 rows reverted and held

pkgate438's HEAD side read the wrong function when a leaf was renamed (NF506). So every self-changed row that passed the old
version got the absolute R502-2 test on its landed object. Those are NF505's S1 / V1 / V2 / HS / HS2 / E1 rows and NF506's V3 / V4,
133 rows; pk_all ran on objects compiled from the landed tree.

- **Strict-debt rows:** 123 of the 133 carry a SHARED_HEADER_AVAILABLE warning in the vland log (strict HEADER_POLICY).
- **Leaf-referenced NEQ copies:** 12 objects have at least one (`LEAFREF_NEQ.tsv`: row, retail address, kind, our / retail bytes,
  symbol). All 12 are strict-debt rows. The objects were ALL_EQ HEAD v new, so the copies predate the respell. R502-2 holds such a
  row all the same.
- **Action:** each of the 12 is a one-row unit. Each was restored from its batch's `orig/` (row and test) and regrades
  RELOCATION_MATCH. The tracker moves exactly those 12 back, agree_pdb -> agree_unverified. A hold line for each is in HOLDS.tsv.
  - NF505 rows: 0x0056FAD7, 0x00582944, 0x007F1930, 0x00816000, 0x008E7A00.
  - NF506 rows: 0x00531BA0, 0x006A2540, 0x007275C0, 0x00757C90, 0x007E00D0, 0x007E2F00, 0x00816150.
- Most of the copies are `CDefClassBase::GetSubDef` instantiations, `CPersistTraits<float>::TransferIn` and `IS_THING_ALIVE`: local
  model stubs. The route is the shared header or an EQ body.
