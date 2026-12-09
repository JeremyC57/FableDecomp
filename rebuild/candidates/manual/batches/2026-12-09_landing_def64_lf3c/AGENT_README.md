# run lf3c (agent DEF64, 2026-12-09): 0x006E5660 self respell + 2 binder ports onto the member-template find (PRIORITY nfb21, D-NFB17-1 sub-run 3)

HAND_TABLE_CHANGES is empty. One header opt-in (HEADERS/engine/CScriptConversationManager.h). No test change. 2 rows, both ACCEPT. Independent of lf3a / lf3b.

| row | before | after |
|---|---|---|
| 0x006E5660 | made-up `?Contains@CRetailTree_longkey_006e5660@@QAEJJ@Z` on a local tree model | `?IsConversationActive@CScriptConversationManager@@QBE_NJ@Z` on engine/CScriptConversationManager.h; calls find 0x006E69E0 (self), FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE |
| 0x007F1B70 | CTCDRumble::Create on the stand-in NFactory007f1b70::Tree<T>::Find (same-TU bodies) | std::map<EQuakeStrength,float> / std::map<EQuakeLength,float>; the TU's pick-any find copies are EQ at 0x007F1FA0 / 0x007F1FF0 (FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE); self unchanged |

## 0x006E5660: the name
- Ego_r.pdb and FableWin.pdb both have `?IsConversationActive@CScriptConversationManager@@QBE_NJ@Z`.
- The landed caller 0x008907D0 (CGameScriptInterface::IsConversationActive, a tail call on the world's conversation manager) already binds that
  spelling at 0x006E5660 (reloc_bindings line 2865), so no caller line changes.
- The find it calls, 0x006E69E0, has the longfind1 self keyed map<long, CScriptConversation>: CScriptConversationManager::Conversations (+0, both PDBs).
- Bytes unchanged with the `bool` return and the const `this`. Strict goes from LEAF_MISMATCH to RELOCATION_MATCH.
- The test is self-contained (its own copy of the old model), prints the catalog PassPattern and is unchanged.

## Header (add-only, default off)
engine/CScriptConversationManager.h: FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ISCONVERSATIONACTIVE declares
`bool IsConversationActive(long conversation) const;` (0x006E5660). logs/ppid.txt: 8 includers same; control 006e5660 DIFF, 007f1b70 same (it
does not include the header).

## Tables
- SELF_SYMBOLS: 006e5660 -> `?IsConversationActive@CScriptConversationManager@@QBE_NJ@Z`. relabel: 006e5660 CScriptConversationManager IsConversationActive.
- TABLE_CHANGES (3 deletes, 3 adds; one add per (symbol, target), none already in main):
  - 006e69e0: delete `?find@CRetailTree_longkey_006e5660@@QAE?AUiterator@1@ABJ@Z` (witness 006e5660); add the self spelling.
  - 007f1ff0: delete `?Find@?$Tree@W4EQuakeLength@@@NFactory007f1b70@@QAEXAAPAUNode@2@ABW4EQuakeLength@@@Z` (witness 007f1b70); add the self spelling.
  - 007f1fa0: delete `?Find@?$Tree@W4EQuakeStrength@@@NFactory007f1b70@@QAEXAAPAUNode@2@ABW4EQuakeStrength@@@Z` (witness 007f1b70); add the self spelling.
- T3_PULL / CATALOG_CHANGES: none.

## Gates (evidence/)
- Grades, non-strict: HEAD, new, after tables: 2 RELOCATION_MATCH PASS. Strict: 0x006E5660 LEAF_MISMATCH at HEAD -> RELOCATION_MATCH PASS new and
  after tables; 0x007F1B70 HEADER_POLICY at HEAD and new, the same lines (R-NFB11-3).
- relsym: 3 problems at HEAD and after tables, the same three (0x007F1B70's stand-in callees).
- pk_all, worktree and main tables + this run: no new NEQ. 0x007F1B70 gains both find copies EQ; its 4 NEQ (the NFactory007f1b70 CCharString /
  GetSubDef / GetDef stand-ins) are HEAD's. Other gained copies are NOADDR (inline STLport helpers, the forceinline GetValue helper).
- Post simulation: 0 holds. ppcheck 2 same. vtgate2 / vtmi OK. purity genuine / genuine. passchk 0 bad.
- land_check pre: screen OK, stops at the claim check. lcrest PASS.
- Witness: control 8 / 8 reproduced, 0 rows with a missing pair. The 5 `other_spelling` pairs are 0x007F1B70's HEAD stand-in lines.
- Tracker against main, fresh before, same at the worktree: 4 moves, as EXPECTED_MOVES.tsv.

## reloc_bindings lines deleted
The 3 delete lines above. None respelt.
