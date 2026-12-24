# C_LHNET_2: 39 rows, the string and vector members the LHNetworkLib rows call stand on the shared headers

Account C link-first kit, built from account B's hand-over (HANDOVER_2026-12-23, kit B_LHNET_2, 32 rows). Seven rows were added: five functions of LHNetworkLib::LSocket and two units with a map search. One header edit, add-only (engine/LSocket.h); two headers that no file includes go.

## What changes

**Problem.** Ten homes had a self that no caller of the shared classes binds: the two range initialisers 0x005672D0 and 0x00567D00 stood as public members (retail's STLport has them private), four vector<string> functions stood on a non-template `basic_string`, `std::list<CClanMember>::push_back` 0x00567FC0 stood on a list without its allocator, 0x0083EA50 was a free function, 0x008F8210 and 0x0090AEC0 were members of a global `LSocket` and `LSocketServer`. 0x00561DC0 held strong bodies of its own, under names of a local model, for five functions it calls. Other rows held copies of append, assign, `_M_assign_dispatch` and the range initialisers with other bytes than the homes. 0x008F99A0 and five neighbours each held their own text of the same LSocket functions.

**Fix.**

| Row | Now |
|---|---|
| 0x005672D0, 0x00567D00 | `basic_string<char>::_M_range_initialize<const char*>` and `<char*>`, private, explicit instances of the shared body |
| 0x00568E70, 0x00568F10 | `std::__uninitialized_copy` and `__uninitialized_fill_n` for `std::basic_string<char>*` |
| 0x00569E30, 0x0056A2D0 | `std::vector<std::basic_string<char> >::_M_insert_overflow` and `push_back` |
| 0x0083EA50 | `LHNetworkLib::LHHttp2::IsDataAvailable()` returning `LH_RETURN` (was `LHHttp2_IsDataAvailable(LHHttp2*)`) |
| 0x008F8210 | `LHNetworkLib::LSocket::IsReadable(long)` (was `LSocket::IsReadable`) |
| 0x0090AEC0 | `LHNetworkLib::LSocketServer::LSocketServer()` (was `LSocketServer::LSocketServer`) |
| 0x00567FC0 | `std::list<CTCHeroOnlineScoreboard::CClanMember>::push_back` with its allocator argument, explicit instance of the shared body |
| 0x00561DC0 | name unchanged; `CTCHeroOnlineScoreboard::DownloadMemberListForSelectedClan` moves into the file of 0x00560D00 and the row includes it, with that file's switch /Gr |
| 0x00560D00 | name unchanged; its file gains the body of 0x00561DC0 |
| 0x00840F50, 0x00841E90 | names unchanged; they call `basic_string<char>::assign` 0x005693B0 by its name |
| 0x00567400, 0x00567D60, 0x00567E80, 0x00568440, 0x00569140, 0x005693B0, 0x00569690, 0x00841B70, 0x00841C50 | names unchanged; instances of the shared bodies |
| 0x00569C50, 0x007748E0, 0x0083F5C0, 0x0083F600, 0x0083F870, 0x0083FB20, 0x00841EE0, 0x008F99A0 | names unchanged; on the shared string, so their copies equal the homes |
| 0x0083F9B0 (`LHHttp2::Open()`) | name unchanged; on the shared headers, one file with 0x00841EE0 |
| 0x008F86A0, 0x008F86F0, 0x008F9320 | `LSocket::ResolveHost` (two forms) and the three-argument `Receive`: names unchanged; the rows include the file of 0x008F99A0 |
| 0x008F87A0, 0x008F8BB0 | `LSocket::CreateSocket` and `ConvertSockaddr2LAddress`: private static now, as in the PDBs (they stood as public); the rows include the file of 0x008F99A0 |
| 0x00590F0B, 0x005AC10E | names unchanged; one line each for the search in map<long,long> (below) |

**The LSocket unit.** 0x008F86A0, 0x008F86F0, 0x008F87A0, 0x008F8BB0, 0x008F9320 and 0x008F99A0 stand in LHSocket.obj in both PDBs. The file of 0x008F99A0 has the bodies of all six now, and the five other rows are Option S thin rows of it: comments and one include. That removes the second definitions. In the one object each of the six functions equals Fable.exe: 71, 162, 138, 71, 674 and 207 bytes, compared with the relocation fields masked, and every call and data address compared by name. The row 0x008F86F0 could not be matched on the shared string in B's draft (196 bytes for 162); in the unit it is equal, with `__declspec(dllimport)` before the return type of `inet_ntoa` and `gethostbyname`, where the compiler reads it.

The macro LSOCKET_SELECT_READ of that file came unchanged from the landed file of 0x008F9320. It stands for the private `SelectStatus` of the PDBs, which Fable.exe has inline. In the file of 0x008F99A0 it replaces the two tests that the landed stand-in text had written out. It adds the test `fd_count < 64` before the socket is stored, which the stand-in did not have.

**Compiler flags of the LSocket unit.** 0x008F99A0, 0x008F86A0, 0x008F86F0 and 0x008F8BB0 get `/O2 /Oy /W3 /GS` in the catalog (they had no flags line). 0x008F87A0 and 0x008F9320 have had these flags since they landed, and so has 0x008F8F50 of the same object: 0x008F9320 holds a buffer and Fable.exe has the security cookie of /GS there. One object has one set of flags. In a function without a buffer /GS changes nothing, and the five others show that: they are equal with it.

**The scoreboard unit.** Both PDBs have 0x00561DC0 in the object of 0x00560D00 with the seventeen functions whose rows include that file already. An earlier kit left it out, because `push_back` was expanded in it. `extern template` for that one member keeps retail's call to 0x00567FC0, and stands beside the function with its reason. The functions the file held before keep their bytes; the seventeen include rows were compiled again with it. The row now calls 0x0055ECB0, 0x0055F710, 0x00560BB0, 0x00566EA0, 0x005672D0, 0x00567FC0 and 0x00569940 by the names their homes have. Its catalog entry gets `/O2 /Oy /W3 /Gr`, the flags of the file's other rows: retail passes the arguments of ReplaceDoubleApostrophes (0x0055ECB0) in registers.

**How the flags were built.** The builder reads the flags from the catalog. So the five CompilerFlags lines stood in one local commit, never pushed, while the kit was built, and the commit was dropped afterwards. Pre-check and gate ran on plain FullDecomp, where CATALOG_EDITS.tsv brings the lines.

**LHHttp2::Open.** 0x0083F9B0 needs the body of `LAddress::LAddress(const string&, unsigned short)` 0x00841EE0 visible (declared only: 384 bytes against 360). At HEAD it held a strong second definition of it on local models. Both PDBs have the two functions in LHHttp.obj; they are one file now, that of 0x00841EE0, and the row 0x0083F9B0 includes it. It calls `LSocket::Open(LAddress&, LAddress&, LSOCKET_PROTOCOL)` 0x008F9820 by its PDB name now (it was spelled with const references and a bool). engine/LSocket.h gets one opt-in for that, off by default: FABLE_RETAIL_LSOCKET_OPEN declares the default constructor and Open.

**Assign.** 0x00840F50, 0x00841E90 and 0x0090AEC0 declare `extern template` for `basic_string<char>::assign(const char*, const char*)`: a body emitted there would differ from the home 0x005693B0.

**The search in a map (0x00590F0B and 0x005AC10E, one line each).** Both objects held a copy of map<long,long>::find (20 bytes) that differed from the landed home 0x0047BA00 (71 bytes). Fable.exe has the 20 bytes too: 0x005937E1, which calls 0x00592F92, the `_M_find` of map<long,long>; so does 0x00593A3E. The binding table names 0x005937E1 `??$find@J@...`, the member-template spelling of STLport 4.6.1. The units now use that spelling (switch FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE), and the copy equals 0x005937E1. Nothing in the two objects calls the copy. The two rows stand in this kit because C_ATEXIT_2, which comes after it, makes thin rows of them.

**Open work: four double definitions.** The units 0x00590F0B and 0x005AC10E also hold copies of functions whose homes are strong definitions, so a program cannot link both. They stand at HEAD and this kit neither adds nor changes one:

| Unit | Function | Home |
|---|---|---|
| 0x00590F0B | `CTCInventory::ConstructItemCategoryListPC` (the copy also differs from the home) | 0x005907AB |
| 0x00590F0B, 0x005AC10E | `CCountedPointer<NUISystem::CComponent>::DeleteData` | 0x00428B10 |
| 0x005AC10E | `CTCInventoryTrade::InitialiseBuyableItems` | 0x005A30A1 |
| 0x005AC10E | `CDefClassBase::GetSubDef<CHeroTitleDef>` | 0x005B1E5A |

The two one-line edits stand here and not in C_ATEXIT_2 for this reason: gate step 6b takes such copies in a thin row as HEAD's debt only when the unit is not a row of the same kit. 0x005B1E5A is still strong; account A's kit E2_GETSUBDEF_2 cures it when it lands. The three others come in C_TWICE_1, a small kit after C_ATEXIT_2: 0x005907AB and 0x005A30A1 as thin rows of the two units (both PDBs have them in the same objects), and 0x00428B10 as an instance of the shared template.


**0x007748E0** also binds `std::vector<CTCShop::GoodsPlace>::push_back` 0x00778210 by its landed name in place of a stand-in class.

**Headers that go.** engine/LHStringFunctions_bodies.h and engine/LHHttpHeaders_bodies.h: no row, test or header of the tree and no waiting kit includes them. FILES.tsv has a `delete` line for each.

## Names

Ego_r.pdb and FableWin.pdb have the LHNetworkLib members. The STLport members follow the shared headers and the names their callers bind; the access of `_M_range_initialize` is STLport 4.6's. pdb_sig_check.py on all new names and own names: the names with a string argument differ from the PDBs in one letter only, `char_traits` is a struct (`U`) in the PDBs' newer library and a class (`V`) in the one of Fable.exe, and the landed rows have it so. One more hit: `LSocketServer::ListOfSocketContainers` (0x013BB664) is private in Ego_d.pdb and stands as public here and in its three other users (0x0090AA40, 0x0090AC50, 0x0090B160). It stays so in this kit, one address with one name; a later names kit takes all users together.

## Copies

**Home changes.** Strong to pick-any: 0x00841E90 (HOME_CHANGE.tsv). LAddress's constructor is inline in engine/LSocket.h; 0x0090AEC0 and 0x008F99A0 emit copies that equal the home, relocation names included (HEAD had the home strong beside 0x008F99A0's copy). An anonymous helper in 0x00841E90 makes the compiler emit it; it is marked as scaffolding. Fable.exe has it inline in the constructors of LSocket (0x008F8A92 to 0x008F8AD3 and 0x008F8AD9 to 0x008F8B13) and LSocketServer (0x0090AF00 to 0x0090AF3A).

