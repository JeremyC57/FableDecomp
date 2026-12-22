# Kit queue of the three builders (main keeps this file; researchers read it, builders follow it). State 2026-12-22 05:57 UTC
Sheets: /opt/fable_lane/sr/sheets/<GROUP>/. 20 to 30 rows per kit; a group that fails a pre-check comes out at once unless one line fixes it.
Rule: never run git in /home/user/FableDecomp, not even `git status` (index lock). Merge FullDecomp into your own tree before a new build (A's --retail-addr fix is in 1eba439abf).
- B4: B_STRONG_10 (gate running), 13, B_CATEGORY_1, 12, B_CAMERATAG_1, then B_STRONG_14 = SECTIONFIND + ENTSCRIPTINFO + 006cb170 00bef350, then B_STRONG_15 (Option S) = MESH + CAMBLD + UNIT_00c3ab20 + scalar_readers kit U, then PRONG
- B6: B_LISTSWAP_1 (gate), B_STRONG_5, B_STRONG_21 = GETSUBDEF_CBONUSITEMDEF + _CCHESTDEF + _CACTIVATEQUESTDEF + _CABILITYDEF_007f4d50 + _CHERODEF_0057adb8 + _CTHINGMULTIARROWSHOTDEF + summoner + TEXTUREMANAGER_INIT + rumble + booltraits,
  B_VECFILL_1, B_GETDEF_1 (after B_STRONG_2 lands), B_SOUNDDEF_1, MORPHS unit, CTCCOMBAT_1, SCOREBOARD (after B_VECFILL_1 lands), CTCCOMBAT_2 (after CTCCOMBAT_1 lands)
- B7: B_STRONG_33, B_GETSUBDEF_1, B_STRONG_35 = MSGEVENT + CITEM + FIRSTTHING_0056D050 + GETALLTHINGS_004BAA50 + STRIKEEVENT + THINGLIST_004FE030, B_STRONG_34 with RING, 31, 32, LIGHTNING
Next, not assigned (READY TO TRY): ABILITY, BODYPARTMESH, ANIMFILE, ANIMEVENTS, SCRIPTFIND, HOLYSITE, ENEMYLIST, TESTQUEST_SORT, CWOUND, bribe, SHAPEMANAGER, QUESTREGION, COMBO, FIXEDALLOC, camera, balverine, VECTOR_ASSIGN_DEFS, COMBATMANAGER, troll, GETDEF_CBRAINDEF, targeting,
hitoncollision, THINGSEARCH_LISTS before GUILDSEAL, LISTBASE_1, LISTCLEAR_1, LISTDTOR, LHNETWORKLIB, ATEXIT_1 to _4, HDR_*, PLACEMENT_1 (its two trials first) and _2
