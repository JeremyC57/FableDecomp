# TREE_SCOREBOARD: map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, vector<pair<float,CWideString> > >
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names (full symbols in rows.tsv)
- 00565D50 ++ and 005662B0 --: names bound by landed 0056A370 (read). 00566CD0 (vector copy constructor): right, no edit.
- 0056A170: CRetailTree stand-in -> insert_unique(const V&), as 0056A370 binds it (read).
- 0056A680: `map<long, vector<pair<long,..>>>` stand-in -> operator[] of this map, as landed 00563480 and 00563920 bind it (read).
- 0056A0A0: right name, but _M_insert is private in STLport: QAE -> AAE. The two callers follow through the shared header.
- 0056A370: self right.
## Recipe
engine/CTCHeroOnlineScoreboard.h has the nested enum and the member (+0x44): use the opt-ins of landed 005698A0 plus those in rows.tsv.
1. Homes: iterator forms of 00AD0A30 / 0050DF80.
2. 0056A370: form of 00756790. 0056A170: form of 005E91C0. 0056A680: form of 005698A0.
3. The vector copy is declared only everywhere (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): retail calls 00566CD0.
4. 0056A0A0: `private:` in the row's own tree is enough.
## Compare
0056A370 and 0056A680 are the only definers of copies and both are redone here. 00569BC0 (_M_create_node) is right and stays.
## Decisions
- Rename 0056A0A0 in the same kit as 0056A170 and 0056A370, or both callers lose their binding.

STATUS: READY TO TRY (compile the 2 homes and 0056A370, 0056A170, 0056A680, 0056A0A0)
