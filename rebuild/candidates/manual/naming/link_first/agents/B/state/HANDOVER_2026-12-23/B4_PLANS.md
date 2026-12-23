# B4: plans never started and open leads (2026-12-23)
Tools: tools_B4/ (LANEROOT stands for the old lane folder of this machine; p9_b4.env.txt shows the variables). Nothing below was built or gated. "Draft" means a row text that matched in a trial compile at some time; compile it again first.
Kits with their own folder: B_LEFTOVER_1, B_LEFTOVER_2, B_LAST_1, B_LIBPK_1, B_PROFILES_1, B_SHAPES_1, B_CHUNKEDFILE_1.

| Kit | Rows | What | Where the text stands | Waits for |
|---|---|---|---|---|
| K6_DECAL | 00bee420 00bee4e0 00beea00 | heap push of the texture decals | research/K6_DECAL | K1_15 landed (it makes 006cade0 pick-any) |
| K6_GUILDSEAL | 0049c9b0 | CWorld::SetGuildSealRecallPos | research/K6_GUILDSEAL | K_SCANINCL |
| K6_WAD | 00501d30 00502170 0050b450 | the level list of the world file | research/K6_WAD, research/K6_HOMES | 00414e30 as a pick-any home (on the MAY list; B_LEFTOVER_2's README names its copies) |
| O2_WIDE | 0099cc80 00a3e4b0 00a3e800 | callers of the wide string group | research/O2_WIDE; use the newer header patch plans/B4_HEADER_PATCHES/hdr_O2_WIDE.patch, not the one in research | the wide string kit (homes 0099af00 0099af10 0099bff0 0099c550; plan research/WIDESTR); engine/CSoundManagerLH.h stood in a claim of C (C_CTABLES) |
| B_DATAGRAMM_1 | 0090ba20 0090ba50, with 0090aa40 0090b160 | ~DatagrammPacket and its deleting destructor, cut from B_LAST_1 | plans/B_DATAGRAMM_1 (texts of the first two, table lines, two placement lines); the other two have no text | 0090aa40 and 0090b160 must be in the same kit |
| - | 00ac5190 00ac56f0 | mesh material chunk names | plans/B4_DRAFTS | C_ENGNAMES_1 |
| - | 00aa46b0 00aa4710 00aa49f0 | animation file chunks | plans/B4_DRAFTS | C's rename of 00aa49d0 |
| - | 00abecf0 | deleting destructor of the unique vertices chunk | plans/B4_DRAFTS | B_CHUNKEDFILE_1 |
| - | 007b4f20 007b5030 | copy of the crime bribe records | plans/B4_DRAFTS | not finished, no kit |
| K3_10 part | 00b97cb0 | cut from B_LEFTOVER_1 | plans/B4_DRAFTS; plan in research/K3_10 | 00b97e90 00b96760 00b96150 00b95fa0 in the same kit |
| - | 00963640 with 0097b900 and 00921630 | GetSubDef must not be emitted pick-any | draft of the first in plans/B4_DRAFTS; offered to B7 for B_STRONG_35, no answer | - |
| - | 0095d310 0095d4c0 0095d590 | fire point vector, cut from B_EVENTVEC_QUEST_1 | plans/B4_DRAFTS/firept_*: three rows and four failed forms: a (row-end `s`), b (specialized destructor), c (extern template), d (specialized class) | a cure: the deleting destructor of CIntelligentPointer<CThingCreatureBase> comes out in 30 bytes (speed form), its home 004d6915 has 28 (size form) |
| - | 005359d0 | _M_insert_overflow of vector<CCountedPointer<CComponent> > | no text kept; the home matches on the shared headers | used differing copies in 00533bc0 00551ea0 005b76d1 005b8743 need the __fastcall helpers in size-mode files |
| - | 00519230, 004ff900 with 00820f80, 0052bd10 with 005248b0, 006cade0 | single rows, parked | plans/B4_DRAFTS | only if wanted; 006cade0 is in K1_15 |
| ABILITY + SPLINEPOS | see the file | parked | plans/B4_DRAFTS/ABILITY_SPLINEPOS_* | - |

Vector homes still open and in no kit of mine, with the caller whose used copy differs: 0066c3f0 (008f4990), 006f25a0 (006eab00), 0088cc20 (0088cf20; on engine/CVectorMap.h with CKeyPairCompareGreater.h it came out equal), 0070b240 (open_names/CURE_0070b240.md), 0043212b with 00431f90, 0086e3b0 with 006755a0 and 0086e880.
Leads without text: 00462ca2 (a question for A), 00812320 (its real name is not known), callers 00c1c030 00c1c0b0 00c1c1a0 00c1c700 of CODA_GetCaps, 00c6abe0 and 00c3c890 (exist in retail without rows), 00cb1280 00cb12a0, further CCmdQueue and CDeferredCommand rows, readers D and F of the scalar group, the twin group at 00c3b0b0.
plans/B4_HEADER_PATCHES also holds two renewed patches of SR29's research (k74 for CMapInfo.h, kx for CCodeSectionManager); all three apply to 617ea69cba.

Lessons for whoever goes on:
- A name is closed only when EXPECTED_MOVES.tsv holds its move. The READMEs of my kits were not all corrected for that; each STATUS.md names the difference.
- VC7.1 compiles template members in the pragma setting at the end of the unit, and explicit specializations at their own point. `template<> inline` under `#pragma optimize("", on)` gives a size unit the speed form of a home.
- The build reads compiler flags from the committed catalog: each kit's tools/pre.py puts them into a throwaway commit in an own clone that cannot push.
- An include row outside the kit needs an OPTION_S.tsv line when its host is in the kit (tools_B4/funcs.py prints MISSING).
- An outside row that keeps an unused copy under an old stand-in name stops step 3d; an `addr:` line in NOHOME_BOOK.tsv is right only when the copy equals retail there.
