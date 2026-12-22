# CAMBLD (home 0075d940; Option S unit)

## Names
- 0075d940 CTCCameraPointBuilding::GetOwnerBuilding(const CThingBuilding**) const, private: Ego_r.pdb 0076CC20 and FableWin.pdb 025C4380 (read).
- 0075daa0 CTCCameraPointBuilding::IsLeafCriteriaMet(), virtual: self right, unchanged.

## Rows to edit
- 0075d940 = OWNER: recipes/0075d940.cpp. New self, stays strong.
- 0075daa0 = THIN: thin/0075daa0.cpp. Its own copy of 0075d940 goes; its call of 00877c40 gets the landed name NCameraModes::CTools::IsLineOfSight. (recipes/0075daa0.cpp is the same unit with the other Leaf line.)

## Settled, do not decide again
- Both bodies in the recipe objects are IDENTICAL to the landed ones; no other landed row binds or defines 0075d940.
- Parents first: the landed owner emits no strong copy of another landed row (read from its object). Say "none" in the README.
- The clash screen's "no recipe" was a file-name question (SR11: cm_<addr>.cpp).
- The old spelling of 00877c40 stays in use in 007fbe50: see tables.tsv. Rows 007fbe50 0096f770 00698430 bind 00877c40 under other wrong spellings: separate follow-up.
- Opt-ins are all at HEAD; no header edit. First Option S kits get a look by A before queueing.

STATUS: READY
