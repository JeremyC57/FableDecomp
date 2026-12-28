TITLE='two more script functions on the real movie handle, 2 rows'
SUBJECT='two more script functions end their movie sequence with the real movie handle (2 rows)'
BODY='CQ_HangingTreeGoodScript::RemoveParty and CMeetSisterMessenger::Main each had handles and script classes of their own, because the real movie handle came out expanded in full where Fable.exe calls its counted release 0x006E7AB0. Both stand on the shared headers now, with the plain flags. Every copy that the two objects emit is the one of Fable.exe.'
PROBLEM='The classes of their own gave each object wrong tables and copies: the movie handle was split into views that the row destroyed by hand, and the tables of the handles carried the names of these views.'
WHAT={'FABLE_RETAIL_CQS_MEETSISTERSCRIPT_MESSENGER':'engine/CQS_MeetSisterScript.h: the nested class CMeetSisterMessenger (Ego_r.pdb layout, names of both PDBs), declarations only'}
ITEMS=['''**Why not the budget inliner.** The landed 0x00D0FE80 and the rows of C_MOVIE_1 use `/Og-` with `#pragma optimize("g", on)` and `/d2vol8`. In these two rows Fable.exe expands early and calls late (0x00E292C0: the cast map is ended in place at the first return and by a call at the later ones), which is the plain inliner; the budget form gives the opposite. So the flags stay /O2 /Oy /W3.''',
'''**The end of the movie.** The real CScriptGameResourceObjectMovieBase stands in storage of its own and is ended by hand: its counted release under `#pragma inline_depth(0)`, then ~CScriptGameResourceObjectBase. That is the logic these rows had already, now on the real class. Both rows have an Inline-budget line. The pause object is written out as its two calls, because its end stands before the end of the movie.''',
'''**`if (false) speech_movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();` is a device.** It writes no byte in the function. It names the whole destructor, so that VC7.1 compiles it, and the deleting destructor 0x006E7BD0 comes out with the 87 bytes of Fable.exe; without the line it has 46. These forms were tried without it and give 46: a helper function, a reference to the release, sizeof, a wrapper structure, and the other text of ReleaseData.''',
'''**0x00E292C0** takes the landed switch FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33 for the clear of the cast tree (0x00CD3699, 42 bytes, optimised for size in Fable.exe). **0x00D732F0** needs no pragma at its early returns.''']
TESTS='Both tests are written anew and link their row; the old ones ran a copy of the body. The game interface, the things, the vector, the map and the cutscene call are stand-ins that note what they are given, and each run is compared as one line, with the end of every thing and handle in its order. Each run also asks that every counted block that ended is freed exactly once. The cases of the old tests are all there, and every early return besides. The test does not see that the head node of the map is freed, because that is the C library. 53 controls, each with one error in the row, all fail.'
COMMENTS='The head comments name the classes of the shared headers.'
TOP='''**On top: what needs reading**

- **The device `if (false) ...` in both rows**: accepted by the coordinator; the reason is below and beside the line.
- **One shared header changes**, behind a new switch: engine/CQS_MeetSisterScript.h. No row outside the kit gets another text by it.

'''
OPEN='''- Nothing in these two rows.
'''
FROM=', from the movie handle family of the open tables'
SLOTLINE=''
