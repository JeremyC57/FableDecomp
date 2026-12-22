# COMBOSOUND: PlayCombatMultiplierSound and GetSoundCriteriaStringFromMap of the CTCHeroExperience unit

## Names
- 006d7640 ?PlayCombatMultiplierSound@?A0x13b4fd5c@@YIXAAVCThing@@ABV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@J@Z. Sources: Ego_r.pdb, the same function in ?A0x95990025 with std::map<long, CDefString, less<long>, allocator<pair<const long, CDefString> > >; the landed selves use a two-argument map.
- 006d75c0 ?GetSoundCriteriaStringFromMap@?A0x1d734613@@YI_NABV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@JAAVCCharString@@@Z. Sources: Ego_r.pdb, the same function in ?A0x95990025 with std::map<long, CDefString, less<long>, allocator<pair<const long, CDefString> > >; the landed selves use a two-argument map.

## Rows to edit (4; symbols and opt-ins: rows.tsv)
- 006d7640 (draft, NOT compiled: /opt/fable_lane/sr/sheets/COMBOSOUND/src/006d7640.cpp): give the row-local std::map (line 88) its full parameter list by adding "template <class T> struct less" and "allocator" and "pair" as default arguments: template <class K, class V, class C = less<K>, class A = allocator<pair<const K, V> > > class map. No layout change (the key-compare word stays).
- 006d75c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/COMBOSOUND/src/006d75c0.cpp): the same parameter list in its local map.
- 006d7f20: type the four sound members of the local CHeroExperienceDef as std::map<long, CDefString> (stlport/fable_map.h, 12 bytes) in place of CComboMultiplierSounds, declare namespace { void __fastcall PlayCombatMultiplierSound(CThing& thing, const std::map<long, CDefString>& sounds, long multiplier); } and pass *ParentThing.
- 006d80e0: the same three edits (members lines 38-40, declaration line 24; it passes *ParentThing already).

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- 006d7640 also defines its own body of 006d75c0 (lines 114-125): with both map lists changed the pair stays one name; that copy is the callee body the match needs.
- 006d7640 is also a definer row of sheet UNIT_0066bc10: whichever lands second takes the text of the first (the two edits do not touch the same lines).
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 006d7640 (owner), 006d75c0, 006d7f20, 006d80e0.

## Read or inferred
- Read: all four sources.
- Inferred: that std::map members in a class with only offsets used do not change 006d7f20 / 006d80e0 (the map destructor and constructor are never needed there).

STATUS: READY TO TRY (all four rows; the selves of the two homes change by template arguments only)
