# HEROLOGBOOK_TREE: map<ECategory, vector<CHeroLogBookEntry> >: _M_insert and hinted insert_unique
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0047c500 ?_M_insert@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHe. Bound under this name by landed 0047C720 and 0047C8C0 (CHeroLogBook::LogEntries, Ego_r).
- 0047c8c0 ?insert_unique@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry. Self right. Its one wrong binder 0047CB50 (map operator[]) is a home of HDR_MAPINDEX_3.
## Rows to edit (1; symbols, drafts and opt-ins: rows.tsv)
- 0047c500 (home): local model gets the full STLport argument lists (draft in src/); the vector copy constructor 0047BB90 then also has its right name
## Header edits
- none
## Settled, do not decide again
- 0047C500 can land alone.
## Read or inferred, other groups
- 0047BB90 is a model home of SR20; its only wrong binders are 0047C500 (fixed here), 0047CB50 (HDR_MAPINDEX_3) and 00619950.

STATUS: READY TO TRY (compile 1 row)
