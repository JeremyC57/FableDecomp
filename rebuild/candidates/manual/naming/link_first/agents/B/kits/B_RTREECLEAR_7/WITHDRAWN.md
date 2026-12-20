# WITHDRAWN (B1c for main, 2026-12-20)

Do not queue or land this kit. Under A's batch-3 ruling (1) (EXTRA_RULES "B batch 3 rulings (advisor)": the positive-witness rule covers tree
clear() pairs; an order taken from one bound pair whose bodies sit in different units is not a witness) its pair order rested only on R-B1-4
(0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear, two different units), and no member run decides it: neither body has a tree-member neighbour. The only real hint is container-side: 0x00AD6560 directly follows map<unsigned long, CContractionReference>::operator[] 0x00AD64C0 (agree_pdb), which leans to higher = map::clear, the REVERSE of this kit's order; a container-side neighbour alone is not a witness (A log 2657), so no reversed kit is offered.
See CLEAR_AUDIT.md (B1c, next to this file) for the retail neighbours and statuses. The pair stays held on B's side until a positive witness
(a directly adjacent non-stand-in member of the same _Rb_tree instantiation, or a binding) appears.
