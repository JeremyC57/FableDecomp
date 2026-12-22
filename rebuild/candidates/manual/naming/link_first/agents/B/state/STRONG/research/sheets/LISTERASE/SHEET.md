# LISTERASE: std::list::erase: list<long> and the lists of CTCVillage
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00429b02 public: struct std::_List_iterator<long, struct std::_Nonconst_traits<long>> __thiscall std::list<long, class std::allocator<long>>::erase(struct std::_List_iterator<long, struct std::_Nonconst_traits<long>>). Name already bound by landed 005791B5 and 005B43A2; caller 0041D8A8 RemoveThingActionParam erases from a list<long> too (read).
- 004b7ca0 ?erase@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentP. The five sibling homes 0065DDB0 0065DE1D 0065DEE4 0065DF69 0065E073 are landed in exactly this form for the other element types (read).
## Rows to edit (9; symbols, drafts and opt-ins: rows.tsv)
- 00429b02 (home): explicit instantiation of the shared list::erase (draft in src/, form of landed 0053C7B9); strong -> pick-any
- 004b7ca0 (home): explicit instantiation of the shared list::erase (draft in src/, form of landed 009E47E0, same 45 bytes); strong -> pick-any
- 0065b6dd: local SListNode / SListIterator / SList become std::list<CIntelligentPointer<X> > and its iterator, with STLport names (class text of landed 0065DE8A plus the traits parameter, or engine/CTCVillage.h with the shared list); same members, `erase` declared only. Six erase names become right. find() keeps its local form: the six find homes 0065F4E2..0065F5AA have stand-in selves and are not in this list
- 0065de8a: name only, NOT in the list, claim it: its local `template <class _Tp> struct _List_iterator` becomes `template <class _Tp, class _Traits> struct _List_iterator`, iterator = _List_iterator<_Tp, _Nonconst_traits<_Tp> >. Then its erase binding is the landed self (list of CThing)
- 0065dddb: name only, NOT in the list, claim it: its local `template <class _Tp> struct _List_iterator` becomes `template <class _Tp, class _Traits> struct _List_iterator`, iterator = _List_iterator<_Tp, _Nonconst_traits<_Tp> >. Then its erase binding is the landed self (list of CThingBuilding)
- 0065de48: name only, NOT in the list, claim it: its local `template <class _Tp> struct _List_iterator` becomes `template <class _Tp, class _Traits> struct _List_iterator`, iterator = _List_iterator<_Tp, _Nonconst_traits<_Tp> >. Then its erase binding is the landed self (list of CThingAICreature)
- 0065df0f: name only, NOT in the list, claim it: its local `template <class _Tp> struct _List_iterator` becomes `template <class _Tp, class _Traits> struct _List_iterator`, iterator = _List_iterator<_Tp, _Nonconst_traits<_Tp> >. Then its erase binding is the landed self (list of CThingObject)
- 0065df94: name only, NOT in the list, claim it: its local `template <class _Tp> struct _List_iterator` becomes `template <class _Tp, class _Traits> struct _List_iterator`, iterator = _List_iterator<_Tp, _Nonconst_traits<_Tp> >. Then its erase binding is the landed self (list of CThingTrackNode)
- 0065e09e: name only, NOT in the list, claim it: its local `template <class _Tp> struct _List_iterator` becomes `template <class _Tp, class _Traits> struct _List_iterator`, iterator = _List_iterator<_Tp, _Nonconst_traits<_Tp> >. Then its erase binding is the landed self (list of CThingMarker)
## Settled, do not decide again
- The erase name carries the iterator traits (U?$_Nonconst_traits); the short form that the six list::remove rows bind names nothing.
- The rows 0065DE8A.. only declare erase, so nothing new is emitted there.
- The two homes and the six remove rows are independent of 0065B6DD.
- Copies of 00429B02: retail has it from a size TU (32 bytes); speed TUs emit 34. If step 6b stops on 006823D0, 00682810, 00683B00, 00846100 or 00846410, give that row FABLE_RETAIL_HEAD_DEED_PASS29 (landed in 00683770: the shared header then compiles the list<long> functions in size mode); its leaf must stay as it is. 00AC8170 and 00BBDA70 have own text: compare only.
## Read or inferred, other groups
- Read: all selves, bindings and call sites. Inferred: the two drafts; that 0065B6DD keeps its bytes (types only).
- SR21's LISTBASE_1 / LISTCLEAR_1 do not touch these rows.

## Check against the present HEAD (SR26)
- 0065b6dd (find side) is the one row left; it binds private names: alias, leave.
- 00655a2e (list<long>::pop_front) is a home of STLHOMES_1. 0041d8a8 declares the shared list<long>::erase at HEAD: no edit.

STATUS: BUILT ELSEWHERE: kit B_SH_RANGEHOMES_1 (B4) holds the two homes and the six remove rows; do not build this sheet
CHECKED AT 5af3fec296
