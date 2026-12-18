# Kit Q1_GSI_1: nineteen CGameScriptInterface members move onto engine/CGameScriptInterface.h under their PDB names, with the two message-frame helpers and the quest card lookup they call

PLAN7 producer Q1 (lane A), unit class:CGameScriptInterface (queue/Q1.tsv line 1, 37 records). The hport first pass (`hport.py plan`) made
33 decisions and refused 4 (00890250, 008913c0, 00891c80, 00893ec0); this kit is the hand port of the one-row members under the same gates.
Proven and assembled by `respell_batch.py prep / build --hand --headers` (`logs/Q1_GSI_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at af62b88d9f: 22 rows proven (leaf equal to HEAD under the renames, LEAFEQ.tsv / RENAME.tsv), 38 renames, 19 self respells,
38 table lines, 0 rows reverted; predicted moves 22. Gated at af62b88d9f: KIT_Q1_GSI_1_GATES_PASS in 350 s (logs/gate_Q1_GSI_1.log; the first gate, logs/gate1_stop_Q1_GSI_1.log, stopped on the two stale linked tests, see Behaviour tests).

## Rows (19 self respells, all Ego_r.pdb + FableWin.pdb spellings)
- Script flags and setters: 0x0088E500 FixMovieSequenceCamera, 0x0088F980 SetGuildSealRecallLocation (World->GuildSealRecallPos / AngleXY,
  opt-in FABLE_RETAIL_CWORLD_GUILDSEALRECALLPOS), 0x0088FA80 SetPlayerUsingMeleeDummies, 0x0088FAA0 SetPlayerUsingRangedDummies,
  0x0088FAD0 GetPlayerUsingWillDummies, 0x0088FBC0 SetSpotTheAdditionBeaten, 0x0088FC00 SetTradingPriceMult (the CTCAIScratchpad static
  data keep their definitions in the rows that defined them at HEAD), 0x00890960 GetNextInOpinionAttitudeGraph.
- Thing tests: 0x008A0E80 IsThingABed, 0x008A0EB0 IsThingAChest, 0x008A0EE0 IsThingADoor, 0x008A0F10 IsThingSmashable,
  0x008A0F40 IsThingSearchable (`thing.GetPThing()`, IsDead, HasTC(TCI_...) on the shared CThing / CTCBase headers; MATCH v retail).
- Camera and fade: 0x006E7300 IsCameraPosOnScreen (CGameCameraManager::IsPosInViewingFrustrum, opt-in FABLE_RETAIL_CGAMECAMERAMANAGER_FULL),
  0x006E7270 EndFadeScreen (protected, `DisplayEngine->EndScreenFadeOut()`; the file keeps its HEAD path
  `ConsvalstdallocatorstdpairEHeroMorphType..._006e7270.cpp`, respell_batch does not rename paths).
- Quest card: 0x00891490 RemoveQuestCardFromGuild (CQuestManager singleton; see Header).
- Messages: 0x00893EC0 MsgOnHeroSlept, 0x00893F80 MsgOnHeroCastSpell, 0x00894300 MsgIsQuestionAnsweredYesOrNo. Each reads
  GetMinWorldFrameForMessages / GetMaxWorldFrameForMessages and calls
  `World->GetMessageEventManager().FindMostRecentMessage(CFilter_Bind2<IsOfType, OccuredBetween>(...))` with the MESSAGE_EVENT_* enumerator.

## Binder-only rows (self already spelt; owner rows call the PDB spelling now)
- 0x006E7510 ?GetMinWorldFrameForMessages and 0x006E7530 ?GetMaxWorldFrameForMessages (CGameScriptInterface): owners 00893ec0, 00893f80,
  00894300, 00894370. The binders 0x00894370 MsgIsGameInfoClickedPast, 0x008941A0 MsgOnTavernGameFinished and 0x008933F0 MsgOnRegionLoaded
  are in the kit only as owner rows (their selves are already spelt); they drop the row-local message stand-ins for the shared headers.
- 0x004AF670 ?GetAvailableQuestCardDefNameFromScriptName@CQuestManager (lane C decision; owner 00891490).
- 0x008ABED0 CMessageEventManager::FindMostRecentMessage does NOT move: further rows still bind the CanBeSeenOrHeard stand-in
  (00893470 008934f0 00893610 00893870 008938f0 008939d0 00893a50 00893b00 00893ba0 00893c00 00893d80 00893ff0 00894080 00894110 00894250
  008943c0 0089ac80 0089ae30 008a9ae0). Those are the next kit (Q1_GSI_2, same message template).

## Held lines nf318 / nf321 (0x00893EC0): resolved by this kit
Coordinator ruling A. nf318 holds 0x00893EC0 until its callees 006E7510 / 006E7530 have their PDB spellings; nf321 holds it until
FindMostRecentMessage 0x008ABED0 is ported for it. This kit ports both binders and the row calls FindMostRecentMessage through
engine/CMessageEventManager.h; the row proves leaf equal to HEAD under the pairs (LEAFEQ.tsv) and RELOCATION_MATCH v retail. The holds'
own conditions are met in this kit, so both lines close (T3_CHANGES.tsv). The nf311 line (0x008ABED0) is amended, not struck: the five
binders it names are all ported here, but 0x008ABED0 keeps the binders listed above.

## T3 changes (T3_CHANGES.tsv; for the coordinator to apply at landing, no T3 file is edited in the kit)
Strike: nf318 and nf321 (0x00893EC0), alias1 (0x00893EC0), nf303 (0x006E7510, 0x006E7530), and the 16 nf324 port lines of 0x006E7300,
0x0088E500, 0x0088F980, 0x0088FA80, 0x0088FAA0, 0x0088FAD0, 0x0088FBC0, 0x0088FC00, 0x00890960, 0x00891490, 0x00893F80, 0x008A0E80,
0x008A0EB0, 0x008A0EE0, 0x008A0F10, 0x008A0F40. Amend: nf311 (0x008ABED0), as above.

## Behaviour tests
The linked tests of 0x00891490 and 0x00894300 named the old stand-in callees (Str / Guild, Gsi_A / Gsi_B / GsiDispatcher) and
failed to link against the ported rows (gate 1 at af62b88d9f: CHAIN_STOP regrade 20/22, LINK_FAIL on exactly those two). Both are
rewritten on the shared headers: they define the callees under the PDB spellings (the CQuestManager pair and the CCharString members;
the two frame getters and FindMostRecentMessage<CFilter_Bind2<IsOfType, OccuredBetween> >) and check the same behaviour as before
(the remove / empty paths; the 1 / 0 / 2 / -1 answer map, the filter's message type and frame window, the call order).

## Header
engine/CQuestManager.h gains the guarded add-only opt-in FABLE_RETAIL_CQUESTMANAGER_AVAILABLEQUESTCARDTYPES: two public non-virtual
members, `GetAvailableQuestCardDefNameFromScriptName(const CCharString&) const` (0x004AF670) and `RemoveAvailableQuestCardType(const
CCharString&)` (0x004B02F0), spelt as in Ego_r.pdb / FableWin.pdb. No data member, no vftable slot, no layout change. `--headers`: 214
includers of 8 headers checked, 1 differs (accepted by the build; the gate rechecks every includer). HAND.tsv maps 00891490's row-local callee
stand-ins to ?RemoveAvailableQuestCardType@CQuestManager@@QAEXABVCCharString@@@Z (0x004B02F0) and the CCharString copy ctor, operator!=
and dtor. 0x004B02F0's own self spelling (PAV v the PDB ABV) is in another class unit and is not touched here.

## Catalog and oracle edits (0x006E7270)
The tracker check predicted split_fixable -> agree_pdb but measured catalog_standin: the catalog still listed the row as
`_global::Forward_EndScreenFadeOut_via0xc_006e7270`. ORACLE_EDITS.tsv renames it to CGameScriptInterface::EndFadeScreen and
CATALOG_EDITS.tsv moves its Module from _global to CGameScriptInterface (FINDINGS.tsv records the build-time mismatch).

## Left (LEFT.tsv)
0x0088FC40 and 0x0088FC50: typed-in retail map address at HEAD; port to CTCAIScratchpad::ActiveGossipCategories / IsGossipForPlayer is
RELOCATION_MATCH v retail but not objeq to HEAD; needs a typed-in-address route (coordinator ruling: left out).
Not in this kit from the unit: 00896a30 00896e60 0089ac80 0089b110 0089dff0 0089e4c0 0089f910 0089f9e0 0089fbb0 008a03f0 008a0cb0 and
the hport-refused 00890250 008913c0 00891c80 (next kit).

**Reservation check.** `reserved.py --kit`: RESERVED_OK.

## Moves (22)
004af670, 006e7270, 006e7510, 006e7530 split_fixable -> agree_pdb; 006e7300, 0088e500, 0088f980, 0088fa80, 0088faa0, 0088fad0, 0088fbc0,
0088fc00, 00890960, 00891490, 00893ec0, 00893f80, 00894300, 008a0e80, 008a0eb0, 008a0ee0, 008a0f10, 008a0f40 rtti_identified -> agree_pdb
(EXPECTED_MOVES.tsv).

## Landing
- Queue subject: `land: Q1_GSI_1, nineteen CGameScriptInterface members move onto the shared header under their PDB names with the message-frame helpers and quest card lookup they call, 22 rows, 22 tracker moves (PLAN7 kit Q1_GSI_1)`
- Body: `Hand header port of class:CGameScriptInterface after the hport first pass. Nineteen one-row members (script flags and setters, thing tests, camera and fade, RemoveQuestCardFromGuild, three message queries) take their Ego_r.pdb / FableWin.pdb spellings on engine/CGameScriptInterface.h and call their callees through the shared headers; the binders of GetMin/MaxWorldFrameForMessages and CQuestManager::GetAvailableQuestCardDefNameFromScriptName now call the PDB spellings. engine/CQuestManager.h gains a guarded add-only opt-in (two non-virtual members). 0x006E7270 moves out of the _global catalog module. Closes T3 holds nf318 / nf321 (0x00893EC0). Built at af62b88d9f: 22 moves to agree_pdb.`
