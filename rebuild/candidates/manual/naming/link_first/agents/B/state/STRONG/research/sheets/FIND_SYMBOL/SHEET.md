# FIND_SYMBOL: __find_if of CSymbolMap::RemoveSymbolsOfGroupType (home 009E6A70)
Nothing was compiled. 2 rows edited.
- The predicate is CPred_HasGroupName (Ego_r.pdb: Name CCharString +0, operator()(const pair&)); Ego_r also names `remove_if<..,CPred_HasGroupName>`, the landed binder 009E7380. The home invented `struct CSymbolGroupEquals` for the same functor.
- 009E6A70: rename the functor and its member, `struct` -> `class` with `public:`. Only a type name changes.
- 009E7380 has a same-TU copy of __find_if whose predicate is an undefined member, so its copy is not the home body. Give both rows the same predicate text (the home's inline CCharString compare). Then the copy equals the home.
- If the visible predicate changes 009E7380 (110 bytes), keep operator() declared there: the names are right either way, but the copy differs. That case NEEDS the opt-in declaration form of __find_if; report it.
- The other retail caller 009E6F4C lies in code without a landed row.

STATUS: READY TO TRY (compile both; the copy in 009E7380 against 009E6A70)
