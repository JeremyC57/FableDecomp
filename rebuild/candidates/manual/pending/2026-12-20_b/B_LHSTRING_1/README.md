# B_LHSTRING_1: the online scoreboard requests become include rows of LogOnToRegistrationServer

Account B link-first kit (B6), strong copies, wave 2. Built at 693a8b6ac0. Gated at 5d26247007. No header edit.

**Problem.** The request functions of CTCHeroOnlineScoreboard are landed one by one on row-local string and vector models. They bind the public spelling of UpdateTransaction, which has no definition once B_SCOREBOARD_1 has landed, and stand-in names for the
`std::string` helpers, and most define their own strong stand-ins for GetDecryptedDocument, ReplaceDoubleApostrophes and three `std::string` helpers.

**Fix.** Ego_r.pdb and FableWin.pdb place these functions in the object of LogOnToRegistrationServer (0x00560D00), tc_hero_online_scoreboard.obj, and in no other. Its file now also holds ReplaceDoubleApostrophes 0x0055ECB0, UploadPlayerScores
0x00561450, DownloadListOfMyClans 0x005615C0, DownloadMyClansLogos 0x00561980, DownloadLogosForThisClansMembers 0x005621B0, DownloadScoreboardForSelectedClan 0x00563480, ResetAndOpenHTTPAndPrepareRequest 0x0055F710 and Close 0x00562E70, and their rows keep their notes and include it. No helper body is written
twice. The file gains 17 existing `FABLE_RETAIL_*` switches of the shared headers. CATALOG_EDITS.tsv gives eight rows the flags of 0x00560D00 (/Gr); 0x00563480 has them. The eight include rows of B_SCOREBOARD_1 compile the same file: each still
matches retail.

**Home changes.** Two strong homes become pick-any, bytes unchanged, because the unit emits identical copies:
- 0x004110D0 `std::vector<char>::_M_fill_insert`. An address helper in the row's anonymous namespace makes the compiler emit it. Other definers: the include rows of 0x00560D00 (the owner has the body as an inline specialization at HEAD).
- 0x00569C30 `LHNetworkLib::LHHttpHeaders::~LHHttpHeaders`, inline in the shared engine/LHHttp2.h, is a ninth include row: both PDBs have it in the same object, where 0x0055F710 destroys one. Other definers: the include rows of 0x00560D00 (identical); landed 0x008410D0 (~LHHttp2) has a differing copy at HEAD that nothing refers to, and it comes after the home in link order.
  0x00562E70 had such a copy too, before the home in link order; that is why Close joins the file here.

**Names.** 0x00566EA0 is `std::operator!=(const std::string&, const char*)`, now an explicit instance of the shared header's body under the name its landed callers bind. 0x00567790 is `std::list<CClanInfo>::insert`, now an explicit instance of the shared header's body: its
landed name lacked the allocator argument. No PDB has STLport; both spellings follow its 4.6 source and the shared header.

**0x00561DC0 DownloadMemberListForSelectedClan stays a single row.** Retail calls `std::list<CClanMember>::push_back` there; from the common file VC7.1 expands it (1043 bytes against 994), and the only switch that keeps the call changes
0x005615C0. The row changes in one declaration: UpdateTransaction is private. Its five strong stand-in helpers, under names of the row's own model (GetDecryptedDocument, ReplaceDoubleApostrophes, `operator!=`, the string's range initialiser and the
vector destructor), are unchanged from HEAD.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's (LEAFEQ.tsv). 0x00560BB0's source is unchanged, but its object grew with the file it includes; its own function equals HEAD's (321 bytes, 15 relocations).

**Tests.** 0x00561450's behaviour test had the reply check the wrong way round: the function returns the failure value when the first line is not "SID:OK". Model and cases corrected. Landed 0x00560BB0 (GetDecryptedDocument, source unchanged) compiles the unit's file in its test, so the added functions' callees and data must resolve when it links. The test gets 43 more /alternatename stand-ins for them; its checks are unchanged. The 41 for functions go to its StubNotReached, which prints FAIL and ends the
test with an error when it is called. The other two are data, the console variables for the server address and agent: they only let the test link, and a read of them would not stop it, but only 0x0055F710 reads them, and nothing the test calls reaches it. The other tests are unchanged.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x0055FB80 0x00560BB0 0x005671C0.

**Left.** For the later string kits:
- 0x00566EA0 and 0x00569C30 need nothing more. 0x0055F710, 0x00560D00, 0x00562E70 and 0x00563480 are one file now and need no edit of their own for LHNETWORKLIB, STLSTRING_HELPERS or HDR_STLSTRING_2.
- 0x005672D0, `std::string::_M_range_initialize<const char*>`, keeps its public spelling as at HEAD, and so do 0x00568440 and 0x007748E0, though its callers bind the private one (basis for private: STLport's _string.h, the shared stlport/fable_string.h, landed 0x00563480; no PDB has STLport). With the private self, 0x0083F650's copy would meet it: that copy is 101 bytes
  against 90, because the row needs /d2inlS11. It can follow when LHNETWORKLIB settles 0x0083F650.
- 0x00561DC0 keeps its row-local names for 0x0055ECB0, 0x00566EA0, 0x005672D0, 0x00569940 and `std::list<CClanMember>::push_back` 0x00567FC0.

**Moves.** EXPECTED_MOVES.tsv (3).

## Landing
- Queue subject: `land: the online scoreboard requests become include rows of LogOnToRegistrationServer, which holds their bodies, 3 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_LHSTRING_1): eight more functions of the online scoreboard unit move into the file of 0x00560D00, as both PDBs have them; std::string's operator!= and list<CClanInfo>::insert are explicit instances of the shared bodies. Leaves unchanged, no header edit. Built at 693a8b6ac0.`
