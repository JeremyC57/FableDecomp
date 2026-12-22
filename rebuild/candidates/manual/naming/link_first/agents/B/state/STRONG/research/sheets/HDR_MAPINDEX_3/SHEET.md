# HDR_MAPINDEX_3
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 0047cb50 (speed, 207 bytes): `public: std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry>> & __thiscall std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator...`. Sources: Ego_r/FableWin; 1 landed binders. 
- 0051bf90 (speed, 200 bytes): `public: std::list<CThingAICreature *, std::allocator<CThingAICreature *>> & __thiscall std::map<CThingBuilding *, std::list<CThingAICreature *, std::allocator<CThingAICreature *>>, std::less<CThingBuilding *>, std::allocator<st...`. Sources: Ego_r/FableWin; 3 landed binders. 
- 0052b8b0 (speed, 178 bytes): `public: std::pair<CCharString, CWideString> & __thiscall std::map<unsigned __int64, std::pair<CCharString, CWideString>, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, std::pair<CCharString, CWide...`. Sources: Ego_r/FableWin; 2 landed binders. 
- 005812df (size, 111 bytes): `public: CTCHeroStats::MirroredCriminalStatus & __thiscall std::map<CCharString, CTCHeroStats::MirroredCriminalStatus, std::less<CCharString>, std::allocator<std::pair<CCharString const, CTCHeroStats::MirroredCriminalStatus>>>::...`. Sources: Ego_r/FableWin; 4 landed binders. 
- 005b30bb (size, 69 bytes): `public: long & __thiscall std::map<long, long, std::less<long>, std::allocator<std::pair<long const, long>>>::operator[](long const &)`. Sources: FableWin; 2 landed binders. Self right. 
## Rows: 14 at most to edit (8 certain, 5 only if the compare differs, 1 mode mismatch)
- certain: 0047cb50 0051bf90 0052b8b0 0057d990 0057d9fd 0057daf5 005812df 006e79e0
- compare first, likely no edit: 0047a9f0 005029a0 00521a90 005253f0 005a30a1
- mode mismatch, edit: 0057dc22
- measured equal, NO edit: 00502e90
- switches used: FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (stlport/fable_map.h). Define before the first include of that header.
- have a claim line, ask first: 0047a9f0
- also named in a kit or older sheet: 0047a9f0 (UNIT_0066bc10)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 4 homes and the edited binders)
