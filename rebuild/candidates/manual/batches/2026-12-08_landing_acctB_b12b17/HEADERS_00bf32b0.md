# 0x00BF32B0 header overlay (B12B run 17)

## engine/CEngineTreeFiler.h -- FABLE_RETAIL_CENGINETREEFILER_KEYWALK (add-only; needs FABLE_RETAIL_CENGINETREEFILER_INLINES)
Copied from the repo header at run time; one new `#ifdef` section at the end of the class's `_INLINES` part, default branch
token-identical. Adds the public header inlines `unsigned long NextKey(unsigned long id)` and `unsigned long FirstKey()`.
- Names: FableWin.pdb ?NextKey@CEngineTreeFilerBase@@QAEKK@Z (0x02EEFFD0), ?FirstKey@CEngineTreeFilerBase@@QAEKXZ (0x02EF0070)
  (one PDB name set; Ego_r inlines both).
- Text: FableWin's /Od bodies. NextKey tests the key first (`cmp [ebp+8],0`), then copies it to node and loops with no loop test
  (`for (;;)`): ChildListHead, else NextSibling, else `Parent && Parent->NextSibling` (Parent read twice), else return 0; then
  `if (node->IsLeaf) return node`. FirstKey is `return NextKey((unsigned long)BaseNode);` (FableWin calls NextKey with [this]).
- Retail: unreferenced out-of-line copies 0x00BF31D0 (NextKey, 57 bytes) and 0x00BF3210 (FirstKey, 51 bytes); the row's object emits
  both byte-identical (EQ). An earlier own-walk form of NextKey (do/while(!IsLeaf), node null test) gave 211v196 even when fully
  inlined; this text gives RELOCATION_MATCH.
- pin_asserts: pinned 0 (no FABLE_STATIC_ASSERT_AT moved).
