# Coordinator rulings (2026-12-02): C19

- **C19-R1: yes, 0x00581404 lands alone.**
  - T3 nf300 line 476 ("FAMILY UNIT, all-or-nothing") guards edits to the shared CPersistTraits template shape and the binders' strong `template<>` specializations under wrong spellings (NF281 D2). A binder port that uses the existing shared body (FABLE_RETAIL_GFSERIALISEVECTORBINARYIN in engine/CPersistTraits.h) with no header edit, closes its own member fully (0x0057F9E9 split_fixable -> agree_pdb), opens no split, and passes the definer link may land alone.
  - The same precedent as C13-R1 / C14-R1 (partial progress lands). Line 476 stays open (`keep`) for the other 14 members.
