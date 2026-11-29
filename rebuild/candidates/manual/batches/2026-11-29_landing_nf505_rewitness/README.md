# Re-witness of nf505 S1 / V1 / V2 / HS (coordinator, 2026-11-29): 4 table lines

witness501 (NF501's procedure) compiled the 47 landed rows from the tree.
- **Grades:** 45 RELOCATION_MATCH, 2 MATCH.
- **Positive control:** the 49 table lines these rows witness all reproduce.
- **Derive:** 4 `add` lines for bindings the table never recorded (`HAND_TABLE_CHANGES.tsv`, applied with apply_table.py, 0 misses, no
  new multi-target).
  - Three are NF505's F505-7: 0x00730070 -> CreateVillager 0x0072F750, and 0x007F7870 -> FindIfActivated / FindIfNotActivated at
    0x007F7C10 / 0x007F7EF0. objgate ALL_EQ shows these were already bound at HEAD, so they are R495-2 repairs.
  - The fourth is 0x00816000 -> `CPersistTraits<float>::TransferIn` at 0x0040F7E0.
- **Tracker** (against the run after S1 / V1 / V2 / HS):
  - 0x0072F750 agree_pdb -> split_fixable;
  - 0x007F7C10 agree_std -> split_unknown;
  - 0x007F7EF0 newly tracked (agree_unverified);
  - 0x0040F7E0 was already split_fixable;
  - nothing else moves.
