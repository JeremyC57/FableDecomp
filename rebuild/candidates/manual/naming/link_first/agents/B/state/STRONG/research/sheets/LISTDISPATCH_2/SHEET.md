# LISTDISPATCH_2: list range insert for CClass* and CIntelligentPointer<CThingAICreature>
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00517130 ??$_M_insert_dispatch@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@?$list@V?$CIntelligentPointer@VCThingAICre. Name already bound by landed 00519420 (read).
- 00a37800 ??$_M_insert_dispatch@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@std@@@?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@QAEXU?$_List_iterator@PAVCClass@@U?$_Nonconst_traits@P. Name already bound by landed 00A37A00 (read).
- 00517590 ??0?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@QAE@ABU01@@Z. NOT here: edited in TREE_BUILDING, which gives it this name (already bound by landed 0051AA00).
## Rows to edit (4; symbols, drafts and opt-ins: rows.tsv)
- 00517130 (home): explicit instantiation of the shared _M_insert_dispatch (draft in src/, form of landed 00ADCC80). Fallback: keep the text and give the iterators their template form (_List_iterator<T, _Const_traits<T> >) and list its allocator, as landed 00519420
- 00a37800 (home): explicit instantiation of the shared _M_insert_dispatch (draft in src/, form of landed 00ADCC80). Fallback: keep the text and add `class A = allocator<T>` to the local list
- 00a37940: name only: list gains `class A = allocator<T>`; its own self, its erase 00A37720 and its insert dispatch become right (landed 00A37C40 already binds this self)
- 00a37b50: name only: the same allocator parameter on the local list
## Settled, do not decide again
- 00A37A80 (SList_00a37940) is held by A and 00A37BE0 uses CList: stand-in callers of 00A37940, covered by the alias table.
- HDR_LISTDISPATCH handles 005152C0 (C2DLineF); no row in common.
## Read or inferred, other groups
- Read: sources and bindings. Inferred: the two drafts.

STATUS: READY TO TRY (compile the 2 drafts; 00A37940 and 00A37B50 are name-only)
