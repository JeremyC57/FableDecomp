# TREEIT_DEC: _Rb_tree_iterator operator-- (and one ++) of five maps, with their insert_unique rows
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names (full symbols in rows.tsv; each is the name the landed hinted insert_unique of the tree already binds, read)
| home | tree (key, value) | hinted row | insert_unique(const V&) row |
|---|---|---|---|
| 004C29F0 -- | void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry | 004C5480 | 004C5040 (renamed) |
| 0078E650 -- | CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo | 00792C40 | 00792A70 (renamed) |
| 00793BB0 -- | CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo | 00797F40 | 00797D70 (renamed) |
| 00B95570 ++, 00B960C0 -- | EEngineRenderLayer, CEngineSceneRenderStats | 00B97370 | 00B96E40 (renamed) |
| 007AC970 -- | CCharString, vector<CCharString> | 007AE870 | 007AE2D0 (self right) |
- The four renamed rows are `CRetailTree<address>` stand-ins today; their right name is the one the hinted row of the same tree binds (read).
## Recipe
1. Homes: `template TIter& TIter::operator--();`, form of landed 0050DF80 (++ of 00B95570: form of 00AD0A30).
2. Hinted rows: shared body, form of landed 00756790 / 00801EC0. Selfs stay.
3. insert_unique(const V&) rows: form of landed 005E91C0. operator-- and _M_insert are called by their shared names; _M_insert is private (AAE).
## Held by A, not in this kit
- 007934F0 and 00798330 (operator[] stand-ins DivineWrathCreatureMap / UnholyPowerCreatureMap): right selfs are in rows.tsv (follow lines). Their present spelling of the hinted insert stays in reloc_bindings.tsv until A releases them.
- 0078FD60 and 00795300 are held too, but only declare: nothing to do.
## Compare before the build (9 lines)
The hinted rows are redone here; 004C5B90 (004C29F0) and 00B97B60 (00B95570, 00B960C0) emit own copies: compare them with the homes.
## Decisions
- 007AC970 needs the string-less opt-ins listed in rows.tsv, or the key compare is not expanded.
- If the shared insert_unique(const V&) does not give the bytes of a CRetailTree row, keep its text and take only the names (local templates with the STLport names).

STATUS: READY TO TRY (compile the 6 homes and the 10 insert rows; two later respells wait for account A)
