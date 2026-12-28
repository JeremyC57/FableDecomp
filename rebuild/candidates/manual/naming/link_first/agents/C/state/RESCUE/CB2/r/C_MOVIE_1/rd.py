TITLE='two script functions on the real movie handle, 2 rows'
SUBJECT='two script functions end their movie sequence with the real movie handle (2 rows)'
BODY='CTargetForKey::Main and CTheKraken::Main each had handles, thing, map and script classes of their own, because the real movie handle came out expanded in full where Fable.exe calls its counted release 0x006E7AB0. Both stand on the shared headers now, and VC7.1 gives that call by itself with its budget inliner, as in the landed 0x00D0FE80. Every copy that the two objects emit is the one of Fable.exe.'
PROBLEM='The classes of their own gave each object wrong tables and copies: the deleting destructor of the scripted-thing handle (0x007E7520) had 30 bytes for the 87 of Fable.exe, and the movie handle was split into views that the row destroyed by hand.'
WHAT={'FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE':'engine/CScriptGameResourceObjectMovieBase.h: the one-member scope SpeechMovie','FABLE_RETAIL_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_CTHEKRAKEN':'engine/CQ_TentacleKrakenBossFightScript.h: the nested class CTheKraken in full (Ego_r.pdb layout, FableWin.pdb names), declarations only; without the switch the forward declaration stays'}
ITEMS=['''**The budget inliner.** `/Og-` on the command line with `#pragma optimize("g", on)` as the first line of the code, and `/d2vol8` (docs/pipeline/GOTCHAS.md; landed 0x00D0FE80, 0x00D0EE70, 0x00D109F0, 0x00D246C0, 0x00E19560). With it ~CScriptGameResourceObjectMovieBase is expanded at the end of the movie and its counted release stays a call, while the copies keep their bytes: the deleting destructor of the movie handle has its 87 and the release its 53. Each row has its Inline-budget line.''',
'''**0x00CE15E0** needs nothing more. **0x00DF4BE0** has `#pragma inline_depth(0)` round its two cancellation returns in and after the health wait, where Fable.exe calls the destructor of the scripted-thing handle 0x007E74D0, as 0x00D0FE80 has it.''',
'''**The movie scope.** Both rows hold the movie handle as the one member of a scope, `SpeechMovie`; with the plain local VC7.1 calls the whole destructor instead (937 and 515 bytes for 954 and 531). The scope stands behind a switch in engine/CScriptGameResourceObjectMovieBase.h, because two rows use it. It is inferred from the order in which Fable.exe ends the locals, as in the landed 0x00D0FE80 and 0x00D0EE70, which have it in the function; FableWin.pdb has the plain local speech_movie, so the name is descriptive.''',
'''**Two inline bodies in the rows.** 0x00CE15E0 gives CScriptThing::SetDataString the body of its home 0x004AA930 and ~CIsThingAlive its empty one, 0x00DF4BE0 the constructor and the destructor of CIsThingConscious; Fable.exe expands them there, and the shared headers leave these bodies to the row.''']
TESTS='Both tests are written anew and link their row; the old ones ran a copy of the body. The game interface, the things, the map and the cutscene call are stand-ins that note what they are given, and each run is compared as one line: the predicate and its class, the waits, the cast, the movie, the pause, the cutscene, and the end of every local in its order. Each run also asks that both counted blocks are freed exactly once and that nothing is left over. The cases of the old tests are all there: every point where the thread can end, the health wait with 0, 0.25 and less than 0, the quest and the done flag. 46 controls, each with one error in the row, all fail.'
COMMENTS='The head comments name the classes of the shared headers.'
TOP='''**On top: what needs reading**

- **Two rows take the flags /O2 /Oy /W3 /Og- /d2vol8** (CATALOG_EDITS.tsv), each with its Inline-budget line.
- **Two shared headers change**, each behind a new switch: engine/CQ_TentacleKrakenBossFightScript.h and engine/CScriptGameResourceObjectMovieBase.h. No row outside the kit gets another text by them.

'''
OPEN='''- The movie rows 0x00D732F0 and 0x00E292C0 follow in a kit of their own.
'''
FROM=', from the movie handle family of the open tables'
SLOTLINE=''
