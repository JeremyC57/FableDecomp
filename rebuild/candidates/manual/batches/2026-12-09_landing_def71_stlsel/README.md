# Landing def71_stlsel (2026-12-09, account A, agent DEF71)

B's queued STLport self fixes on two A rows: the placeholder-element `vector<CUnprovenElement_<addr>*>::_M_insert_overflow` selves become
0x0084B6E0 `vector<CTCPerceiveThing*>` and 0x009CA950 `vector<NGameText::CDataBankEntry*>`, through the explicit instantiation of
stlport/fable_containers.h instead of a row-local namespace std. The table already bound both spellings (witnesses 0084ba50, 009caa30).
No header or table change. Tracker: both split_unknown -> agree_std.
Inferred: 0x009CA950's element type rests on its caller alone (CDataBank::Entries.push_back); all 40 bodies of the family are byte-identical.
