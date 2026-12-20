# B_LANDTREE_1: three CLandscapeBackgroundTreeNode stand-in selves take their PDB names on the shared header, so their PDB-spelt callers bind them

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_LANDTREE_1.tsv`, `logs/edits.patch`). Built at 2de07db5b9. Gated at 12a01c1522: `KIT_B_LANDTREE_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Rows 0x00BF6130 / 0x00BF6160 / 0x00BF7370 had local-model selves on `CLandscapeBackgroundTreeNode_Retail`, while their
callers (0x00BF7F70, 0x00BE79D0) and the table spell the PDB names, so the callers resolved to copies elsewhere: the header's inline
GetPatch / GetSplitBranch, which the landscape rows emit as pick-any copies (group 2, wrong binding).

**Rows (3).** Self respells onto engine/CLandscapeBackgroundTreeNode.h (Ego_r.pdb + FableWin.pdb names), with the setup of the landed
GetEdgeStrip row 0x00BF6930.
- 0x00BF6130 `?GetPatch@CLandscapeBackgroundTreeNode@@QAEPAVCLandscapeBackgroundPatch@@XZ`: the header's in-class inline, emitted through
  an explicit-instantiation address-of helper (scaffolding comment), rule-3 form (b). MATCH. Copy IDENTICAL: 0x00BF6930's.
- 0x00BF6160 `?GetSplitBranch@CLandscapeBackgroundTreeNode@@QAEPAVCLandscapeBackgroundSubNodeSplitBranch@@XZ`: the header's inline
  (FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP, which names this address), same helper form (b). MATCH. Copy IDENTICAL: 0x00BF6930's.
- 0x00BF7370 `?SetVisibilityFlagAndUpdateParentChain@CLandscapeBackgroundTreeNode@@QAEX_N@Z` (symbol map P2): the member the header
  declares, defined inline in the row and emitted through an address-of helper (rule-3 form (a)): its retail TU-mate 0x00BF6AC0 emits a
  pick-any copy (the first gate stopped at step 6b on a strong home), and this row's COMDAT is comdat_cmp IDENTICAL to it. VisibleLastFrame +0xE4, VisibleLastFrameHasBeenUpdated +0xE5, Parent +0x9C, then the
  parent's private UpdateParentChainVisibilityFlag (0x00BF6AC0, the spelling the table already binds there). RELOCATION_MATCH.

**Headers.** engine/CLandscapeBackgroundTreeNode.h: one guarded default-off add-only opt-in,
`FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_VISIBILITY`, declaring SetVisibilityFlagAndUpdateParentChain and the private
UpdateParentChainVisibilityFlag (Ego_r / FableWin spellings); no layout change. Only 0x00BF7370 turns it on.

**Table.** No change.

**Link items cleared (3 addresses, group 2 wrong binding).** 0x00BF6130, 0x00BF6160, 0x00BF7370.

**Home changes.** 0x00BF6130 GetPatch and 0x00BF6160 GetSplitBranch: form (b) (header inline + address-of helper); 0x00BF7370
SetVisibilityFlagAndUpdateParentChain: form (a) (inline in the row + address-of helper). No copy retired.

**Rows touched that are in band, not on B_LIST.** None.

**Tracker note.** 0x00BF6130 and 0x00BF6160 stay split_fixable after the respell: binder 0x00BF6D50 still calls the stand-in aliases
`?GetPatch@Tree@Native@@QAEPAUPatch@2@XZ` / `?GetSplitBranch@Tree@Native@@QAEPAUSplit@2@XZ` (group 4 alias spellings, not this kit's).
Their group-2 wrong binding (0x00BF7F70's PDB-spelt calls) is cleared.

**Moves.** See EXPECTED_MOVES.tsv.

**Left.** 0 lines.

## Landing
- Queue subject: `land: three CLandscapeBackgroundTreeNode stand-in selves (GetPatch, GetSplitBranch, SetVisibilityFlagAndUpdateParentChain) take their PDB names on the shared header, so their callers bind them, 3 rows (B kit B_LANDTREE_1)`
- Body: `Link-first group 2 (account B, B2): the three selves were local CLandscapeBackgroundTreeNode_Retail stand-ins while 0x00BF7F70 / 0x00BE79D0 spelt the PDB names. GetPatch and GetSplitBranch now emit the header inlines through address-of helpers (copies IDENTICAL); SetVisibilityFlagAndUpdateParentChain is defined on the header, declared by a guarded opt-in with its private callee. Built at 2de07db5b9.`
