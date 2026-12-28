# STATE D1 - PAUSED 2026-12-28 about 12:20 (wish of the owner). Nothing of mine runs. Go on only when B2 writes.
STOPPED, counts as NOT done:
- Build of C_GETSUBDEF_1 (53 rows): stopped in the early clash step (headpairs), before chain_hdr; no kit file written. The folder codex_review/kits/C_GETSUBDEF_1 and b/C_GETSUBDEF_1 still hold the OLD build with 51 rows (900f7117aa, base 21fc1e10c2): void.
- Trial checks of C_GETSUBDEF_2 (sh2/gs2): stopped in the first vtpre step; no result.
- Both work trees clean at 941c447f8f; build lock free. Nothing was deleted at the pause.
FINISHED:
- C_KRAKENBEAM_1, C_THINGCONSCIOUS_1 landed. C_LASTTABLES_1 built at 65e6ebb97d, stage 1511aae377df3105b3e446fad5197b0ee5846a23, closing checks clean, with B2.
- C_GETSUBDEF_1, 53 rows: sources, 5 headers, tests, README (sh2/README_C_GETSUBDEF_1.md) ready; trial checks clean on af1aa63090 (sh2/g1c: 6b 0 clashes, 7 HEAD pairs, 53 tests, call targets 0 new).
- C_GETSUBDEF_2, 8 rows: sources whole in the trial, 2 tests (control 50 of 50), README draft with four open marks: @COPYLINE@ @THIRD@ @STAYS@ @CHECKS@.
NEXT COMMAND, C_GETSUBDEF_1 (L = lanes/CB3):
  rm -f L/sh2/fing1.done; nohup bash L/sh2/afterg1.sh &      (waits for census and lock; out: sh2/buildg1.out, sh2/fin_C_GETSUBDEF_1.log)
  then: bash L/sh2/close.sh C_GETSUBDEF_1; read C_GETSUBDEF_1.pk5.txt (only the 5 booked NEQ-GAINED allowed); compare HEAD pairs by hand (7, was 8); kit_tests.log anew if a test is swapped; sha to B2 with the list of changes against 900f7117aa on top.
NEXT COMMAND, C_GETSUBDEF_2:
  bash L/sh2/chkkit.sh C_GETSUBDEF_2 sh2/gs2 nohdr   (nice, in the background; read vtpre uckpre calltgt clash_t lm sd6b_t callers in sh2/gs2, d1/chk_ and d1/pt_), headpairs if the pair count is not 0, includers
  then fill the four marks (uckpre / uc_count for COPYLINE and STAYS; home of GetDef<CThingBaseDef> by name and number for THIRD), run L/sh2/aftergs2.sh, close.sh C_GETSUBDEF_2, sha to B2.
- B2's word for both builds stands (one at a time), but wait for the word that the pause is over.

# STATE D1 (2026-12-28, midday)
- C_THINGCONSCIOUS_1 and C_KRAKENBEAM_1 LANDED, work folders deleted.
- C_LASTTABLES_1 (00d907b0 00d90b30) BUILT at 65e6ebb97d, stage 1511aae377df3105b3e446fad5197b0ee5846a23, sent to B2.
- C_GETSUBDEF_1 now 53 rows (00658fa2, 00783380 added: closed set of GetSubDef<CVillagePeopleDef>), trial checks clean (sh2/g1c), build started with sh2/afterg1.sh (buildg1.out, fin log, fing1.done). Then: bash sh2/close.sh C_GETSUBDEF_1 (all closing checks), read pk5.txt (only the 5 booked NEQ-GAINED), send the sha as a diff against 900f7117aa.
- C_GETSUBDEF_2: EIGHT rows left (004085f0 00408820 00417a58 00b26360 0051fd80 0064bfba 00859ef0 00cbfb7d), drafts whole in in/, no header; to do: comments (Shape lines that speak of stand-ins), marks, tests for 004085f0 and 00408820, README, checks. Word for the build is given.
- NOT MINE: 0041d8e7 005c770c 005ee3b3 005fb630 00605570 005ff190, home 0042b312 (CB1, C_GETDEFUI_1).
- New tools: sh2/close.sh, hn/pragmas.py, gs/pfall.py (class record of a PDB with access), gs/jm/dd.py (side by side), hn/tests10.py.

# STATE D1 (2026-12-28, evening)
- C_THINGCONSCIOUS_1 accepted by C, in the full gate: do not touch its folder.
- C_GETSUBDEF_2 (B2 decided): TEN rows, no header; drafts in in/. 00659164 + CVILLAGEDEF block: out/C_GETSUBDEF_later, after C_GETSUBDEF_1 has landed. No build before B2 says so. C_GETSUBDEF_1: keep lane; new pre-check on 8fbb71bd77 or newer is mine later.
- C1001: in 00659164 a bodiless `template <> bool CDefClassBase::GetSubDef<CVillageDef>(...) const;` before or behind the shared body gives "fatal error C1001: INTERNAL COMPILER ERROR" at thingDef->GetSubDef(&PDef).

