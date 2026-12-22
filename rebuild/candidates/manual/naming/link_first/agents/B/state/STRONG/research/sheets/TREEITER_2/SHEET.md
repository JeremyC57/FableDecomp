# TREEITER_2: the same fix for the two trees whose insert_unique account A holds
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00a7e730 ??F?$_Rb_tree_iterator@U?$pair@QBVCANavQuadTreeNode@@J@std@@U?$_Nonconst_traits@U?$pair@QBVCANavQuadTreeNode@@J@std@@@2@@std@@QAEAAU01@XZ. Only caller 00A819B0. Tree: parameter type of AddToIndexTable (FableWin.pdb), landed 00A80C20 agrees (read).
- 00a819b0 ?insert_unique@?$_Rb_tree@PBVCANavQuadTreeNode@@U?$pair@QBVCANavQuadTreeNode@@J@std@@U?$_Select1st@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@U?$less@PBVCANavQuadTreeNode@@@3@V?$allocator@U?$pair@QBVCANa. Name already bound by landed 00A789F0 and 00A78B20 (read). HELD BY A.
- 00be0310 ??F?$_Rb_tree_iterator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@QAEAAU01@XZ. Only caller 00BE0BF0. Tree: Ego_r layout CEngineStaticMapFileBlockManager.Blocks; landed 00BE0B20 agrees (read).
- 00be0bf0 ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Select1st@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@U?$less@J@2@V?$allocator@U. Name already bound by landed 00BE06B0 (read). HELD BY A.
## Rows to edit (5; symbols, drafts and opt-ins: rows.tsv)
- 00a7e730 (home): explicit instantiation of the shared operator-- (draft in src/, form of landed 0050DF80); strong -> pick-any
- 00a819b0 (home): explicit instantiation of the shared insert_unique(const V&) (draft in src/, form of landed 005E91C0); it calls the iterator operator-- and _M_insert by their right names; strong -> pick-any
- 00be0310 (home): explicit instantiation of the shared operator-- (draft in src/, form of landed 0050DF80); strong -> pick-any
- 00be0bf0 (home): explicit instantiation of the shared insert_unique(const V&) (draft in src/, form of landed 005E91C0); it calls the iterator operator-- and _M_insert by their right names; strong -> pick-any
- 00a787d0: name only: its nested spelling _Rep_type / iterator of std::map comes from a local map; use std::map<const CANavQuadTreeNode*, long> from stlport/fable_map.h as landed 00A789F0 does (engine/CNavQuadTreeNode.h)
## Settled, do not decide again
- Same drafts and rules as TREEITER_1. CFileBlock is a struct in the landed names (letter U).
## Read or inferred, other groups
- The iterators alone could land now, but their only binder would then still use the old local name: do both together.

STATUS: WAITS (for account A's rows 00A819B0 and 00BE0BF0; then READY TO TRY)
