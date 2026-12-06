# runs/scratchpad (agent DEF, 2026-12-06): 0x007ABB30 CAIScratchpadDef default ctor respelt QAE -> AAE (round three's unit u1)

land_scripted run dir, 1 row. Worktree 70e46677ca for compiles (repo root has the same content); no LANDING_IN_PROGRESS.
- **Row:** rows/007abb30.cpp re-authors the landed ctor (a local stand-in class with a public ctor, no Leaf line, defining
  `??0CAIScratchpadDef@@QAE@XZ`) on the shared engine/CAIScratchpadDef.h, so it defines the PDB spelling `??0CAIScratchpadDef@@AAE@XZ`
  (Ego_r.pdb 0x0054BA90 + FableWin.pdb 0x01E835B0; both type records: default ctor user-declared, private). Test unchanged (no tests/ file).
- **Header list (HEADERS.txt):** engine/CAIScratchpadDef.h gains the add-only opt-in `FABLE_RETAIL_CAISCRATCHPADDEF_CCHARSTRING_MEMBERS` (the
  four string members typed CCharString as Ego_r.pdb types them, same offsets, asserts pinned); headers/engine/CAIScratchpadDef.h is HEAD plus
  that opt-in. hdrcheck2: default and every existing macro =same (evidence/hdrcheck2.txt). Copy it in with the row.
- **Tables:** none. The new object relocates ??0CResource 0x009FBEC0, ??_7CAIScratchpadDef 0x0126D014 (witness 0x007ABB30, unchanged) and
  ??0CCharString() 0x0099E4B0 x4, all already in reloc_bindings.tsv (evidence/relocs_new.tsv). No landed row binds the old QAE spelling.
  self_symbols.tsv line 11044 (QAE) is replaced by the landing grade (land_scripted step 4b); SELF_SYMBOLS.tsv has the measured value.
- **Unit:** the Alloc 0x004D4E07 (tail jump to this ctor, binds AAE through the header's CTOR_DECL) is in the agent's batch payload
  (batches/b11); land it after this run.
- **Tracker:** EXPECTED_MOVES.tsv: 0x007ABB30 agree_unverified -> agree_pdb (sandbox naming_status dry run).
