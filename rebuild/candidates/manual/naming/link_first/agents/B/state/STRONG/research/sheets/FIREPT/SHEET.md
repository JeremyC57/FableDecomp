# FIREPT

## Name
- 0095d4c0 CAIStateGroup_RangedCombatUsePreferredFirePoint::GetFirePointList(std::vector<CThing*>&), protected: right at HEAD (Ego_r 00981ae0 + FableWin 02c20cf0). Strong, stays strong.

## Rows to edit: one Option S unit, owner 0095d4c0 (symbols: rows.tsv)
- 0095d4c0: use SR11 recipes/fi_0095d590.cpp with the home's name in the Leaf line. In that object both functions equal retail. SR11's object for fi_0095d4c0 was made from an older text (IsRunnable 514 v 501); the present file has the same text as fi_0095d590.cpp.
- 0095d590 IsRunnable: thin row, drafts/.
- 0095d310 CanUseRangedCombat (joins the kit; claim it): one word, drafts/0095d310.edit.txt: the member becomes protected (Ego_r 009817f0 + FableWin 02c20e70). The unit calls it by that name.

## Settled: do not decide again
- 0095e010 is std::sort<CThing**, CThingCompare_Nearest>, its landed self. The old SortFirePoints binding goes.
- ??_G of CIntelligentPointer<CThingCreatureBase> (home 004d6915, 30 bytes) differs, is not called and is the usual copy of rows with that class: list it in the README.
- 0095db90 GetAllThingsInRoughArea: pick-any copy, equal to retail.

## Read or inferred
- Read: SR11's objects and outputs, both PDB lists, header. Inferred: that the test of 0095d310 still compiles when the member is protected (add a friend if not).

STATUS: READY TO TRY (compile the owner once with both bodies, and 0095d310 with its test)
