# Landing def64_lf3c (2026-12-09): 0x006E5660 is CScriptConversationManager::IsConversationActive; CTCDRumble::Create uses std::map (nfb21, sub-run 3)

Agent DEF64 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF64.md`, queue `PRIORITY nfb21`), coordinator account A. Agent README: AGENT_README.md.

- 0x006E5660: self respelled from the made-up `?Contains@CRetailTree_longkey_006e5660@@QAEJJ@Z` to
  `?IsConversationActive@CScriptConversationManager@@QBE_NJ@Z` (both PDBs; the landed caller 0x008907D0 already bound it). Strict goes
  LEAF_MISMATCH -> RELOCATION_MATCH.
- 0x007F1B70 (CTCDRumble::Create): binder port, the stand-in `NFactory007f1b70::Tree<T>::Find` replaced by `std::map`; self unchanged,
  strict HEADER_POLICY as at HEAD.
- Header: `engine/CScriptConversationManager.h` gains the add-only opt-in `FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ISCONVERSATIONACTIVE`
  (ppid over 8 includers: differ_raw=0).
- Table: 3 deletes (stand-in lines), 3 adds (the self spellings at 0x006E69E0, 0x007F1FF0, 0x007F1FA0).
- Gates:
  - pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21.
  - Tracker: exactly the 4 expected moves (006e5660: split_fixable -> agree_pdb; 006e69e0, 007f1fa0, 007f1ff0: split_unknown -> agree_std).
  - pk --leaf OK (4 NEQ debt lines, each also NEQ at HEAD); re-witness 2 of 2, control 8 of 8; post PASS.
- Still open in D-NFB17-1: 0x00698840 (T3 nf300 unit), 0x0055FC90 and 0x0070A570 (T3 nf311 units).