# STATE D1 (2026-12-28, C_THINGCONSCIOUS_1 built)
- C_THINGCONSCIOUS_1 BUILT at 05114a7adc (has A's MAY line), all closing checks clean, test swapped once (shadowed _purecall stand-in out); sha sent to B2. b/ and kit folder stay until it lands.
- NEXT: table work from B2, else C_GETSUBDEF_2 (paused, see below).

# STATE D1 (2026-12-28, 00ef3f00 again; lookup kit C_GETSUBDEF_2 paused)
- C_KRAKENBEAM_1 with C. ORDER from B2: lever for ??_GCScriptThing 87 + ??_GCIsThingX 45 from 00cf4ec0/00e20600, carry to 00ef3f00 (forms A, C). Trials only.
- NOT MINE: 0041d8e7 005c770c 005ee3b3 005fb630 00605570 005ff190 and home 0042b312 (CB1, C_GETDEFUI_1).
- PAUSED C_GETSUBDEF_2: gs/g2/ (mv.py with kit 1 headers in inc/). 00659164: d_ = generic header include, own EQUAL, 00512fe0 copy 182=182; GetSubDef<CVillageDef> needs a SIZE_BODY switch (home 0065f440 162); bodiless specialization = C1001; two unused 27/24 -> CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY. 783380: MaleDef=MaleUnemployed, FemaleDef=FemaleUnemployed, MaleChance=ProbabilityOfHomsexuality... in engine/CVillagePeopleDef.h. gs/next_rows.txt = row list, ED lists looked up.

# STATE D1 (2026-12-28, Kraken built)
- C_KRAKENBEAM_1 BUILT at 51f78e4007, stage 0c1d7d9c51f5c537436dcb49f110c6a649b9dd14, all closing checks clean, N=0; sha sent to B2.
- 00ef3f00: C looks for the cure; files in out/00ef3f00/.
- NEXT: B2 names table work; otherwise the next lookup kit from gs/plan.tsv (CVillagePeopleDef 00658fa2 00783380 00659164 plus single rows).

# STATE D1 (2026-12-28, after the movie rows)
- LANDED: C_MOVIE_3 (seven rows; its folders deleted), C_MOVIE_5 (00edf3a0 00edfa00 00efc500; full gate passed, stored; do not write to its kit folder).
- C_GETSUBDEF_1 BUILT, stage 900f7117aa, base 21fc1e10c2: B2 reads it when no table kit waits. Leave b/ and the kit folder.
- 00ef3f00 (kit name C_THINGCONSCIOUS_1): not whole, see gs/mv/k3/00ef3f00.cpp (form A), m5.out, m6.out; C: no booking of the 46-byte ??_GCIsThingConscious (used by the class table), no newly gained used copy that differs. Test in in/C_THINGCONSCIOUS_1/tests.
- NEXT: ask B2 for table work first; then C_KRAKENBEAM_1 (in/, README draft sh2/README_C_KRAKENBEAM_1.md, needs chkkit again on the new head; pad_align rule R1e), then the next lookup kit (gs/plan.tsv; smallest: CVillagePeopleDef 00658fa2 00783380 00659164 plus the single rows; 005fb7e0 on top of CB1's version).
- sh2/PIN removed (old value in gs/PIN.old). sh2/line6.sh with hn/headpairs.py (user: "Let old ones through"); N and names in every message.
- Tools: gs/mv/mv.py (trial of a row against Fable.exe), mat.py/m5.py (sweeps), hn/swaptests.py, hn/rt3.py (tests without control), hn/includers.py.
- In messages: "used: N total / N new; unused: N new".

# STATE D1 (2026-12-28, NEW PRIORITY: movie handle rows)
- User via C: "finish the remaining tables as fast as possible". Order: C_GETSUBDEF_1 closes (build running), then ONLY movie rows: 00deb000 00eb10c0 00eb15c0 00eb19c0 00eb23e0, then 00eb3740 00eb4f80 00edf3a0 00edfa00 00efc500 (both ~CCountedPointer and ~Movie called; ~Movie 66 bytes). Form: flags /Og- /d2vol8, `#pragma optimize("g",on)`, FABLE_RETAIL_SCOPED_MOVIE_PASS33, FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR, one-member scope struct; examples 00d0fe80 00e19560 00d0ee70 00d109f0 00d246c0. First whole row: flags + text to B2 at once. Work in gs/mv.
- Resting: C_KRAKENBEAM_1 (in/, all trial checks clean, README draft sh2/README_C_KRAKENBEAM_1.md), next lookup kit (gs/plan.tsv).

# STATE D1 (2026-12-28, newest)
- BUILD of C_GETSUBDEF_1: sh2/afterg1.sh -> sh2/buildg1.out, sh2/fin_C_GETSUBDEF_1.log, marker sh2/fing1.done (4th start; PK_DEBT.tsv 5 lines; 00659164 ends with optimize("", on): used 20 total). After: rt.py on sh2/bo_, README marks ERR/NOT/TESTINC (sh2/README_ via hn/readme4.py), logs/HEAD_PAIRS.tsv + HEAD_PAIRS_CONTROL.txt, home_change --report, selcheck, altstage, sha to B2 with "used: N total / N new; unused: N new" (unused 5 new), ED rows. Then C_KRAKENBEAM_1 (007fc730 align 16 = 16, 007fc800 1 -> 16 listed; research/kb).
- User: "Let old ones through". B2's five limits. line6.sh now calls hn/headpairs.py run KIT when clash is not 0 (sh2/line6.before.sh = before; diff one line). clash_t.py unchanged. Expected 8 pairs (12 row lines); other or more: stop, tell B2. Before the first build: diff + control output to B2. Kit logs/: HEAD_PAIRS.tsv (sh2/hp_KIT/) + control output, no private paths.
- C_SHARED_1B landed; wt_cb3_t = 5561339903. Checks on it: sh2/kg2 (done = checks, done3 = header readers; CTCEnemy.h numbers to B2). Then uc19/uccmp again, rt.py on built objects, README (hn/readme4.py: 5 headers, CTCEnemy, HEAD pairs on top).
- 005fb7e0: next kit, on top of CB1's C_COMPDELETE_1 after it has landed (C tells). 007fc800 + 007fc730 stay back (A asks the owner); drafts kept.
- gs/lkall.py runs for the next lookup kit (gs/lkall.tsv).

# STATE D1 (2026-12-28, latest)
- NO BUILD until B2 quotes the user's answer about HEAD's own pairs in the build line; line6.sh and clash_t.py stay unchanged, no other way.
- ONE KIT: in/C_GETSUBDEF_1 (51 rows; C_GETDEF_1 has ended as a kit of its own). Waits for C_SHARED_1B to land (005b43a2 stands on its text); then: git tip into wt_cb3_t, BASE.tsv anew (rows + 4 headers), sh2/chkkit.sh C_GETSUBDEF_1 sh2/kg1 (4 h.diff there), testinc, everything again.
- Final sources trial: research/fin (all 51 own functions EQUAL). Clash 8 pairs, all HEAD's; strongdef 0 (C_JOINT). Used copies 79 -> 23 (uc19/uccmp on C_JOINT).
- Tests: hn/tests4.py + hn/tests6.py (48), full control run gs/rtall.out; 005b43a2 has C_SHARED_1B's test (not in in/.../tests: do not overwrite it), 005af64e and 005b4eba keep landed logic tests.
- README: hn/readme4.py [OBJDIR] -> sh2/README_C_GETSUBDEF_1.md; open marks @ACCESS@ @TESTINC@ @ERR@ @NOT@ @LEFT@.
- CATALOG_EDITS.tsv: /d2inlT77 for 006ddcd0, 006de8c0. No renames, unwind rows 0.
- Source texts are made by gs/cm16.py (16 GetDef rows, comments) and gs/unit6de.py (trophy unit).

# STATE D1 -- 2026-12-28 C_GETSUBDEF_1 (24 rows), C_DISPLAYPRIV_1 built
- C_DISPLAYPRIV_1 BUILT, stage sha f38b5cd0985937ec1449228206a04a836d161793, base f531a6f0bd; read by B2, with C. Leave its folders.
- C_HOMENAME_3 landed; its build folders are deleted.
- C_GETSUBDEF_1: in/C_GETSUBDEF_1 (sources from gs/mk.py + research/sk + gs/comments.py; tests hn/tests4.py; HAND through hand_fix.py), all rows equal. Checks: bash sh2/chkkit.sh C_GETSUBDEF_1 sh2/kg1. NOT built: clash check shows 2 pairs of HEAD (005b36e9 GetPos, 007079e0 UploadChangesToGraphics); asked B2. sh2/line6.sh asks 0 pairs: do NOT loosen it.
- Later kit: 009c0e50 calls ?Init@CRenderManagerCore, home 00a0a940 spells CRenderManagerCore_Init. Rows outside with differing pick-any GetSubDef copies: 005d66ba 00664ba0 006de8c0 0072f170 008af850; strong: 00811470 008115a0 (kit 2).

# STATE D1 -- 2026-12-28 04:05 UTC
- C_HOMENAME_3 FINISHED with 12 rows, stage sha 08d1f5a3a544d0c5fc30bea7fba63c22aa586fac (comment of 0040f390 mended), base facc33723d, sent to B2. Leave b/C_HOMENAME_3 and the kit folder until it has landed.
- Out of it: 007fc800 with 007fc730 (leafeq.py refuses alignment 1 -> 16; question R1c with A); draft in out/KRAKEN_ENDATTACKBEAM.
- For a later kit: 009be980 InitVirtualPixels private, with 009bf160 009bf220 009c0e50. out/EHSC_ROWS.tsv is the list of rows with an exception flag.
- New rule of the owner: for every copy a kit calls wrong or replaces: call target in Fable.exe, overloads in the PDBs, number of homes (hn/copycalls.py, hn/callers.py).
- No process of mine runs.

# STATE D1 -- 2026-12-28 03:45 UTC
- C_HOMENAME_1, _2 LANDED. C_HOMENAME_3 (14 rows, all claimed, headers accepted, GO from C) in the build queue: sh2/afterk.sh -> sh2/buildk.out, sh2/fin_C_HOMENAME_3.log, marker sh2/fink.done.
- After it: rt.py on sh2/bo_C_HOMENAME_3/n; calltgt with sh2/kh3/names.tsv; home_change --report; altstage; testinc into logs/; the five other rows of 007fc730's file (007fc6f0 007fc710 007fc7a0 007fc7d0 007fc820): functions and landed tests on the finished stage -> logs/unit_rows.log (README names it); sha to B2.
- New tools: hn/callers.py KIT, hn/copies.py SYMBOL OBJ ROW..., hn/mini.py, hn/exedis.py, hn/fsscan.py; d1/chk.sh now compares with the tip instead of wt_gen; fin6.sh accepts an access letter only if in/KIT/ACCESS_HEAD.txt names it.

# STATE D1 -- 2026-12-28 03:20 UTC
- C_HOMENAME_2 accepted by C, full gate runs; leave its folders.
- C_HOMENAME_3: trials only, all equal: hn/mini/{dm,kr,ra1,ins,ss1,mh,er}.cpp, header trial hn/inc3/engine/CFileFormatBrush.h, tool hn/mini.py FILE [FLAG] PART=ADDRESS. List and questions sent to B2 (flag /EHsc of the display manager file, pick-any of 0040f390, header texts, claims). Waiting for the answer before drafts.

# STATE D1 -- 2026-12-28 03:00 UTC
- C_HOMENAME_1 LANDED (7427904d05); its build and trial outputs are deleted, in/C_HOMENAME_1 and lists kept.
- C_HOMENAME_2 FINISHED, stage sha 4410e80394a080f51af644e76487df5e4c0655ad, sent to B2; built on a0692e65fb, 23/23 again at 423e8944b8. Do not touch b/C_HOMENAME_2 and the kit folder until it has landed.
- Next names kit (no order yet): 009bf7e0 009be340 009be380 009bfb30 in one file; 007fc800; 00789ab0 0042e3ce 00aecf90 004fa860; 0040f390.
- No process of mine runs.

# STATE D1 -- 2026-12-28 02:30 UTC
- C_HOMENAME_1 FINISHED with 34 rows, stage sha a09787082ba851c25311947dfb8f3c510fd38f0a, sent to B2. Leave its folders until the gate is through.
- C_HOMENAME_2 builds (sh2/buildi.out, fini.done).
- d1/orphan_cache filled from the shared cache (read only there).

# STATE D1 -- 2026-12-28 01:53 UTC
- sh2/both.sh runs: C_HOMENAME_1 with 34 rows (009bae10 as thin row of 009baa10; cure of the orphan at gate step 3d) -> sh2/buildj.out, finj.done; then C_HOMENAME_2 -> sh2/buildi.out, fini.done (first build stopped at the tracker: 007fc6f0 and 007fc710 go to agree_descriptive because of their DESCRIPTIVE lines; EXPECTED_ADD.tsv, and chain_hdr.sh now lets it replace a line).
- tools/preb.sh now runs kit/orphan_check.py too (output KIT.orphan.txt). Copy of C_HOMENAME_1 df29c74f95 for the difference: sh2/kit1_df29.
- After each: rt.py on sh2/bo_KIT/n, calltgt with names.tsv, home_change --report, altstage, testinc into logs/, selcheck, sha to B2.

# STATE D1 -- 2026-12-28 C_HOMENAME_2 builds
- C_HOMENAME_1: new stage sha df29c74f95d3afcb6abd7a2a61deafb3bef3d40a (007c3070 without its noinline switch), with C. Leave kit and build folder until the gate is through.
- C_HOMENAME_2: C said yes, building on 3f6e301de5: sh2/afteri.sh -> sh2/buildi.out, sh2/fin_C_HOMENAME_2.log, marker sh2/fini.done. After it: rt.py on sh2/bo_C_HOMENAME_2/n, calltgt with sh2/kh2/names.tsv, home_change --report, altstage, testinc.py into logs/, sha to B2. A tracker stop: EXPECTED_ADD.tsv or MANIFEST_RELABEL.tsv.

# STATE D1 -- 2026-12-28 01:25 UTC
- C_HOMENAME_1 FINISHED, stage sha c36ef97b9cb617d46374dd7850a263837558a052, sent to B2. Do not touch its folder any more.
- C_HOMENAME_2: FIXED at 23 rows, all claimed; inputs complete, tests pass; checks run (sh2/checkh2b.sh -> sh2/kh2/done2). Build only after C's yes: afterh.sh with K=C_HOMENAME_2 and its title.

# STATE D1 -- 2026-12-28 01:07 UTC
- C_HOMENAME_1: build runs on b7a983488c (sh2/afterh.sh -> sh2/buildh.out, sh2/fin_C_HOMENAME_1.log, marker sh2/finh.done). MANIFEST_RELABEL and CATALOG_EDITS added (tracker). Then rt.py, home_change --report, selcheck, altstage, testinc.py on the finished stage, log into logs/, sha to B2.
- C_HOMENAME_2: now 23 rows (added 007fc7a0 007fc7d0 009fbfb0 009fc020, Option S; claims of the last two asked, the first two still to be told). Checks: sh2/checkh2b.sh -> sh2/kh2, marker done2. README from hn/readme2.py (OFF= text for the header readers). Not built.
- New standing checks: testinc.py (agents/C/state/HANDOVER_TABLES/TO_B2), strongdef_check (tools/sd6b.py) before a kit is shown, one "Cures tried for" line per DIFFCOPY_REF line, README names every home whose selection changes, copies outside the kit "- home 0xHOME SYMBOL: 0xROW. ...".

## State 2026-12-28 00:45 UTC, C_HOMENAME_1 in the build (newest)
- C_NEWROWS_1 landed (cb6a03c93c).
- C_HOMENAME_1: in/ complete (33 rows, 33 tests from hn/mkt.py + tests_a.py + tests_b.py, harm/, HOME_CHANGE for 7, README from hn/readme.py). Build: sh2/afterh.sh waits at build.lock -> sh2/buildh.out, sh2/fin_C_HOMENAME_1.log, sh2/finh.done. Then: hn/rt.py on sh2/bo_C_HOMENAME_1/n, home_change --report, selcheck, altstage, localmodel, sha to B2.
- Next names kit (research/hn3, headers in hn3/hdr, texts must go to B2 before use): equal: 007fc6f0 007fc710 007fc730 007fc820 (one file) 007fc8e0 0081e810 00aed050. To try again: 00643f79 00af3ee0 008f5fa0. Not begun: 0045389e 004e001a 004e1367, 009fc250 family, 009be2d0 (hn3/009be2d0.first.cpp) + 009bfb30.
- Tools: hn/hand.py (HAND.tsv from relocations), hn/fwcalls.py (calls of a FableWin function), hn/ad.py (asm beside Fable.exe), hn/neigh.py, hn/noinl2.py (noinline in the preprocessed text), hn/rt.py KIT OBJDIR (tests with errors), sh2/calltgt.sh (on wt_cb3_t).

## State 2026-12-27 23:50 UTC, C_NEWROWS_1 built (newest)
- C_NEWROWS_1 (00778de0 own file, 0082cfd0 thin of 0082d920): stage sha 36a6fe582b0b1ce16b548243942e50dc22103e30, base 3e588b6816, pre-check passed, sent to B2. Made by nr/mkkit.py (hand-made kit without an owner row), nr/go.sh (build + preb), nr/t.py (tests with errors), in/C_NEWROWS_1/control/fill_bytes.py (bytes column from our objects). Do not touch the folder.
- Next: C_HOMENAME_1 after C_ANIMENTRY_1 has landed; meanwhile drafts of the next HOMENAME kit in research/hn3.

## State 2026-12-27 23:35 UTC, C_HOMENAME_1 drafted (newest)
- 33 of 33 drafts equal on tip 32610b466f (research/hn2/src). Repeat all on the newest tip once C_ANIMENTRY_1 has landed (B2 says when): `rm -rf research/hn2/t`, then `bash research/tools/tt.sh hn2`.
- HEAD tree is wt_cb3_t only. wt_gen: I had overwritten 29 files there, B2 restored them; never write or use it again. $L/ht leads to wt_cb3_t.
- Still to do for the kit: in/C_HOMENAME_1 (HAND.tsv, HOME_CHANGE.tsv for 7 operators, tests, harm/ for the 4 unused copies of 00693b30 / 00693dc0, README), leafeq, homes.sh, build lock.
- Next kit (reasons go into the README of this one): 0045389e 004e001a 004e1367, 009fc250 009fc410 00a23b00 00b2ad90, 009be2d0+009bfb30 (first draft in research/hn3), 007fc820+007fc8e0, 0081e810, 00aed050, 00643f79.

## State 2026-12-27, C_HOMENAME_1 proposed
- C_ACTTAB_3 (cc5f4c30..., base d88b53eec3) and C_SUMMONER_1 (fd70a64e...) are built and accepted by C. Do not touch the folders. sh2/PIN is deleted.
- C_HOMENAME_1: list out/HOMENAME_1.tsv (42 rows, 23 class headers, none edited), the rest out/HOMENAME_REST.tsv, both sent to B2. Nothing drafted, compiled or built: wait for C's claim and for the build lock (D3 has it for C_SHARED_1).
- Tools in hn/: diffnames.py, namesplit.py (paths changed), filter.py (claims, D3), score.py (proof from Fable.exe and FableWin.exe), cost.py, pick.py, list1.py.
- Trial first, return type against the PDB name: 0042e3ce 00aecf90 (int in the code, bool in the name), 004fa860 (this returned, void in the name).

## State 2026-12-27, after the build of C_SUMMONER_1
- C_SUMMONER_1: built, sha fd70a64e..., base d88b53eec3, sent to B2. Do not touch the folder.
- C_ACTTAB_3: refused twice: (1) HAND.tsv of 00693c70 (wrong old name of 00696830; class tables 0123e7d8 and 01238c6c missing), (2) tracker moves 00696560 00696830 -> split_fixable, now in in/C_ACTTAB_3/EXPECTED_ADD.tsv and on top of the README. The sha cc5f4c30... is void. Third build: sh2/aftera.sh, output sh2/builda.out, marker sh2/fina.done.
- sh2/PIN holds the base for line6.sh, chain_hdr.sh, preb.sh; delete the file and they take the newest tip again.
- line6.sh stops now when the pre-check stops. Before a build: sh2/preleaf.sh KIT (leafeq.py on the pre-check objects).
- Screening of the 26 rows done: out/SCREEN_AND.tsv, none becomes whole; trials research/an1 to an4. No kit from it.
- Landed: C_SCRIPTREST_3, C_QUESTSTRONG_1; their build folders are deleted.

# D1, state 2026-12-27 23:00 UTC (newest)
- C_QUESTSTRONG_1: built (sha 24cfcb4a), accepted by C, in the gate. Do not touch the folder.
- C_SCRIPTREST_3 (00d71b30 00da4e30 00f051d0): build started (sh2/afterr3.sh -> buildr3.out, fin_C_SCRIPTREST_3.log, finr3.done). Then postb on sh2/bo_C_SCRIPTREST_3/n, selcheck, home_change --report, altstage, sha to B2.
- C_ACTTAB_3 (5 rows): in/ complete. Build: `rm sh2/fina.done; python3 sh2/lonum.py C_ACTTAB_3; bash sh2/aftera.sh`, only when B2 says that C_APPEAR_1 has landed.
- THEN: screening, count only, no kit (C's order): one region `inline_depth(0)` round ~CIsThingAlive / ~CIsThingConscious, ~CScriptThing in sight. Rows: 00ce15e0 00d22880 00d29db0 00d2a180 00d732f0 00d823a0 00df4be0 00df80b0 00e292c0 00eb23e0 00eb3740 00eb4f80 00edf3a0 00edfa00 00ee2db0 00ef3f00 00ef6f40 00ef6fe0 00ef7060 00ef87d0 00efc500; of the 71 others (THING_ALIVE_LEFT.tsv, "expanded in the own function") only those with a wrong used copy today. Columns: own function equal, wrong used copies before / after, tables. Table to B2.
- Rule found: ~CScriptThing scores 63 in ??_GCScriptThing (expanded) and in ~CIsThingAlive (called); no /d2inlT value gives both, one region does.
- Closed: 00ef3f00, 00df4be0, 00d32630 (reasons in out/). Every scan needs one value with a known result; read with research/tools/fseval.py.

# D1, state 2026-12-27 20:30 UTC (newest)
- C_ENGCLASS_1: built, accepted by C, full gate. Do not touch the folder.
- C_SCRIPTREST_2 (00e0f4e0 00e386e0 00efeb60): waits until pair 00ef7ab0:00e386e0 is in the tree (B2 says when). Then: rm sh2/fin2.done, sh2/after2.sh, postb, selcheck, sha.
- C_ACTTAB_3 (004dabbc 004dac1a 007ebdd0 00693c70 00696830): in/C_ACTTAB_3; five tests pass. Kit files being finished. Build only after C_APPEAR_1 landed and pairs 00450e6e:00693c70 0045170f:00693c70 are in the tree.
- 00f051d0: equal in research/gd3 with two existing header switches (one holds inline_depth(0)); question to C sent. Wrong used 1, new 0; HEAD 3.

## 2026-12-27, night (newest)
- **C_ENGCLASS_1** (7 rows): in the queue behind D2 (sh2/aftere.sh -> sh2/builde.out, sh2/fin_C_ENGCLASS_1.log, sh2/fine.done). 00b0f310 is an explicit instantiation now. After the build, before the sha: `bash sh2/postb.sh C_ENGCLASS_1 <abs>/sh2/bo_C_ENGCLASS_1/n` (tests plain, with 0xDD, with one error each; output sh2/postb_C_ENGCLASS_1.out). calltgt needs sh2/ke/names.tsv as 5th argument, else NEW 1 (0x009E9900, named in the README).
- **00415e50**: stays as at HEAD (alignment rule). out/WIP_00415e50/, out/ALIGN_EDGE.tsv written for B2.
- **Second ideas**: research/IDEAS_D1.md. CPredicate_And rows and 00ef3f00 closed with causes; 00efeb60 at 856 of 751 (research/bm2), six compiles used.
- **C_SCRIPTREST_1** landed: its folders can go. **C_SCRIPTREST_2** (00e386e0, 00e0f4e0) waits for A's NullCoord.

# D1, state (2026-12-27, evening)
- **C_SCRIPTREST_1** (8 rows: 00e0f4e0 00d33280 00d9e930 00d9feb0 00d9fed0 00e7ef70 00e7f1f0 00e7f210): C said yes to rows, header switch and the two 25-byte copies. Checks before the build clean. `sh2/afterr.sh` waits at build.lock, then builds and runs fin6.sh (log sh2/buildr.out, sh2/fin_C_SCRIPTREST_1.log, done: sh2/finr.done). fin6.sh now runs sh2/unref.py (references to the kept copies on the built objects). Then: report sha, edhits, edplan, tests vs FILES, HOME_NAME, access, 0xDD to B2.
- **Movie ??_G (home 006e7bd0, 87 bytes)**, research/mv: it comes out right when some function of the object calls ~Movie (006e7b80) out of line; when only 006e7ab0 is called it has 46 bytes. Retail's own calls per row: mv/retail.tsv (row, calls of 006e7ab0, of 006e7b80, stores of the table). 00ce15e0 00df4be0 00d22880 00d29db0 00d2a180 call only 006e7ab0: whole-file form. 00df80b0 calls both: try mv4 (Main in the class form). HEAD objects of the other rows: mv/all (running), then count with mv/count.py and write MOVIE_LEFT.tsv. Compiles for tries so far 11 of about 25.
- **Kit B** drafts: research/kitB_draft.sh writes fd2 (00e386e0 00d71b30 00efeb60 00da4e30) and tries them once; not run yet.

# D1: state 2026-12-27 15:20 UTC (newest)
- C_SPAWNEDHDR_2 IS BUILT: 101 rows at a2d0149472, stage sha 0f6500f8167ba0af831cae73bd1913d4d356ce60, not gated. Do not touch.
- C_SPAWNEDHDR_3: inputs in/, checks sh2/k3 clean, PRE_3.txt. Build after the gate of _2: `bash sh2/build.sh C_SPAWNEDHDR_3 "TITLE"` after `python3 sh2/mkreadme.py 3 third`; then `bash sh2/fin.sh 3 third`. _4 the same after _2 LANDED (checks4.sh -> k4; write PRE_4.txt).
- C_SPAWNEDPROC_1 (30 rows, after _4): draft research/spk; notes and C's conditions at the end of research/PLAN.md.
- Then: trial INLINE_DTOR on the rows with a wrong ??_GCScriptThing (B2's word first), incl. 00d71b30 00891d50.

# D1: state 2026-12-27 14:50 UTC (newest)
- C_SCRIPTPRED_1 IS BUILT: 15 rows at 7a150c72c9, stage sha 5bcb5a795d9675051a5c113887dcf0e5db02f7df, pre-check PASS, hcheck 10/0, not gated. Do not touch the folder.
- Trial (d) finished: research/sp/RESULT.tsv (343 rows). All CLEAN; 342 tests PASS, 00ddae40 needs the stand-in for ??1CCountedPointer<const CPredicateBase>. Rows of the kits C_SPAWNEDHDR_2/3/4: research/sp/kit2.rows, kit3.rows, kit4.rows (101 each); 40 rows later.
- Next: claims for C_SPAWNEDHDR_2 (B2), build it, then _3, _4 (third only after A landed the first). Then (e), then (b)+(f), one of the five BAD rows, OPEN_TABLES list.

# D1: state 2026-12-27 12:20 UTC

- C_SCRIPTCTOR_1 is with C (sha 86af602a96), do not touch. Kit 3 C_SCRIPTSPAWN_1: in/C_SCRIPTSPAWN_1 complete (10 rows, 2 headers, HAND, HOME_CHANGE, PK_DEBT, VT_GONE, CATALOG_EDITS, tests), README spawn3/README_draft.md. It is with C. BUILD only after A's MAY line for 0x00F344C0 and B2's word: line.sh copy with 3 clash pairs (00f28f90), as ctor2/line2.sh; run spawn3/checks.sh once more before it, and CD2/tools/thinof.sh. Open: does step 6 read table 012e37bc after the rename.
- Left out: 00f342b0, draft spawn3/left/00f342b0.cpp and research/proveK/hdr/CFireHeartPatternDef.h.
- Next: kit 4 C_SCRIPTPRED_1 (PLAN.md); unused copies only with the full harmless_copy.py form.

# D1: state 2026-12-27 11:15 UTC

- C_SCRIPTBIND_1 has LANDED (90bb69a936). C_SCRIPTCTOR_1 IS BUILT at 90bb69a936, stage sha 86af602a96f2f1753e2dccf4b1fb1ecad263eefa, pre-check PASS, 62 rows (00d005c0 joined), not gated. Do not touch its kit folder.
- Kit 3 C_SCRIPTSPAWN_1: drafts in spawn3/s (made by mk.py: 00d167c0 00d16bb0 00d16dc0 00e38f80; mk3.py: 00f08a30 00f08c30 00f08e90; mk4.py: 00e04bd0), header spawn3/ov/engine/CQ_AmbushTradersScript.h. One compile: spawn3/sw.sh FILE ROW none|S:a-b|T:a-b. All eight own functions EQ. nat.out = the try without the pragma. Still to do: 00f344c0 (research/proveK), 00f342b0, 00f28f90 (research/proveT), tables, copies, tests. No build without B2's word.

# D1: state 2026-12-27 10:12 UTC

- C_SCRIPTBIND_1 (46 rows): all checks clean, BUILD RUNS under build.lock (bind1/build.sh, log bind1/build.log, base 90d2c5a245). Then: calltgt on the built objects, d1/post.sh, sha to B2.
- C_SCRIPTCTOR_1 (61 rows, 9 headers): in/C_SCRIPTCTOR_1, README ctor2/README_draft.md (made by ctor2/mkreadme.py + CHECKS.txt, TESTS.txt), tests made by ctor2/mktests.py and ctor2/mkmark.py (29 on own object). Checks ctor2/checks.sh -> ctor2/k/*.out. Build allowed after kit 1, at the newest head with A's MAY line for 00cd4490. d1/chk clash lists 16 strong thin-row pairs whose host is outside the kit (15 as at HEAD): line.sh stops there, use ctor2/line2.sh.
- research/LATER_NAMES.tsv: 00401400, 00cdbf70. Answers of C: end of research/PLAN.md. Next kits 3, 4, 5, 6 in that order.
- Disk: 6,000 MB free before a build or joint trial; trial.py removes its overlay.

# D1 state, second start 2026-12-27 (newest)
- Research of RESTART_SCRIPT.tsv finished at 4a1b914bfa: research/PLAN.md, SCRIPT_TABLES.tsv, SCRIPT_SLOTS.tsv, SCRIPT_EXTRA_ROWS.tsv. Tools research/tools: base.py (exe, names; cache names.pkl belongs to 4a1b914bfa, delete it after a new head), measure.py, eq.py, copies.py, trial.py through t.sh (takes trial.lock), causes.py + mktsv.py (write the TSV files), mkbind.py mkent.py mklev.py mkthin.py mkpred.py mkhandle.py (drafts per cause). Trials: research/prove*/out.
- Kit 1 C_SCRIPTBIND_1: 46 rows, no header, no home, no name. Inputs in/C_SCRIPTBIND_1, trial bind1/ (out), checks bind1/checks.sh -> bind1/*.out, d1/chk_C_SCRIPTBIND_1.out, d1/pt_C_SCRIPTBIND_1.log; bind1/done when finished. NOT built: waits for C's answer through B2.
- Kit 2 C_SCRIPTCTOR_1: draft ctor2/ (49 rows, 9 headers), first whole trial in ctor2/out. Asserts of CV_TalentlessBardScript.h must be pinned (script1/pin.py).
- cl.exe can hang on a missing include or #error: trial.py checks the include of a thin row and kills the process group after a time limit.

# D1 state, newest first
- C_SCRIPTSLOTS_1 IS BUILT at 2a66e18424, stage sha 72174b3bd4b300c11a0e9c1474f95b442244e8e9, pre-check PASS, not gated, nothing committed. 87 rows, 24 headers. Folder closing/ is ready.
  Tools: gen5.py (rows + hdr, then pin.py), try.sh, leaf.py, hand.py, gone.py, mutants2.py, mkreadme.py -> README_draft.md; build: d1/line.sh C_SCRIPTSLOTS_1 script1/README_draft.md "TITLE".
  00d8f6d0, 00dd94f0, 00e0d6a0, 00e1bc70, 00f081e0, 00cdec30's test are written by hand (gen5 does not touch them).

# D1: C_CTCTAB_4 (2026-12-25)

C_CTCTAB_4 IS BUILT at 708b09973c, stage sha d50fe358f88e908a845e96dc2c81b73f4105bdc9, kit folder codex_review/kits/C_CTCTAB_4; pre-check PASS, not gated, nothing committed. Logs C_CTCTAB_4.*, d1/finkit4.out, d1/post4.out (d1/post.sh KIT = checks on built objects). Before the build 0071e180 moved onto the shared CMeshMorphSet (header policy stop). wt_gen stands at 62c3b91dd7. Nothing of D1 runs.
C_CTCPHYS_1 IS BUILT at 1e7dee9a42, stage sha ec1a76595712f12d27685dd0198595ed8ec9d48e; pre-check PASS, not gated, nothing committed. Logs C_CTCPHYS_1.*, d1/finkitp.out, d1/postp.out.
C_CTCTAB_4 passed its gate; C_CTCPHYS_1 is with C: do not touch. Next: kit C_SCRIPTSLOTS_1 (SCRIPT order 1, 31 tables), folder script1/

## 2026-12-27 18:35 UTC
- Handed over: C_THINGDTOR_1 e971f16d9f (gate passed), C_SPAWNEDPROC_1 3602e5cbf4, C_SCRIPTBASE_1 4bef14c3f4. Folders closed.
- Next: kit from the free rows (plan in research/PLAN.md "Free rows", drafts research/fd): 00e0f4e0 00d33280 00ce15e0 00df4be0 first. Tools: line6.sh/build6.sh KIT "TITLE", fin6.sh KIT, checks*.sh, research/tp for tests (rows.py, mk.py, rt.sh, mut.py, poison.py).

## 2026-12-27 17:20 UTC
- C_SPAWNEDHDR_4: done, be98f1f3cd, README final, with B2.
- C_THINGDTOR_1 (12 rows): sh2/after5.sh builds it (build5.out; a census stop is tried again), then sh2/afterfin5.sh runs fin6.sh (fin_C_THINGDTOR_1.log); then fin5.done.
- C_SPAWNEDPROC_1 (37 rows): everything ready; builds only when _4 has LANDED: `bash sh2/build6.sh C_SPAWNEDPROC_1 "TITLE"`, then `bash sh2/fin6.sh C_SPAWNEDPROC_1`. in/C_SPAWNEDPROC_1/BASE.tsv has the expected landed texts. Watch: 9 dead bindings, step 6 for 00e1c580, names without home.
- THING_LEFT.tsv: 34 rows.

## 2026-12-27 16:40 UTC
- C_SPAWNEDHDR_4: sh2/after4.sh waits for D2's queue (pid 12422), then builds; output sh2/build4.out. After LINEDONE: `bash sh2/fin.sh 4 fourth`, uc_count over the 101 rows, sha to B2.
- C_SPAWNEDPROC_1 (37 rows, 19 new tests in in/): checks run again in the background (sh2/checksp.sh -> kp); README from sh2/mkproc.py needs CHECKS_P.txt and the control count from research/tp/mut2.out. Builds after _4 is in.
- C_THINGDTOR_1 (10 rows, 9 new tests in in/): checks run again (sh2/checkst.sh -> kt); README not written yet.

## State 2026-12-27 14:00 UTC (newest)
- C_SCRIPTHANDLE_1 landed. C_SCRIPTHANDLE_2 (d71a968ec5) accepted, in its gate. Folders closed.
- C_SCRIPTPRED_1 remade: 14 rows (in/C_SCRIPTPRED_1, old text in C_SCRIPTPRED_1.old), pred9k/ (build.sh, line4.sh, harm4.py, mkreadme.py, README_draft.md, checks.sh -> k, after.sh runs checks then mut.py -> mut_all.out, unref.py). C said yes, A's pair is in d91f910f1f. Missing: pre-checks (wait for trial.lock), CHECKS.txt and MUT.txt for the README, then build after C_GRAPHBANK_1. After the build: emulator logs + unref to logs/control, hcheck, calltgt, stagecheck 14, finkit.
- After the pre-checks tell B2: wt_gen may move.
- research/tools/tabs.py counts tables by C's rule (names, slot functions, functions they call).
- Open: 23 rows with a wrong ??_GCIsThingAlive (PLAN.md); 00d82640 no cure.

## State 2026-12-27 13:40 UTC (newest)
- C_SCRIPTHANDLE_1 built: 56d4f186b61a6f550c19d39ef6e22ad6effca403 at d95f2532d1, read by B2, with C. Folder closed.
- C_SCRIPTHANDLE_2 (33 rows): in/C_SCRIPTHANDLE_2, hk2/ (build.sh, README_draft.md, checks -> hk2/k); build started (hk2/build.out). Then calltgt on built objects (as hk/bo), stagecheck 33, finkit with $L/hk2/README_draft.md, sha to B2.
- Then C_SCRIPTPRED_1 (pred4/build.sh; after it emulator logs, unref.txt, hcheck, calltgt, stagecheck, finkit). README: per row the measured reason why "declared only" fails.
- Third kit (00dfb320 00d1e3e0 00da9c70): texts research/slot0/h1/src; declared only fails (research/slot0/h4); harmless entries needed.
- wt_gen = c221fc37e3 since 13:35.

## State 2026-12-27 13:00 UTC (newest)
- C_SCRIPTBIND_1, C_SCRIPTCTOR_1 landed. C_SCRIPTSPAWN_1 (4f6f37bb5b) accepted by C, gate runs, folder closed.
- C_SCRIPTHANDLE_1: build runs on d95f2532d1 (hk/build.out, C_SCRIPTHANDLE_1.*.log). Then calltgt and stagecheck on built objects, finkit with $L/hk/README_draft.md, sha to B2.
- C_SCRIPTPRED_1 next (pred4/build.sh). README rule of C: a home that changes selection stands in the same line as the word pick-any; none = say so in one line.
- C_SCRIPTHANDLE_2: form found, FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (+ MAP_INDEX_DECL_ONLY). Trial research/slot0/h3 (33 rows equal, HANDLE2_LIST.tsv, calltgt 0 NEW). 00e55ce0 no longer writes the handle table (GATE2 OK; maybe VT_GONE). 00f0d630 clash with 00f0d470 is as at HEAD. Waits for C's word on row 00d647f0; also 00dfb320 00d1e3e0 00da9c70.
- Later, no rebuild: 00f08a30 00f08c30 00f08e90 have a second old Inline-budget comment.

## 2026-12-27 12:29 UTC (D1)
- Kit 3 C_SCRIPTSPAWN_1: BUILT at a1caccb669, sha a320ae5d86d3c288484dc19669f3b58fa1d0062e, pre-check PASS; sent to B2 for reading. Do not touch the kit folder.
- Kit 4 C_SCRIPTPRED_1: inputs in in/C_SCRIPTPRED_1 (harm/ = DIFFCOPY files, remake with pred4/harm4.py on the build tree), README by pred4/mkreadme.py. C agreed; pairs are at HEAD (31e8d179ee). Build order: after C_ANIMPHYS_1 and C_INPUTCON_1. Three rows keep HEAD's CScriptThing table; their forms with right names and tests in pred4/slot0later.
- Slot 0: research/SLOT0.md. Handle solved (take the _OUTOFLINE_DTOR line out; 0x00DC7490 proven; trial of 205 rows in research/slot0/h2). Movie and thing open. Proposal for a handle kit sent.
- tools/chain_hdr.sh now hands in PK_DEBT.tsv, harm/, TABLE_ADD.tsv; tools/st6fix.sh reads the tables as the gate does.

## 2026-12-27 11:51 UTC (D1)
- Kit 3 C_SCRIPTSPAWN_1: C agreed, MAY line of 00f344c0 on the list. Flag search on 00d16bb0 with every value (spawn3/allflags.out): none. Heads have one `Inline-budget` line. Checks repeated (spawn3/k). First build at e70c8c8fd9 stopped: chain_hdr.sh did not hand PK_DEBT.tsv to the builder; fixed in tools/chain_hdr.sh (--pk-debt, --harmless in/KIT/harm). Second build: `spawn3/build.sh`, output spawn3/build.out, C_SCRIPTSPAWN_1.chain.log. After it: calltgt on built objects, uc_count, finkit.sh KIT spawn3/README_draft.md (placeholder @CHECKS@ to fill first), sha to B2.
- Kit 4 C_SCRIPTPRED_1 (14 rows) drafted: in/C_SCRIPTPRED_1, pred4/ (src, mt = tests, mktests.py, mut_all.out = control of the tests, harm4.py = DIFFCOPY files, mkreadme.py, checks.sh -> pred4/k). Needs before the build: MAY line for 00ef5c00, claims, seven link order pairs 00ef7ab0:ROW entered at HEAD, B2's word. Left out: 00da4e30 00e386e0 (pred4/left) 00ef6f40 00ef6fe0 00ef7060 (pred4/v).
- Kit 2 accepted by C, in its gate. Later small kit: 00d907b0, 00d90b30 (nested Main names with private access, CScriptThing table).
- Next: kits 5, 6.

## Inputs, in/C_CTCTAB_4 (old state with 49 rows: d1/bak/in_49rows)
- 61 rows, 19 headers (11 changed, 8 new), 25 tests (d1/mktests.py, d1/mktests_n2.py). New rows: 004c7000 004c7820 004c8cf0 004cb750 004cb780 005d8c90 005d8d50 005d9f50 0071b800 0071ee30 0079dc90 007eddf0. All claimed for C.
- HAND.tsv, HOME_CHANGE.tsv (004c6fb0, 0071b800, 004cb750, 005d8c90; all on the MAY list), VT_GONE.tsv (2), DESCRIPTIVE.tsv (3 deletes), CATALOG_EDITS, ORACLE_EDITS, EDITS (empty, for the README tool), OPEN_CALLERS.tsv (007275c0), LABELS, MANIFEST_RELABEL.
- Changed after the first check: 0071e180 on engine/CCountedPointer.h, 00779ca0 on engine/CExperienceDef.h, 0079d110 and 0079d360 with size settings for copies.

## Measured on all 61 rows (d1/all4.sh KIT, one command; result d1/all_C_CTCTAB_4.out)
- vtpre 61 GATE2 OK; uckpre 0 new differing copies, 0 NONAME; left: 006a3950 in 0079d360 (as at HEAD).
- 85 tables, 1,639 slots right; 61 of 61 own functions equal; no strong function in two files; local_models 0 new.
- Tests: 61 PASS, 25 need the row's object, 36 are models. Twelve mistakes put in, every one found.
- newdef, premiss, testinc, clash: 0; slot0: two lines, no fault (OnAppearanceDraw, __purecall).
- Includers with the switches off: 153 rows, 0 differ (d1/eq_n.out; old tree d1/old62).

## Next
- Rebased: 81187dbf5f -> 62c3b91dd7, nothing to merge. Objects of the old head stand aside in nv/vtp_dccc8b, homeobj_dccc8b, phys/try/head_dccc8b.
- Build order (on B2's word): C_CTCTAB_4 first, then C_CTCPHYS_1, both in wt_cb3: `bash d1/line.sh C_CTCTAB_4 $L/readme_ctab4.md "TITLE of the README"`.
- Census checks: done on the trial objects (d1/census.py, d1/chk.sh = newdef (definers out of the census), premiss, testinc, clash, names; slot0.py): 0 clashes, 0 pairs, 0 outside tests, no other definer of 004c6fb0 and 0071b800. Again on the built objects.
- Build (nv/line4.sh), pre-check, KIT.step6.txt, README, coordinator.

# D1: C_CTCPHYS_1 (inputs complete: in/C_CTCPHYS_1, 30 rows; C_CTCPHYS_2 went into it. State with 22 rows: d1/bak/phys_22rows)
30 rows, 5 headers (CTCPhysicsBase, Standard, Controlled, Navigator changed, CTCPhysicsLight new), 26 tests (phys/mktests.py, phys2/mktests.py), all record files; OPEN_CALLERS empty. README draft: phys/README_draft.md. All rows and headers claimed for C.
- Measured on wt_gen 62c3b91dd7 (d1/all4.sh C_CTCPHYS_1, result d1/all_C_CTCPHYS_1.out): vtpre 30 OK; uckpre 0 new differing copies (3 NONAME lines: ~CTCPhysicsBase, whose name comes with this kit); 5 tables, 1,178 slots in 12 copies, 0 wrong; 30 own functions equal; 30 tests PASS (26 run the row's function), 30 mistakes put in and all found; local_models 0 new; 1,527 readers of the four changed headers with the same text; newdef, premiss, testinc, clash, slot0: 0; census: no other writer of the five tables, no other definer.
- Overlap by name only, stale lists in lanes/CB4/in: C_SIG_2 (008803e0 00880510 00880730), C_R2PLAIN_5 (006af790), C_R2PLAIN_4 (00726750).
- Build line, only on B2's word, right after C_CTCTAB_2: `bash d1/line.sh C_CTCPHYS_1 $L/phys/README_draft.md "class tables of the physics components CTCPhysicsBase, CTCPhysicsStandard, CTCPhysicsLight, CTCPhysicsControlled and CTCPhysicsNavigator"`; it moves wt_cb3 and wt_cb3_t to the newest head first. Then finkit.sh by hand.
