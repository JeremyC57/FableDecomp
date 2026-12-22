# B_SCOREBOARD_1: eight rows of the online scoreboard unit become include rows of LogOnToRegistrationServer

Account B link-first kit (B6), strong copies, wave 2. Built at 2e6aad5035. Gated at 5d829ed97b. Needs B_VECFILL_1 (landed). No header edit, and 0x00560D00 itself is not edited.

**Problem.** The landed text of CTCHeroOnlineScoreboard::LogOnToRegistrationServer (0x00560D00) holds strong bodies of eight other landed functions, so each is defined twice in the link. It is their retail translation unit.

**Fix.** 0x0055E040 EncipherMorsel, 0x0055E180 DecipherMorsel, 0x0055E2C0 CryptoMatic, 0x0055F090 StdEncryptString, 0x0055F140 StdDecryptString, 0x0055FB80 UpdateTransaction, 0x00560920 Explode and 0x00560BB0 GetDecryptedDocument keep
their notes and become one include of that file. CATALOG_EDITS.tsv gives 0x0055F090, 0x0055F140 and 0x0055FB80 the flags of 0x00560D00 (/Gr); the other five have them already.

**Names.** Only the self of 0x0055FB80 changes: UpdateTransaction is private in Ego_r.pdb and FableWin.pdb, and landed 0x00563480 binds it so. It now calls LHNetworkLib::LHHttpHeaderStatus::LHHttpHeaderStatus 0x00569C50 and
~LHHttpHeaderStatus 0x00569D30, and LHHttp2::GetHeader 0x00840B60, ReceiveDocumentAsync 0x0083EFE0, ReceiveHeaderAsync 0x00840740 and SendRequestAsync 0x008405F0, by the names landed 0x008411D0 binds. Both PDBs place all eight functions and the owner in one object, tc_hero_online_scoreboard.obj, and in no other.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's (LEAFEQ.tsv).

**Tests.** 0x00560BB0's behaviour test linked the row object. The unit's object also refers to EASY_KEY and MD5, whose anonymous-namespace names no other object can define, so the test now compiles the unit's source in its own
translation unit; its checks are unchanged. The other seven tests do not link the row.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00560BB0.

**Left.** 0x00561450 0x005615C0 0x00561980 0x00561DC0 0x005621B0 still bind the public spelling of UpdateTransaction; the LHSTRING kit moves them into the same file.

**Moves.** EXPECTED_MOVES.tsv (6).

## Landing
- Queue subject: `land: eight functions of the online scoreboard unit become include rows of LogOnToRegistrationServer, which holds their bodies, 6 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SCOREBOARD_1): the eight rows follow the landed text of 0x00560D00, their one translation unit in both PDBs; UpdateTransaction takes its private spelling. Leaves unchanged, no header edit. Built at 2e6aad5035.`