**Copies in the kit's rows.** The objects of the kit hold no copy that differs from its home. HEAD had used differing copies in 0x00561DC0 (5), 0x00567E80 (1), 0x00569690 (1), 0x00569E30 (3), 0x0083F5C0 (1), 0x0083F600 (1), 0x0083F870 (1), 0x0083FB20 (1), 0x00841B70 (2), 0x00841C50 (2), 0x00841EE0 (2) and 0x008F99A0 (4).

**Copies outside the kit (step 6b).** 32 names are new for their homes. 520 objects of the tree define one of them, and all 520 copies are identical to the home. No copy outside the kit differs. The strong definitions the step lists as debt of HEAD are the four of the table above (five lines, because 0x00428B10 has two copies).

**Selection (step 7d).** 39 rows measured, one changes: 0x00841E90, above.

## Evidence and state

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 39 are equal.

**What was changed against B's draft.** The hunk for 0x00560D00 that C_CAFILE_1 has landed already is gone, and with it the booking line for `~CAFile` (HEAD has the copy). The LSocket unit, its five thin rows, the flags and the two header deletions are new. The three own-name lines for private functions follow the PDBs. The two map units are new.

**Call targets.** 822 references of the 39 objects were compared by name with Fable.exe (steps 4c and 4d): none is wrong. Three calls in the object of 0x005AC10E go to `_M_find` of map<CComponent*, ..> 0x005B1A43 and 0x005B1A8D under a second spelling of that name, as at HEAD.

