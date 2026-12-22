# LHSTRING: the Download/Upload requests of CTCHeroOnlineScoreboard, owner 00560d00

## Names
- 0055ecb0 ?ReplaceDoubleApostrophes@?A0x95e0b40a@@YI?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z (right at HEAD). Sources: Ego_r and FableWin, anonymous namespace.
- 00566ea0 ??$?9DV?$char_traits@D@std@@V?$allocator@D@1@@std@@YA_NABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@0@PBD@Z. Sources: STLport 4.6 _string.h / _vector.h (no PDB has STLport); landed 00563480 binds the spelling.
- 005672d0 ??$_M_range_initialize@PBD@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEXPBD0ABUforward_iterator_tag@1@@Z. Sources: STLport 4.6 _string.h / _vector.h (no PDB has STLport); landed 00563480 binds the spelling.
- 00569940 ??1?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE@XZ (right at HEAD). Sources: STLport 4.6 _string.h / _vector.h (no PDB has STLport); landed 00563480 binds the spelling.

## Rows to edit (10; symbols and opt-ins: rows.tsv)
- 00560d00: append the six member bodies and ReplaceDoubleApostrophes (0055ecb0) after LogOnToRegistrationServer; add the 17 defines the recipes have and the owner lacks (list below). No helper body is written twice: Explode, CryptoMatic, the Morsels and GetDecryptedDocument are in the owner already.
- 00561450 (recipe: /opt/fable_lane/sr/SR13/recipes/00561450.cpp): function body from the recipe goes to the end of the owner; this row becomes a thin row (Flags /Gr, Leaf line, one include of the owner)
- 005615c0 (recipe: /opt/fable_lane/sr/SR13/recipes/005615c0.cpp): function body from the recipe goes to the end of the owner; this row becomes a thin row (Flags /Gr, Leaf line, one include of the owner)
- 00561980 (recipe: /opt/fable_lane/sr/SR13/recipes/00561980.cpp): function body from the recipe goes to the end of the owner; this row becomes a thin row (Flags /Gr, Leaf line, one include of the owner)
- 00561dc0 (recipe: /opt/fable_lane/sr/SR13/recipes/00561dc0.cpp): function body from the recipe goes to the end of the owner; this row becomes a thin row (Flags /Gr, Leaf line, one include of the owner)
- 005621b0 (recipe: /opt/fable_lane/sr/SR13/recipes/005621b0.cpp): function body from the recipe goes to the end of the owner; this row becomes a thin row (Flags /Gr, Leaf line, one include of the owner)
- 00563480: same, from its landed text (its defines are a subset of owner + recipes, read)
- 0055ecb0: thin row of the owner; self unchanged
- 00566ea0: new self and strong -> pick-any: explicit instantiation of the shared stlport/fable_string.h body (STLP_STRING_NE_CSTR_OUTOFLINE)
- 005672d0: access only: private (AAE), as STLport has it

## Settled: do not decide again
- Ruling (coordinator, 2026-12-22): 00560d00 is the owner in place of 00563480. Condition met: UploadPlayerScores, DownloadListOfMyClans, DownloadMyClansLogos, DownloadMemberListForSelectedClan, DownloadLogosForThisClansMembers, DownloadScoreboardForSelectedClan and ReplaceDoubleApostrophes are in tc_hero_online_scoreboard.obj and in no other object of egor_obj_functions.tsv and fablewin_obj_functions.tsv (read).
- Two steps, not one: SCOREBOARD first with the owner unedited, then this sheet edits the owner.
- Defines to add: CAFILE_DTOR_DECL_ONLY CCHARSTRING_CONCAT_STRING CDISKFILEWIN32 CTCHEROONLINESCOREBOARD_CACHEDLOGOS _CLAN_CTORS _CLAN_REQUESTS _ORIGINAL_ALIASES_PASS22 NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR PASS22_SCOREBOARD_COPY_BACKWARD_ORIGINAL PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE STLP_LIST STLP_LIST_INSERT_OUTOFLINE STLP_STRING_NE_CSTR_NOINLINE STLP_STRING_NE_CSTR_OUTOFLINE STLP_STRING_SCOREBOARD STLP_VECTOR_C STLP_VECTOR_SWAP (all FABLE_RETAIL_).
- If the merged file loses a match: keep the rows single and turn their helper bodies into declarations (R4b does not apply, the copies are strong; the /ALTERNATENAME step binds the anonymous names). The five recipes without their helper bodies are that form.
- The old wrong bindings of UpdateTransaction (public) and GetDecryptedDocument (LHStringVector) end with the five recipes.

## Read or inferred
- Read: both PDB object lists, the five recipes, the owner, the define lists.
- Inferred: that the 17 added opt-ins leave the owner's own nine functions unchanged; compile it first.

STATUS: READY TO TRY (after SCOREBOARD; compile the merged owner)
