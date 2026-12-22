# LIGHTNING: 007a16f0 InitialiseBeams calls 007a0d90 GetTargets by its right name
## Names
- 007a0d90 CTCWillLightning::GetTargets and 007a16f0 InitialiseBeams: both in Ego_r.pdb and FableWin.pdb; selves unchanged.
- 008023a0 CTCTargetingPlayer::SetAsPickUpNewLockTarget: FableWin.pdb and the Ego_d carve have it; the landed self is a free __fastcall function and changes.
- 007a16f0 calls stand-ins for 007a0d90 (row-local CRetailList / CThingPtrList), 007a1380 (class without its owner) and 008023a0.
## Rows to edit (rows.tsv)
- 007a0d90: owner unit. It takes the body of InitialiseBeams after GetTargets; the text of GetTargets changes at two places only: inline_depth(0) around the closing brace of the new-beam arm, with that arm in its own block. ~CCountedPointer is called there in GetTargets and expanded in InitialiseBeams, so FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR goes.
- 008023a0: member function on the shared class, with the member names of the header.
- 007a16f0: thin row, Leaf line and #include of the 007a0d90 source.
## Header edits (SR14/recipes/headers.patch, only these two files)
- engine/CIntelligentPointer.h: FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_DTOR_FORCEINLINE. inline_depth(0) stopped the two CIntelligentPointer<CThing> temporaries from being expanded; the forced destructor is still expanded at that depth, so both calls go to ??1CBaseIntelligentPointer 00a01c10 as in the landed row. This was the one thing SR12 could not solve.
- engine/CTCTargetingPlayer.h: FABLE_RETAIL_CTCTARGETINGPLAYER_SETASPICKUPNEWLOCKTARGET, declares it; together with ..._SETASTARGETNEXTTHINGINDIRECTION it also gives TargetNextThingMethod its enum type (no layout change).
## Settled
- One object, both functions strong: no pick-any copy of a strong home, no debt line. The three differing pick-any copies in compare.tsv are in the landed object already.
- Gained pick-any copies are the std::list<CThing*> members of the caller's local list; none differs from its home.
- Three reloc_bindings.tsv lines go (tables.tsv). The behaviour test of 007a16f0 uses row-local models and defines its own GetTargets: it must be rewritten for the owner unit, where GetTargets is real; this is the largest part of the work.

STATUS: READY (compiled in SR14's tree: 007a0d90 RELOCATION_MATCH with both functions equal to retail, 008023a0 RELOCATION_MATCH; the thin row, full definer check, gate and tests not run)