**Tests.** All 39 pass (logs/kit_tests.log). 26 tests that had a model or a hand-written twin of the function run the row's own source now. The test of 0x007748E0 only follows the new name of its callee.

The test of 0x00560BB0 changes too, although the row is not in the kit. That row is a thin row of 0x00560D00's file and its test links the whole object, which calls `std::list<CClanMember>::push_back` 0x00567FC0 now. The test gets one more stand-in line, of the same kind as the 61 it has: the function must not be reached, and the test fails if it is.

**Local models.** No row gains one. The class `LSocketServer` of 0x0090AEC0 is written out in the row, in the namespace LHNetworkLib now, because no shared header has it. The file of 0x008F99A0 keeps the winsock structs (sockaddr, hostent, timeval, fd_set) and 0x007748E0 its local CTCShop classes, as at HEAD.

**Names this kit helps to close.** 0x0099EBF0 and 0x0099B510 have a caller less with a name of its own in 0x00561DC0, which stands on the shared classes now.

**EXPECTED_MOVES.tsv** is filled from the tracker of the pre-check, on FullDecomp 259151e122: 19 names close. 0x0099B510 and 0x0099EBF0 are not among them: each still has callers in C_STRINGS_2 and C_STRINGS_3. If those land first, the last step may show with this kit; the tracker decides.

**LEFT.tsv.** One line: 0x00560D00 has no census entry at HEAD. Its own name does not change.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 39 rows, the string and vector members of LHNetworkLib stand on the shared headers under their real names
- Body: the range initialisers, vector<string> growth and push_back, LHHttp2::IsDataAvailable and LSocket::IsReadable take their real names. Used differing copies of append, assign and the range initialisers go in twelve rows. DownloadMemberListForSelectedClan moves into the scoreboard unit's file and drops five bodies of its own. Six LSocket functions of one retail object stand in one file, with the flags its landed members have. Two units spell the search of map<long,long> as retail does. The function of every row equals Fable.exe. One add-only opt-in in engine/LSocket.h; two headers without users are deleted. Built from account B's hand-over.
