# TREE_BOUNDS: 21 search members of tree / vector maps (bounds, find, UpperBound, LowerBound) and their near family under their own names
Replaces TREE_MEMBERS_1, TREE_BUILDING_FIND and SCREENEFFECT_SET. Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
Drafts for all 21 are in src/; no draft has been compiled. The recipe, the form row and the fallback per row are in rows.tsv.
## A. 15 homes that share an old self with another row. Do these first
- _M_lower_bound / _M_upper_bound, size code, string key: 0047547d 004754c6 (map<CCharString,long>), 00475d07 00475d50 (map<CCharString,EGameAction>). Form of landed 00475861 (same EGameAction tree, shared headers, own inline speed copy of the compare).
- These four now define the strong free function ?Compare_00411570@@YIJPBD0@Z; the drafts do not. src/fallback/ has the landed text on a local tree model: ask first, a local model in several rows is refused.
- _M_lower_bound, size code, integer key: 0042ae0e map<NUISystem::CManager::EUsedKeys,long>, 00593375 map<long,NUISystem::CComponent*>. Form of landed 00cd28f4.
- _M_lower_bound, speed code, string key: 009d2ba0 map<CCharString,CArray<unsigned long> >, 00a2ac30 map<CCharString,CArray<CMeshDataBank::CLipSyncEntry> >. Form of landed 006bcec0.
- CVectorMap::UpperBound: 00819fd0 (CSkeletalMorphs::CEntry, const), 0086a8d0 (CRandomAppearanceMorph::CTextureMorph, const), 009b2190 (CDefClassBase::CSubDefInfo, non-const). 009b2190 is not in my list; it shares the old self of the other two.
- CVectorMap::LowerBound on the script bindings: 00cba190 (non-const), 00cba1f0 (const). Which is which: read from the retail callers (rows.tsv, Identity lines of the drafts).
- find<K>: 00513420 map<CThingBuilding*,list<CThingAICreature*> >, 008839e0 set<CStackEntry*> (const).
## B. 6 rows with a wrong name of their own (they do not block; same kit when the draft matches)
- 00cd39b1 map::operator[] and its callee 00cd367c map::insert(hint) of map<CCharString,EScriptActiveStatus>.
- 00475026 CPersistContext::TransferMap<long,CCharString>: port of landed 0047550f. Second choice in rows.tsv keeps the text and changes the name only.
- 0047536c erase(key), 004753b1 distance, 008ae380 erase(first,last): name edits.
- If one fails, leave it; no row of part A depends on it.
## Callers
- No caller needs an edit: each binds the right name already or a private stand-in ("alias, leave" in rows.tsv).
- No class-table slot holds any of the 21: their addresses do not occur as a pointer in any section of the retail exe (read).
- Call sites at 0042b89c 0042bff7 005004a5 00505239 005143cb 005146b5 00515ab5 00593b7b 00593ffc 0088409b 009b5d8c 009d32e5 009d3a05 00a2b925 00a2bfa5 00cbaf2a 00cbaf5a: no landed row binds the home there, so nothing to edit.
## Settled, do not decide again
- The bounds return _Link_type and are private (ruling R7d). Explicit instantiation of a shared-header template is outside rule 3.
- Names in the drafts come from a small name generator checked against landed selfs; 7 of the 21 names are already bound by a landed caller at HEAD (009d2ba0 0086a8d0 009b2190 008839e0 008ae380 00cd39b1 00475026).
- 0042d131 has landed its right name and is dropped.
## Open points with other sheets
- 00475026: HDR_STRINGEQ edits it too (operator== only, same self). With differing copies allowed that edit is not needed for the link. Whoever builds second starts from the first landing. STLHOMES_1 lists it without an edit.
- 00cba190: ACTIVESCRIPT names it as callee home with the same new name; the edit is here.
- 004c3760 and 00a2adc0 also carry the old self ?find@CRetailTree_ulongkey@@.. of 00513420 / 008839e0. They are in TREE_BOUNDS_2.
- 6 more rows define ?Compare_00411570@@YIJPBD0@Z strongly: they are in TREE_BOUNDS_2.
## Claims
- All 21 are claimed by B (009b2190 since bc8ee7efb0); none is held by A.

CHECKED AT 5af3fec296
STATUS: READY TO TRY (part A first, then B)
