# TREEIT_DEC: _Rb_tree_iterator operator-- (and one ++) of five maps, with their insert_unique and _M_insert rows
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked. Corrected 2026-12-22 (SR24): drafts in src/, five _M_insert / _M_create_node rows added.
## Names (full symbols in rows.tsv; each is the name the landed hinted insert_unique of the tree already binds, read)
| home | tree (key, value) | hinted row | insert_unique(const V&) row | _M_insert row |
|---|---|---|---|---|
| 004C29F0 -- | void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry | 004C5480 | 004C5040 (renamed) | 004C4F70 (renamed), with 004C4A20 |
| 0078E650 -- | CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo | 00792C40 | 00792A70 (renamed) | 007929A0 (Q -> A) |
| 00793BB0 -- | CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo | 00797F40 | 00797D70 (renamed) | 00797CA0 (Q -> A) |
| 00B95570 ++, 00B960C0 -- | EEngineRenderLayer, CEngineSceneRenderStats | 00B97370 | 00B96E40 (renamed) | 00B96D70 (right, no edit) |
| 007AC970 -- | CCharString, vector<CCharString> | 007AE870 | 007AE2D0 (right, no edit) | 007AE1D0 (renamed) |
- `_M_insert` is private in STLport (letter A). As soon as an insert row stands on the shared header it calls the private name, so the _M_insert rows must follow in the same kit. The old sheet missed them.
- 004C4F70 / 004C4A20 spell allocator as a struct and the iterator without its traits; 007AE1D0 spells the iterator without its traits (read). The new name is the one their callers bind, with the private letter.
## Rows to edit (20)
1. Homes (6): src/<address>.cpp. One explicit instantiation each. The two spell rows copy the landed ++ of the same trees (00793A00, 0078E3F0): same headers, only the operator differs.
2. insert_unique(const V&) (4): src/. Form of landed 005E91C0. If operator-- is expanded, add FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE (landed 00756250 has it).
3. Hinted rows (5): src/, form of landed 00756790 / 00801EC0. If the bytes do not come, keep the landed text and add only `private:` before and `public:` after the _M_insert declaration: that corrects the only wrong callee.
4. _M_insert / _M_create_node (5): word edits in the landed text, given in rows.tsv. No code change.
## Settled, do not decide again
- PerCreatureInfo is private and CMeshEffectPriorityEntry protected. Written out in full in the explicit instantiation the name compiles (landed 00793A00, 0078E3F0); through a typedef it does not (C2248, note in landed 00990430). So no typedefs in these drafts. For the mesh tree only: if the full spelling is refused, use the derived helper of landed 004C5B90.
- No local model of CTCDivineWrath / CTCUnholyPower / CTCGraphicAppearance in a new text; the two _M_insert rows keep the one they have.
- One iterator per retail address; element type from the caller tree. An explicit instantiation from the shared header is outside rule 3.
- 007934F0 and 00798330 have landed with their right names (include rows of 0078FD60 / 00795300) and bind the shared hinted insert_unique: nothing to do. The old "line STAYS" table lines are gone at HEAD.
- Retail callers of all 20 addresses: only rows of this sheet (read, all rel32 calls). No class-table slot.
## Compare
compare.tsv. 004C5B90 (004C29F0) and 00B97B60 (00B95570, 00B960C0) emit own copies under the names they already have; nothing new is gained there.
## Claims
Already claimed by B: all but 004C4F70, 004C4A20, 007929A0, 00797CA0, 007AE1D0. These five are free (no claim, not in flight at A): claim them first.

STATUS: READY TO TRY (compile the 15 drafts and the 5 word edits; the trees are independent, one that fails does not hold the others)
CHECKED AT 5af3fec296
