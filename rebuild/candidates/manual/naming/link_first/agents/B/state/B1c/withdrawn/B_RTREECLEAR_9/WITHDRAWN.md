# WITHDRAWN (B1c for main, 2026-12-20)

Do not queue or land this kit. Under A's batch-3 ruling (1) (EXTRA_RULES "B batch 3 rulings (advisor)": the positive-witness rule covers tree
clear() pairs; an order taken from one bound pair whose bodies sit in different units is not a witness) its pair order rested only on R-B1-4
(0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear, two different units), and no member run decides it: 0x009AABE0 sits between stand-in _Rb_tree ctors; 0x009AB640 directly follows another tree's _M_find (map<CCharString, CCharString>, 0x009AB5D0); this tree's _M_find 0x009AB560 is one further (parallel adjacency, not a witness).
See CLEAR_AUDIT.md (B1c, next to this file) for the retail neighbours and statuses. The pair stays held on B's side until a positive witness
(a directly adjacent non-stand-in member of the same _Rb_tree instantiation, or a binding) appears.
