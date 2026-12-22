# SCORE_PAIR: vector<pair<float,CWideString>> growth helpers

## Names
- 00565400 ??$__uninitialized_copy@PAU?$pair@MVCWideString@@@std@@PAU12@@std@@YIPAU?$pair@MVCWideString@@@0@PAU10@00ABU__false_type@0@@Z. STLport header form. Element: landed push_back 005699e0 and 00563480 (CTCHeroOnlineScoreboard::TOnlineSingleScore = pair<TActivityScore float, CWideString>, both PDBs); no PDB has pair<int,CWideString>.
- 00565440 ??$__uninitialized_fill_n@PAU?$pair@MVCWideString@@@std@@IU12@@std@@YIPAU?$pair@MVCWideString@@@0@PAU10@IABU10@ABU__false_type@0@@Z. STLport header form. Element: landed push_back 005699e0 and 00563480 (CTCHeroOnlineScoreboard::TOnlineSingleScore = pair<TActivityScore float, CWideString>, both PDBs); no PDB has pair<int,CWideString>.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00569450 (recipe: /opt/fable_lane/sr/SR13/recipes/00569450.cpp): std::vector member from the header; namespace FableVector_00569450 and its three helpers go.
- 00565400 (recipe: /opt/fable_lane/sr/SR13/recipes/00565400.cpp): explicit instantiation from the header.
- 00565440 (recipe: /opt/fable_lane/sr/SR13/recipes/00565440.cpp): explicit instantiation from the header.

## Settled: do not decide again
- The key is float, not int or long.
- 005699e0 already binds 00569450 under the new name.
- LHSTRING also edits 00563480, for another reason: whichever kit is second compares the three copies again. No row is shared with SCOREBOARD.

## Read or inferred
- SR13 compiled the three recipes: RELOCATION_MATCH, copies IDENTICAL. The rows have not changed since.
- 00563480 was read, not compared: if a copy differs, stop; that row is not to be changed here.

STATUS: READY TO TRY (compare the three copies in 00563480). 00569450 is claimed; claim 00565400 and 00565440.
