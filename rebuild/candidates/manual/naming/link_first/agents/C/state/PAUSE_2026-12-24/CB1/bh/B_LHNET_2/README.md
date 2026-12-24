# B_LHNET_2: the string and vector members the LHNetworkLib rows call stand on the shared headers

Account B link-first kit (B6). Built at __BASE__. Gated at __GATED__. One header edit, add-only (engine/LSocket.h). Needs B_LHNET_1 (its string opt-ins).

**Problem.** Ten homes had a self that no caller of the shared classes binds: the two range initialisers 0x005672D0 and 0x00567D00 stood as public members (retail's STLport has them private), four vector<string> functions stood on a non-template `basic_string`, `std::list<CClanMember>::push_back` 0x00567FC0 stood on a list without its allocator, 0x0083EA50 was a free function, 0x008F8210 and 0x0090AEC0 were members of a global `LSocket` and `LSocketServer`. 0x00561DC0 held strong bodies of its own, under names of a local model, for five functions it calls. Other rows held copies of append, assign, _M_assign_dispatch and the range initialisers with other bytes than the homes.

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
| 0x00560D00 | name unchanged; its file gains the body of 0x00561DC0; it calls 0x0099A300 as `~CBaseClassNonCopyable` (was `~CAFile`) |
| 0x00840F50, 0x00841E90 | names unchanged; they call `basic_string<char>::assign` 0x005693B0 by its name |
| 0x00567400, 0x00567D60, 0x00567E80, 0x00568440, 0x00569140, 0x005693B0, 0x00569690, 0x00841B70, 0x00841C50 | names unchanged; instances of the shared bodies |
| 0x00569C50, 0x007748E0, 0x0083F5C0, 0x0083F600, 0x0083F870, 0x0083FB20, 0x00841EE0, 0x008F99A0 | names unchanged; on the shared string, so their copies equal the homes |
| 0x0083F9B0 (`LHHttp2::Open()`) | name unchanged; on the shared headers, one file with 0x00841EE0 |

**The scoreboard unit.** Both PDBs have 0x00561DC0 in the object of 0x00560D00 with the seventeen functions whose rows include that file already. B_LHSTRING_1 left it out: `push_back` was expanded in it. `extern template` for that one member keeps retail's call to 0x00567FC0, and stands beside the function with its reason. The functions the file held before keep their bytes; the seventeen include rows are compiled again with it. The row now calls 0x0055ECB0, 0x0055F710, 0x00560BB0, 0x00566EA0, 0x005672D0, 0x00567FC0 and 0x00569940 by the names their homes have.

**LHHttp2::Open.** 0x0083F9B0 needs the body of `LAddress::LAddress(const string&, unsigned short)` 0x00841EE0 visible (declared only: 384 bytes against 360). At HEAD it held a strong second definition of it on local models. Both PDBs have the two functions in LHHttp.obj; they are one file now, that of 0x00841EE0, and the row 0x0083F9B0 includes it. It calls `LSocket::Open(LAddress&, LAddress&, LSOCKET_PROTOCOL)` 0x008F9820 by its PDB name now (it was spelled with const references and a bool). engine/LSocket.h gets one opt-in for that, off by default: FABLE_RETAIL_LSOCKET_OPEN declares the default constructor and Open.

**Assign.** 0x00840F50, 0x00841E90 and 0x0090AEC0 declare `extern template` for `basic_string<char>::assign(const char*, const char*)`: a body emitted there would differ from the home 0x005693B0.

Names: Ego_r.pdb and FableWin.pdb for the LHNetworkLib members; the STLport members by the shared headers and the names their callers bind. The access of `_M_range_initialize` is STLport 4.6's; the shared header has it private, as the landed callers bind it.

**0x007748E0** also binds `std::vector<CTCShop::GoodsPlace>::push_back` 0x00778210 by its landed name in place of a stand-in class.

**Home changes.** Strong to pick-any. Homes: 0x00841E90 (HOME_CHANGE.tsv). LAddress's constructor is inline in engine/LSocket.h; 0x0090AEC0 and 0x008F99A0 emit copies that equal the home, relocation names included (HEAD had the home strong beside 0x008F99A0's copy). An anonymous helper in 0x00841E90 makes the compiler emit it; it is marked as scaffolding. Fable.exe has it inline in the constructors of LSocket (0x008F8A92 to 0x008F8AD3 and 0x008F8AD9 to 0x008F8B13) and LSocketServer (0x0090AF00 to 0x0090AF3A). The names and kinds of 0x00567400, 0x00567D60, 0x00568440, 0x00569140 and 0x005693B0 stay as they are at HEAD (pick-any).

**Copies.** Used differing copies in the kit rows, HEAD and now: 0x00561DC0 5 and 0, 0x00567E80 1 and 0, 0x00569690 1 and 0, 0x00569E30 3 and 0, 0x0083F5C0 1 and 0, 0x0083F600 1 and 0, 0x0083F870 1 and 0, 0x0083FB20 1 and 0, 0x00841B70 2 and 0, 0x00841C50 2 and 0, 0x00841EE0 2 and 0, 0x008F99A0 2 and 1. The one left in 0x008F99A0 is the three-argument Receive 0x008F9320; the unused ones left there are 0x008F86A0, 0x008F87A0 and 0x008F8BB0, all four as at HEAD and none of them a name of this kit. Every other row had none and has none.
Outside the kit one name has copies that differ: `basic_string<char>::basic_string(const char*, const allocator&)` 0x00568440 (65 bytes) in 0x008F86F0 (112). The kit changes neither its name nor its kind, and the copy stands at HEAD as it is. No code or data in the object refers to it (only the copy's own frame record does). All other outside copies equal the homes (OUTDIFF.txt).

**Test.** New tests on the row's own source for 26 rows. 0x007748E0's test takes the real vector name. The tests of 0x008F99A0, 0x00560D00, 0x00561DC0, 0x00840F50, 0x00841E90 and 0x0090AEC0 are unchanged. All 32 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Local models.** The kit adds none. These rows keep local classes that have a shared header, as at HEAD: 0x007748E0 (CIntelligentPointer, CRightHandedSet, CTCShop, CTCThingOwner, CThing).

**Debt.** 1 PK_DEBT.tsv lines, for copies from shared headers that nothing refers to and that a landed row holds with the same bytes: 0x00560D00 `??1CAFile@@UAE@XZ` (as 0x009E97B0).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- `basic_string<char>::reserve` is called by 0x007748E0 under its real name, which 0x00777DB0 has since B_LHNET_1.
- 0x008F86F0 stays on a local string model; it does not match on the shared header yet (196 bytes, retail 162).

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 32 rows, the string and vector members of LHNetworkLib stand on the shared headers under their real names, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_LHNET_2): the range initialisers, vector<string> growth and push_back, LHHttp2::IsDataAvailable and LSocket::IsReadable take their real names. Used differing copies of append, assign and the range initialisers go in eleven rows. DownloadMemberListForSelectedClan moves into the scoreboard unit's file and drops five bodies of its own. LSocketServer stands in LHNetworkLib. No header edit.`
