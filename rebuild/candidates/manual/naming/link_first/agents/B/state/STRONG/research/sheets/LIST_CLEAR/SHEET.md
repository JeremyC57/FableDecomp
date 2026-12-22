# LIST_CLEAR: two list clears: NUISystem::CList::GPreviousSelected and the message list

## Names
- 004855a3 ?clear@?$_List_base@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAEXXZ (right at HEAD). Sources: ten landed binders; Ego_r / FableWin name the list 0x013B8A98 (NUISystem::CList::GPreviousSelected) and its accessor type. Self right.
- 004a9cf0 ?clear@?$_List_base@VCMessageEvent@@V?$allocator@VCMessageEvent@@@std@@@std@@QAEXXZ (right at HEAD). Sources: three landed binders, engine/CMessageEventManager.h (Ego_r type). Self right.

## Rows to edit (4; symbols and opt-ins: rows.tsv)
- 0047d78b (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIST_CLEAR/src/0047d78b.cpp): g_UIList becomes the static CList::GPreviousSelected cleared through the inline CList::ClearPreviousSelected (both PDBs, landed 0048573d); std::list from the shared header, above the size pragma.
- 0047e07f (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIST_CLEAR/src/0047e07f.cpp): the same for g_frontEndNodeList; it includes the shared header already.
- 004a0220 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIST_CLEAR/src/004a0220.cpp): CMessageList becomes std::list<CMessageEvent> (the type of CMessageEventManager::Messages).
- 004ad650 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIST_CLEAR/src/004ad650.cpp): this is CMessageEventManager (a reference, then the list; FableWin has both names); new self.

## Settled: do not decide again
- The list's head pointer is its only member, so the object layout does not change.
- The class CList with its static only is a narrow model in both rows. If the gate refuses it beside engine/NUISystem_CList.h, declare `extern std::list<NUISystem::CList*, std::allocator<NUISystem::CList*> >` under the present global name: the clear binds right either way.

## Read or inferred
- Read: sources, PDB names, the shared header.
- Inferred: 004ad650 is that class from member types and size of the call list; nothing in the image refers to it.

STATUS: READY TO TRY (compile 004ad650 and 0047d78b; the other two are respells)
