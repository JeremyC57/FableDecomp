# runs/hs2 (DEF33 scope 2, HELD): 0x006D8B00 CTCHeroExperience::OnInitialActivate (slot 6) ported; needs a stlport/fable_containers.h grant

Self ?OnInitialActivate@CTCHeroExperience_Retail@@QAEXXZ -> Ego_r.pdb + FableWin.pdb ?OnInitialActivate@CTCHeroExperience@@UAEXXZ on
engine/CTCHeroExperience.h MEMBER_TYPES (AttackHistory list<pair<EDamageAttribute,long> > +0x50) + UPGRADESTAT. Retail calls
list::resize(n, const pair&) 0x006DB9D0 out of line; the shared list declares no resize, so the row needs the requested add-only
FABLE_RETAIL_STLP_LIST_RESIZE_DECL (fable_containers.h.REQUEST.diff; not in the DEF set). Graded with that overlay: strict RELOCATION_MATCH
PASS, no warnings, relsym 0, ppcheck same, pk 0 NEQ, vtgate2 OK. TABLE_CHANGES: delete the three made-up binders it witnessed, add the STLport
resize binding (0x006DB9D0's self). EXPECTED_MOVES (alone): 0x006D8B00 standin -> agree_pdb, 0x006DB9D0 split_fixable -> agree_pdb.
land_check pre also stops at T3 nf378 (names 0x006D8B00). RESULTS verdict HELD; HEADERS/ carries only CTCHeroExperience.h (run he's).
To land: grant / land the fable_containers.h opt-in, close T3 nf378, set ACCEPT, land after he and hs.
