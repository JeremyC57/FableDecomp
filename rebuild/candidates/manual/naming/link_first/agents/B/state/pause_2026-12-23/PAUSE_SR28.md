# SR28 paused 2026-12-23 (owner: save usage). No process of mine is running.
K_LAST_1: READY, 15 rows, builder B4 after B_LIBPK_1.
- Plan $S/sr/ORIG_OPEN/PLANS/K_LAST_1.md, texts $S/sr/ORIG_OPEN/src2/<addr>.cpp, lines $S/sr/ORIG_OPEN/K_LAST_1_lines.tsv
- One new header: $S/sr/ORIG_OPEN/newh_K6/engine/CCharString_TextEqualsExpanded.h
- Really run on the final texts: grades (15 RELOCATION_MATCH), landed tests (15 PASS), ln, lmpre, selpick, vtpre, clash6b: no stop.
- uc, closes, spl, sx ran just before the last edit of 00bd91c0 / 00bd9200 (shared C3DBone2.h instead of a local model); not repeated, both rows match.
- Not run: the ret.py list was read only for 00bd9200 and 0090ba20 (no outside caller). The builder's own link test and the gate are still to do.
- Names closed: 00a819b0 00c466b0 00c5c130 00c3d0d0 009bf5e0 00bd9200 0090ba20 (7). 00a01b50 needs C's 00699090 as well.
Open
1. Owner's question (main puts it): may a compiler-generated destructor without a PDB record of its own be a home? Case 00a3f470. SR24 offers
   ~pair<pair<CCharString, CCharString>, CSoundAtmosChannelLH*>, text $S/sr/ORIG_OPEN/src3/SHARED/src/00a3f470.cpp (RELOCATION_MATCH).
   For: about ten landed neighbours use the type; 21 landed rows emit it with retail's 19 bytes; position after 00a3f340.
   Against: ~pair<CCharString, CCharString> has the same bytes; the choice rests on the order in the unit. SR28 did not recheck this.
2. PLAN2.tsv, KITS2.md and SHARED.md have no K_LAST_1 entry yet; the plan file above holds everything.
3. 00669df0 = ~_List_base, 0066a1c0 = ~list: correct after C_BASEDTOR has landed, then rerun uc.py O2_7A.
4. Old name texts of 00916ef0 0086cc50 0086e5c0 009e1750 in PLAN2.tsv / kitdef.py are out of date.
5. 00820e20: B6 takes the newer text into k74 (src2/00820e20.cpp). The landed tests of the 26 texts given to C were not run by me.
6. The 103 B callers of the eight names: $S/sr/ORIG_OPEN/CALLERS_8_B.tsv.
OPEN_NOW_PLANS.tsv and OPEN_NOW_LEFT.tsv are up to date for the 494 names. Next command after a landing (also rewrites both):
  cd $S/sr/SR28/p2 && nice -n 19 python3 -B tmp/on10.py
