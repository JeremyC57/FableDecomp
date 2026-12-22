# LIST_OBSERVER: std::list<NUISystem::CObserver*> members (homes 0042AC25, 0055CE90; 0055CF50 beside them)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0042AC25 (list_T_0042ac25 stand-in) -> `~_List_base<CObserver*>`: called twice by CObservable::SetEvent 0055CB10 on its local copies of the observer lists (read); 0042B702 is the 5-byte jump to it, so by the rule of sheet LISTDTOR this one is the base destructor and 0042B702 would be ~list (no landed row).
- 0042A1E3 -> `clear` of the same base; its only caller is 0042AC25 (read). No landed row, binding line only.
- 0055CE90 (_M_insert_dispatch) and 0055CF50 (copy constructor): right, no edit.
## Rows to edit (3; symbols and opt-ins in rows.tsv)
1. 0042AC25: exact form of landed 0042AB1C (same function for CActionParam*).
2. 0055CBE0 SetOwnedEvent: local non-template list -> std::list<CObserver*>. The noinline dispatch body must equal 0055CE90; if the bytes hold with the declaration, prefer that.
3. 0055CB10 SetEvent: the call is ~_List_base, not ~list. Second copies are the point here: it is a speed-mode row, the home is size mode, so any visible ~_List_base body is a differing copy. Declare it only. Its copy-constructor body differs from 0055CF50 already at HEAD (own loop v a call of the dispatch, read): declare it, or take the text of 0055CF50.
- If 0055CB10 needs a visible destructor body to keep its bytes, leave that row as it is and keep its old binding line; the other two rows do not depend on it.
## Held by A
- 0042BEC0 binds 0042AC25 as Part::Release. That row is the destructor of NUISystem::CObservable (two lists destroyed; jumped to from ~CManager 0041E641, which binds `??1CObservable@NUISystem@@QAE@XZ`, read). It is in SIDE_FINDINGS.tsv. Its old binding line stays until A releases it.
## Compare before the build (compare.tsv)
- 0041E3F6 and 0041E641 emit `~_List_base` copies: against the new home, 23 bytes. Both are size mode.
- 0041E3F6, 0041E641 and 0042BE7B also emit `~list`; that is another name (0042B702), nothing to compare with the home. The measured "5 v 23, DIFFERENT" of 0041E3F6 is that jump, not a fault.

STATUS: READY TO TRY (compile 0042AC25, 0055CBE0, 0055CB10; compare the copies of 0041E3F6 and 0041E641)
