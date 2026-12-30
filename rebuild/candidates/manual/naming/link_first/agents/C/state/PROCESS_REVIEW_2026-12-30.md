# Is the kit process efficient? (read-only review, 30 Dec 2026, evidence up to 03:08 UTC)

Marks: **[M]** measured (log time or own read-only test), **[D]** derived from measured numbers or from reading the script, **[G]** guess.
S = /tmp/claude-0/s/912842151751/scratchpad. Lane 1 = lanes/CB1, lane 2 = lanes/CB2, machine 2 = B2. "A" = account A's landing queue.
Nothing was built, stopped, locked or changed for this review. Own files: this folder only.

## 0. Verdict

The single checks are sound and mostly fast; the path through them is not efficient. A kit that meets no stop needs about 1.6 h from the GO to the landing (C_NCURE_18's last run: 22:57 to 00:36 **[M]**),
but most recent kits took 2.5 to 11 h, because stops that need no build come one at a time and late, because kits wait for each other's headers and lanes, and because facts about unchanged bytes are proven 4 to 7 times.

## 1. The real pipeline

### Lane 1 (lanes/CB1/t)
| step | script | proves | seconds **[M]** where given |
|---|---|---|---|
| drafts | v12/F go.sh, alltests.sh, homes.py, usedcopies | bytes and targets of each draft, tests, copies | not in one log |
| class tables, 6b on drafts | pretrial, trial6.sh, trial6b.py | no class-table or strong-home clash | - |
| build | b3.sh, build_check.sh, respell_batch.py | names respelt, rows proven, reader comparison of the headers | C_ONE_01 build 2: 40 min, build 3: 47 min |
| checks | allchecks.sh, pre56.sh | kit tests, local models, **pre-check**, steps 4/4c/4d, 5, 6b, 6 | pre-check 88 to 361 |
| chain | chain.sh, afterpre.sh | **pre-check again**, stagecheck, hdreq reader proof, 7b, virtual names, **access letters** | |
| before the sha | final.sh, orphan.sh | **pre-check again**, then step 3d | |
| accept | exekit.sh, textdiff, coordinator's yes | built objects against Fable.exe; texts = the read texts | yes 0.5 to 2 min |
| gate | gatet.sh | **pre-check again**, then the full gate (which starts with the same steps) | 7 to 27 min |

### Lane 2 (lanes/CB2/tools)
chain.sh (all rows compiled, tests, copies, header proof on drafts, 6b reader sd7) -> queue -> go.sh (about 35 list checks, **ends at the first stop**, then the build with bk.sh: respell_batch, kit tests,
pre6.sh = pre-check, 3d, 5, 4c, 4d, 6b, 6, 7b with the gate's own tools) -> shaseq.sh (stagecheck = all rows compiled again) -> presha.sh -> exekit, textdiff, yes -> full gate -> store. A moved head: p6now.sh repeats pre6.

### Store, landing, follow-up (coordinator and A)
research/store.sh: stagecheck.sh (all rows compiled again), preship, claims, dry run of ship_c.sh, commit, push. A: ship_c.sh, then land_followon.sh runs the **whole land_check.sh again** on the landing head. Then landed.sh (sync, claims, census refill), 53 to 145 s as a rule, 424 to 778 s five times **[M]**.

### Machine 2
remake/r12-r15 (objects, tests, controls, 6b, tables, readers) -> build line -> pre2.sh (pre-check, 4, 6b, 7b, tests, 3d) -> close -> exekit; **exesrc compiles all rows here** -> yes -> full gate there -> store here (rows compiled again) -> A's gate.
Its own study (63 gates, 25 to 28 Dec, TIMES.md on its branch) **[M/fitted there]**: build line 294 s + 14 s per row; gate 93 s + 3.5 s per row; start of build to landing median 41 min; 37 of 61 kits had the build line started more than once; median 39 min of hand work between two finished kits of one builder.

### Gate cost
- 38 C kits landed 29 Dec 00:17 to 30 Dec 02:31: our own full gates 6.75 h in sum (mean 10.7 min), A's gates of the same kits 4.7 h (mean 7.4 min) **[M]** (ab.py).
- 86 gates of lanes 1 and 2 in the last 3.2 days: mean 475 s. 251 s of it (53 %) are steps that pre6/pre56 had already run on the same stage (0, 1, 2, 3, 3b, 3d, 4c, 4d, 5, 6, 6b, 7b, 8); 223 s are steps only the gate runs, of which 4b = 119 s and 4 = 57 s **[M]**.

## 2. Elapsed time of recent kits

"Computing" = the last clean pass from GO/build to landing. Rest = waiting or redone work. **[M]** times, **[D]** split.
| kit | span looked at | clean computing | the rest and its cause |
|---|---|---|---|
| C_NCURE_18 (lane 2, 66 rows) | 16:14 "ready but one list line" to 00:37 = 8.4 h | 1.65 h | 6.7 h: seven stops one after another (17:14 slot-0 name, 18:07 new spelling, 19:29 census gap during a landing, 19:40 lists withdrawn, 22:15 header path refused by the builder, 22:30 forbidden word in an old packed text, 22:52 two tracker lines) |
| C_NCURE_2 (lane 2, 85) | 00:12 to 02:31 = 2.3 h | 1.4 h | gate 1 (12.6 min) void because of headers joint with C_NTEXT_2; pre6 twice (copy list) |
| C_ONE_05 (lane 2, 57) | 00:12 to 03:08, not gated | about 1 h so far | chain stop 01:41; GO stopped by hand 01:53 (17 min for the other kit's gate); GO stops 02:21 (two names), 02:28 (stale trial objects), 02:45 (prekit); tracker stop after the build 03:03 (two EXPECTED_ADD lines) |
| C_NIPT2_1 (lane 2) | 13:57 to 17:00 on 29 Dec | 0.45 h build | built four times, 61 min of builds thrown away (class-table line, then a second table cause and a joining row) |
| C_ONE_01 (lane 1, 330) | 21:29 to 03:08, not gated | about 1.8 h [D] | build 1 stopped by another kit's census gap; build 3 repeated 47 min; waits for C_NCURE_8, C_NTEXT_8, C_NCURE_2 (joint headers); two access letters found after build 3; four stage shas in one hour, all checks started again 02:35 |
| C_ONE_03 (lane 1, 181) | 22:10 to 03:08, not gated | build 32 min | about 2 h behind C_ONE_01 in the lane; three cures after the reading (stale header, declarations in the wrong class, a namespace); rebuilt 02:46; the chain at 03:02 stops at one access letter |
| C_NR407_5 (lane 1, 39) | built 23:23, landed 01:58 = 2.6 h | 0.8 h | 1.75 h waiting for the lane |
| C_NTEXT_2 (B2, 94) | 12:01 to 01:48 | 1.1 h | accepted several times while rows joined and heads moved; joint header 00:44 |
| C_NTEXT_8 (B2, 119) | 12:51 to 00:10 = 11.3 h | about 2.2 h | waits for two landings; reader proof three times; build 1 stop (thin rows missing in a list); stop for two unused copies |
| C_WCURE_16 (B2, 78) | text ready 02:45, landed 00:22 | 0.85 h | order only: waited for other kits |
| C_NSOUND_2 (B2, 180) | 21:39 to about 03:05 (stored) | about 1.9 h | builds 1 and 2 stopped (empty stand-in header hid the new one, table of HEAD, unwind rows, five landed tests); first store stopped on three missing claims |
| C_NCURE_6 (B2, 78) | 20:12 to 02:36, sent back | - | 5 h wait, then gate stop at step 5: two copies that the kit changes and that still differ |

The yes itself is not the brake: it took 0.5 to 2 min in most cases **[M]**. Finding the question late is.

## 3. How often is the same fact proven? (per kit, unchanged bytes) [D from the scripts]

| fact | lane 1 | lane 2 | B2 kits | really redundant? |
|---|---|---|---|---|
| bytes and targets of the kit's rows | drafts, build, pre56 step 4, gate 4, store, A = 6, + exekit (reads) | chain, rk1, build, stagecheck, gate 4/4c/4d, store, A = 7, + exekit | the same + exesrc here | the store's compile is: the gate has compiled the same stage files |
| pre-check part (steps 0 to 3b, 8) | pre56, chain, orphan.sh, gatet, gate, A = 6 (+ "ahead") | pre6, gate, A, + after each moved head | 3 to 4 | the repeats in chain, orphan.sh and gatet are, when stage, head and lists are the same |
| 6b strong homes | 4 | 6 | 4 to 5 | draft reader + one after the build + A is enough |
| step 5 / used copies | 4 | 5 | 4 | as 6b |
| class tables, step 6 | 4 | 4 | 4 | as 6b |
| orphan check 3d | 3 | 3 | 3 | no big cost (cached) |
| reader comparison 4b | 5 | 5 | 4 to 5 | same result when old and new headers and all files read are the same |
| tests | 4 to 5 | 4 | 4 | cheap |
| text comparison | agent and coordinator | the same | the same | **no**: it compares with what a person read |

What the repeats have caught (so they are not all useless):
- gate step 4b: C_FILLINSERT_1 and C_WHDR_ENG (28 Dec), C_ACTION_10; since then lane 2 proves the readers on the drafts first (hdreqd in chain.sh).
- gate step 4: C_WEATHER_1 (28 Dec, stage older than the head). Step 5: C_NCURE_6, although the pre-check had printed it: a yes had been given against the rule.
- step 4w: C_ONEFILE_2 (not in the pre-check). 3d: C_R3PLAIN_1. 7d: C_AISTATE_4.
- pre6: at least C_NIPT2_1, C_NCURE_2, C_NCURE_18, C_ONE_05 in two days. **Since 28 Dec 20:12 the full gate of lane 2 has stopped nothing in about 22 runs, pre6 has stopped at least four times.** So pre6 (right after the build) is the useful place; the late full gate mostly repeats it.
- A's gate: 0 stops in our 38 kits, 0 in B2's 61. It must stay all the same: it is the only check on the real landing head, with the other accounts' work in it.

## 4. Stops of the last three days and the earliest cheap place

| stop | seen at | could be seen at |
|---|---|---|
| two-names line, prekit lines, slot-0 name, new spelling, home change, new names (17 of 36 lane 2 GOs, 28 Dec 22:25 to 30 Dec 02:50) **[M]** | go.sh, one at a time | right after the chain, all at once: the list checks without the two long ones take under 2 min together (C_NCURE_18's last GO) **[M]** |
| tracker lines missing in EXPECTED_ADD (C_NCURE_18 22:52, C_ONE_05 03:03) | pre6, after the build | the "ahead" pre-check (lanes/ahead/two.sh), if repeated after each landing: C_ONE_05's run of 01:43 does not contain 00b92450 and 013b8388 |
| stale trial objects (C_ONE_05 02:28) | go.sh | when the input is laid: same text = keep the time stamp or compare by sha1 |
| forbidden word, header path the builder refuses (C_NCURE_18 22:15, 22:30; C_NCURE_8) | build | text search on the drafts, dry mktab.sh |
| access letters (C_ONE_01 two, C_ONE_03 one) | lane 1's chain.sh line 13, after the build | on the draft objects, as lane 2's chain does (C_ONE_05's letter cost 1 min of cure there) |
| stale copied header (C_ONE_03), joint headers (C_ONE_01, C_NCURE_2) | review or gate | at every landing: compare the kit's header base with the new head |
| census gap (C_NCURE_18, C_NR407_2, C_ONE_01, three gates) | GO or gate stop | wait for the refill of landed.sh instead of stopping |
| 6b/step 5 copy lines (C_NCURE_2, C_NTEXT_8, C_NCURE_6) | pre6 or gate | draft readers; a yes must be tested against the rule by script, not by reading |
| claims (C_NSOUND_2) | store, after the gate | when the kit is laid; takes seconds |
| assert line numbers in 520 readers (C_WHDR_ENG) | gate 4b, 1,564 s | reader proof on the drafts (now in place) |

The lane 2 tool for this exists (swarm/kitwork/ahead/ahead.sh, ahead2.sh). It was not run for C_ONE_05: there is no AH_C_ONE_05 output, and two of its GO stops (two names, prekit) are checks that ahead.sh runs. **[M]**
Counter-check: it WAS run for C_NCURE_18 at 19:07 and 20:25 (no stop in the second output), and that kit still stopped three times: header path, forbidden word and tracker lines are not in it. C_NIPT2_1 was run at 14:06 and stopped at prekit at 15:06 all the same, after its list had changed. So the pass must be widened, and repeated after each change of head, table or list.

## 5. Size, order, structure

- **Size.** Cost per row is nearly flat; the fixed part is about 10 min per kit over both gates (B2's fit). 100 to 180 rows is right. 330 rows (C_ONE_01) is too many: every cure and every moved head repeats the checks for all 330, and nothing of its 261 addresses lands before the last one is right.
- **Order.** By B2's fit a kit of 57 rows costs about 23 min of build and gate, one of 170 rows about 56 min **[D]**. C_ONE_05 closes 34 addresses (1.5 per minute), C_ONE_02, 04, 09, 08, 07, 10, 11 close 140 to 187 each (about 3 per minute; swarm/names1/KITS.tsv). By the owner's goal the big closers go first; 05, 17, 15, 13, 12 later.
- **Joint headers.** CTCInventoryAbilities.h, CQuestManager.h, CTCHeroOnlineScoreboard.h and CSubtitleRenderer.h each stand in two to four open kits and chain them.
- **Two gates side by side.** No gain here: 03:04 load 8.4 on 4 CPUs **[M]**; C_NTEXT_8's store compile took 717 s beside other work against 57 to 330 s for most others **[M]**.
- **One gate for several kits.** Saves about 1.5 min of fixed gate time per joined kit **[D]**, but one fault returns all of them. Not worth it.
- **A's queue** worked 4.7 h of 26.5 h **[M]**: it is not the bottleneck.

### Own measurement: step 3b
Step 3b (land_check.sh line 297) searches the whole source tree once per old name: 261 s of C_ONE_01's 361 s pre-check, 0.85 s per name. The same question asked with one search for all names together, then each name in memory over the files found:
307 names, 284 patterns, 10,738 files, **20 s + 7 s for the name decoding**; the file lists were the same as the old way's for all 25 + 30 names compared (union3b.py, union3b_fast.py here). **[M]** The full list of 284 was not compared.

## 6. Proposals

Kits left: about 31 name kits (17 C_ONE, 14 others) + about 15 clean-up kits = 46; the extra groups are not counted. "h" = lane time saved over those kits; three to four lanes work side by side, so the elapsed gain is about a third. Building times are my guess and are mostly test runs.

### Do now: no check gets weaker, ours alone
| # | change | gain | time to build | risk | test with a planted error |
|---|---|---|---|---|---|
| 1 | **One dry pass that never stops early**, right after the chain and again after each landing: ahead.sh + ahead2.sh + two.sh, widened by dry mktab, forbidden words, claims, header base, access letters. All questions go to the coordinator in one message. go.sh collects its stops too and ends with one list | about half the kits stop at least once; a stop series costs 0.5 to 1 h, up to 6.7 h: 10 to 15 h [G from 5 kits] | 30 to 40 min | none: go.sh, pre6 and gate stay | take C_ONE_05's input of 02:10 and C_NCURE_18's of 17:00: all their stops must appear in one run; then one wrong access letter and one missing claim |
| 2 | **Lane 1: access letters and class tables on the drafts**, before the build | one rebuilt stage per hit, 0.3 to 1 h; 2 of the last 2 C_ONE kits | 10 min | none | change one letter in a draft |
| 3 | **Lane 1: a passed pre-check is not repeated** in chain.sh, orphan.sh and gatet.sh if the key is the same: sha of all stage files and kit lists, head commit, sha of the gate tools. The result cannot differ, because the step reads nothing else (lane lists outside the kit must be in the key). Void: new head, any changed stage file, list or tool | 3 x 1.5 to 6 min per kit, 1 to 2 h | 20 min | low | change one byte of a header after the pass: the key must miss |
| 4 | **Store: no second compile** if the sha is the one that the full gate passed (gate step 4 compiled the same files) and exekit is rc 0. Void: any stage change after the gate, a kit of B2 whose rows were not compiled here for this sha (exesrc) | median 3.3 min, up to 22 min per kit: 2.5 h | 15 min | low; A's gate compiles again | change one stage file after the gate: the store must compile and stop |
| 5 | **Census gap = wait, not stop** (cenfull.sh waits for landed.sh's refill, 15 min at most) | 10 to 40 min per hit, six hits in three days: 2 h | 10 min | none | remove one record: it must fill or stop at the end |
| 6 | **Order by addresses closed**; no new kit over 200 rows; split C_ONE_01 only if it stops again | names earlier, not fewer hours | none | none | - |
| 7 | **One stage sha per round of cures**: collect the cures of a reading, then checks once | C_ONE_01: 4 shas in 1 h; 0.5 h per big kit | rule only | none | - |

### Needs a decision
| # | change | gain | who | risk |
|---|---|---|---|---|
| 8 | **One full gate per kit instead of two.** The owner decided this on 21 Dec for A's lanes (EXTRA_RULES.md, "the full landing gate runs once per kit"); that text leaves account B its own full gate, and C has followed B. A's ship.sh accepts such kits (ONE_GATE, line 8 and 73); ship_c.sh asks for GATES_PASS. Keep pre6/pre56 and add to it steps 4 and 4b, the only late steps that stopped real faults of ours in the last three days, and 4w | mean 5 min per kit, more for large ones: 4 to 6 h + the lock waits (13 and 17 min seen) | owner and A | a fault in the steps that only the gate has (0b, 0e, 7, 7c, 7d) is found at A and sets the kit aside. The 0 of 99 stops at A say little here, because all 99 had passed a full gate first; lane 2's own history says how rare it is (see section 8) |
| 8b | If 8 is refused: **run the full gate in the place of pre6/pre56**, directly after the build, and only repeat it if the stage changes. Same tools, same place | 4 min per kit, up to 14: 3 h | coordinator (KITWORK point 7) | a text change after the reading costs a gate instead of a pre6 |
| 9 | **Step 3b with one search** (section 5) | C_ONE_01: 4 min in each of about 8 runs; a 100-name kit about 1 min in each: 2 to 3 h | A owns land_check.sh | low; compare all names of three kits old way and new, plant one old name in a landed test |
| 10 | **Standing yes for proven patterns, checked by script**, as B2 has with its answers (a) to (f): EXPECTED_ADD lines whose measured move ends in agree_pdb or agree_std; a two-names line whose only binder is the row itself; a prekit line whose caller reaches the home's address in Fable.exe; a DIFFCOPY line unchanged against HEAD. **Not** for copies the kit changes (C_NCURE_6) and not for new unused copies | 5 to 15 min per kit and fewer broken runs: 4 to 6 h, partly the same hours as 1 | coordinator | medium: each pattern needs a wrong letter, a wrong address and a wrong caller that stop |
| 11 | **Joint headers first**: the declarations that several open kits add to one header land once, as a small header kit | 0.5 to 1.5 h per chained kit, 4 to 6 kits: 3 to 5 h [G] | coordinator; ask A whether declarations may land before their users | low: 4b reads all includers once |
| 12 | **Store of results by content** for compiles and reader comparisons. Key = preprocessed text, flags, toolset, source path (?A0x names and assert texts depend on it), table lines; as orphan_check.py and ppcache.py do. For 4b: sha1 of every file read, old and new | after 3, 4 and 8 only about 3 to 5 min per kit: 3 h | ours for our tools, A for the gate | medium: a shared store gave false "stale" records on 30 Dec; 3.7 GB disk free. **Later or not at all**; A's gate must never read it |

A lighter path for kits that only change names: not advised. Names decide relocation targets, 6b and tests; C_NCURE_6 and C_FILLINSERT_1 were such cases. Items 3, 4, 8 and 9 give most of the gain without a second path.
Items 1, 2, 5, 10 overlap, so the sums must not be added. All together I expect 20 to 30 h of lane time, 7 to 10 h elapsed **[G]**.

## 7. Efficient already, keep
- The gate itself: three jobs, caches for objects of the orphan check and preprocessing; A's gate as the last word on the landing head.
- Reader proof, 6b reader and class tables on drafts before the build (since 28/29 Dec): no gate stop in lane 2 since.
- exekit on the built objects; the coordinator's reading and the text comparison; preparing the next kit while one builds; the "ahead" tree; B2's standing answers; stored to queued in 2 to 5 min.
- No longer laying all waiting kits again on every new head (cost about 10 h of one agent on 29 Dec).

## 8. Attempts to refute the main findings
- "Late stops are the largest waste": seen in lane 1 (C_ONE_01, C_NR402_3), lane 2 (five kits) and B2 (C_NSOUND_2, C_NTEXT_8, C_NCURE_6). Against it: C_WCURE_16, C_NR407_5 and C_NCURE_2 lost their time by waiting, not by stops. So stops are the largest cause in about two thirds of the kits, not in all.
- "Our own full gate is a repeat": not quite. In the whole record of lane 2 (lanes/CB2/gates.out, 142 runs, 126 passed) 11 runs ended with a stop of a check: 4b three times, 4 once, HOME_CHANGE.tsv (7d) once, the size limit of run files (10) once, the other five in steps that pre6 runs too **[M]**. Therefore 8 keeps steps 4 and 4b at home; then about 2 of 142 runs would have stopped first at A.
- "The store's compile is a repeat": true after a gate on the same sha here; not for B2 kits without exesrc on that sha.
- "Speeding up checks matters most": no. For C_NCURE_18 all repeats together are under 0.6 h of 8.4 h.

## 9. Not determined
- CPU time per step: the logs hold only wall time, and most runs shared the machine.
- How much of the gaps between steps is an agent thinking, reading or waiting; reading time per row by the coordinator.
- Lane 1 gate and pre-check stops whose logs were overwritten; GO stops before 28 Dec 22:25.
- How many remaining kits will stop (17 of 36 GOs is one lane, 28 hours).
- Whether A accepts items 8, 9 and 11; whether steps 0b, 0e, 7, 7c, 7d would have stopped a kit that our gate had not seen (every kit had passed ours).
- Final times of C_ONE_01, C_ONE_03, C_ONE_05 and the landing of C_NSOUND_2.
