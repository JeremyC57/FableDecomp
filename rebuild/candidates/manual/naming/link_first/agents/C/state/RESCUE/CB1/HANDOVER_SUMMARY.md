# Handover of builder CB1 (account C), 2026-12-27 07:30 UTC

For a reader who knows nothing of the chat. Work is paused by order of main (relaying the owner): no new build, pre-check or gate was started. Nothing of this lane is running.

S=/tmp/claude-0/s/912842151751/scratchpad, L=$S/lanes/CB1. All paths below are absolute with these two.
The long old handover (method notes, tool list, traps, VC7.1 facts, file formats) is $L/HANDOVER_OLD_2026-12-26.md. Grep it for a tool or file name; its lines 214-216 are the steps per kit, 238-275 the traps. Its lists of orders and states are out of date.

## 1. What to read first

1. $S/lanes/HANDOVER_RULES.md, $S/lanes/BUILDER_BRIEF.md, $S/lanes/BUILDER_BRIEF_2.md, $S/lanes/TABLES_BRIEF.md, $S/lanes/FAMILY_KITS.md: the rules for builders.
2. This file. 3. $L/NOTES_LATER.md. 4. $L/NOTE_FROM_MAIN.md (looked at before each build). 5. The end of $L/STATE.md.

Rules that main gave for this lane, in main's words:
- "You never commit, push, fetch, land, or touch /home/user/FableDecomp, wt_coord, wt_census, wt_research or the other builder's folders. The local-commit exceptions in the brief hold." (wt_coord is read only.)
- "Each kit: build, pre-check, README, stage sha to main; main reads it; the gate starts only after main's yes. One gate per builder at a time."
- "4 processors: at most two builds, one longer trial and two gates on the whole machine; wait above load 16."
- "Stop only processes of your own lane, by their id; never pkill, never `wineserver -k`."
- "a check that stops is never made weaker by a builder; if you think a stop is harmless, send me the line and I decide."
- "A log is only ever written by the tool that made it."
- "If a command is declined: do not run it again, do not get the same thing done another way, tell main, and go on with other work."
- Delete only your own build folders, "with the full path and the `:?` guards, one command for looking and one for deleting".
- Stray files /hand_new.tsv, $L/k/newhdr.txt, $L/k/all.lst.patch, $L/k/hand_new.tsv/, $L/k/kitfiles/: their removal was refused by the safety check, and main said "leave them".

Order of the kits (main): C_SHOTTAB_1, C_HEROCOMBAT_1, C_CTCLIST_1, then section 6.

## 2. State in one table

| kit | rows | state |
|---|---|---|
| C_BANK_CLASS_2 | 521 | finished: KIT_C_BANK_CLASS_2_GATES_PASS on 539c061581, stage sha eb53d2ab147955e969f3ae3e6894bde80d63ff88, reported to main. Main stores it. 550 objects compared on the gate tree: 315 equal, 235 equal with two compiler marks left out, 0 different |
| C_SHOTTAB_1 | 100 | drafts complete and checked, NOT built (build stopped twice for C_BANK_CLASS_2) |
| C_HEROCOMBAT_1 | 54 (51 edited, 2 new, 1 joins) | drafts complete, NOT built; the trial (pretrial.sh) was never run |
| C_CTCLIST_1 | 37 (34 edited, 1 new, 2 join) | drafts complete, trial run, NOT built; one open code question (section 5) |

All three patches apply on FullDecomp-C 85f3b13744 (git apply --check). FullDecomp-C moves; repeat the checks of section 3 on the newest head.

## 3. Commands, the same for each kit (K = kit name)

Every shell starts with (sets S, W, L, KITS, FABLE_EXE and goes to W):

    source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; export S L W

Trees: W=$S/wt_cb1 is the build tree (clean now, no local commit). $S/wt_cb4_t is the gate tree (clean now). Python tools of the lane: PYTHONPATH=$L/t; while a build runs in W set W=$S/wt_coord for them.
Inputs of a kit: $L/k/K.patch, $L/k/K.spec.tsv, $L/k/K.README.md (draft with @@NAME@@ marks), $L/k/K/ (HAND.tsv, KIT.tsv, DESCRIPTIVE.tsv, newhdr.txt, kitfiles/ ...), row list $L/pm/pt_K.lst.

**a. Before the build**

    python3 $L/t/nocache.py $L/pm/pt_K.lst          # want "no cache: 0"; else run_cen.sh LIST 2 in $S/research, cwd wt_coord
    python3 $L/t/linecount.py K; python3 $L/t/dircheck.py K
    bash $L/t/ktree.sh K                            # tree $L/v12/kt/K and head export $L/v12/kt/head_<sha>; no PATCH_FAILED
    python3 $L/t/flagline.py K $L/v12/kt/K          # 0
    python3 $L/t/descwas.py K $L/v12/kt/head_<sha>/rebuild/oracles/descriptive_names.tsv   # 0
    python3 $L/t/selfwas.py K                       # 0 0 0
    bash $L/t/kttests.sh K; python3 $L/t/passpat.py K $L/v12/ktt/K; python3 $L/t/testkind.py K $L/v12/kt/head_<sha> $L/v12/ktt/K
    bash $L/t/hdrpre_kit.sh K $L/pm/pt_K.lst        # last lines must say "outside 0"
    (cd $S/research; for t in onegain speccls slotnote firstname dupname descpdb; do python3 $L/t/$t.py K; done)   # all 0
    PYTHONPATH=$L/t python3 $L/t/claims.py $(cat $L/pm/pt_K.lst)    # every row 'C' claimed
    git -C $S/wt_coord show origin/FullDecomp-C:tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py > $L/pm/home_change_head.py
    python3 $S/research/maylist.py $L/pm/home_change_head.py ADDR...   # addresses of the kit's HOME_CHANGE.tsv; "missing 0"
    bash $L/t/pretrial.sh K $L/pm/pt_K.lst > $L/pm/pretrial_K.out 2>&1   # ends "PRETRIAL END K"; read clash, tables, ACCESS, STRONGDEF ($L/t6b_K/STRONGDEF.txt), and $L/K.usedcopies.trial.log

Do not run ktree.sh for one kit while pretrial.sh runs for another: it replaces the head export that the trial reads.

**b. Build with tests, checks and pre-check** (W must be free)

    cd $L; (setsid nohup bash $L/pm/b3.sh K > $L/pm/b3_K.out 2>&1 &)

b3.sh cleans W, makes local header and flag commits that are never pushed, builds and drops them. Progress: $L/mk_K.log, $L/bc_K.log (CHECKED or BUILD_FAILED), $L/ac_K.log. The chain with the pre-check: $L/pm/chain_K.out, ends "CHAIN END K" and "B1END"; "PRE STO..." means the pre-check stopped, see $L/K.precheck.log. If only the steps after the pre-check are missing: bash $L/t/chain_rest.sh K. The built kit is $KITS/K (rows.txt, stage/, logs/).

**c. README and sha**

    python3 $L/t/fillauto.py K; cp $L/k/K.README.md $KITS/K/README.md
    bash $L/t/final.sh K > $L/pm/final_K.out 2>&1   # READY
    bash $L/t/sigcheck.sh K; bash $L/t/shaonly.sh K </dev/null

Fill every mark @@...@@ that is left by hand from the logs. Then send main the sha and wait for the yes.

**d. Full gate** (after main's yes; check out origin/FullDecomp-C in wt_cb4_t first, tree clean)

    (setsid nohup flock $S/lanes/CB4/G.lock bash $L/t/gatet.sh K $S/wt_cb4_t > $L/pm/gate_K.out 2>&1 &)

Ends "FULL END"; log $L/K.land_check.log, last line KIT_K_GATES_PASS. Afterwards: bash $L/t/passed.sh K $S/wt_cb4_t; python3 $S/research/selreadme.py $KITS/K; shaonly.sh again; send main the verdict line.

## 4. C_SHOTTAB_1: the CTCShotDefinition classes of NThingShot, 14 class tables

- Rows (100): $L/pm/pt_C_SHOTTAB_1.lst. All claimed for C.
- Headers changed (11), under rebuild/include: engine/CTCNymph.h, engine/CThingObject.h, engine/NThingShot_CTCShotDefinition{Base,DragonFireball,DrainLife,MultiArrow,NymphFun,ProjectilePredictive,SpreadShotProjectile,ThrowPredictive}.h, stlport/fable_algorithm.h. New (3): engine/NThingShot_CTCShotDefinition{FireballSpell,ForcePushBall,TearInGround}.h.
- Drafts: $L/v12/sh (src, inc, test). Patch copies: $L/pm/C_SHOTTAB_1.patch.keep, $S/research/shottab_saved/.
- Done today on 5a0c553897: header comparison 1,081 rows, 0 outside; flagline, descwas, selfwas, nocache 0. Trial of 03:21 (older head): all 100 drafts equal Fable.exe. The patch holds all 100 drafts, 14 headers, 12 tests.
- What each row still needs: nothing in the code is known to be open for any of the 100. Missing are the build, the pre-check and the numbers in the README.
- README duties (main): name engine/CTCNymph.h; the unused differing copy of CThing::HasTC with DIFFCOPY_OK.txt and the sentence that nothing in the object calls it; 0x007BDE31 "as at HEAD"; 0x007BF2B0 with the reason and whether its copy is used; 0x004DF88A is not a row, "one PDB". The draft has these; check them against the built objects. The five rows left out belong in Open work.
- If the hashes in $L/k/C_SHOTTAB_1/harm do not fit after the build: rerun $L/v12/sh/harm.py OBJDIR with W=$S/wt_coord. Do NOT rerun gen.py to gen5.py there.
- Open with main or A: nothing known.

## 5. The two next kits

### C_HEROCOMBAT_1: hero stats and combat abilities, 11 class tables
- Rows: $L/pm/pt_C_HEROCOMBAT_1.lst (51 edited and 0x00458B81, which joins because it includes the file of 0x00458AA7) and two new rows 0x00453687, 0x004536A4, added after the build by $L/k/C_HEROCOMBAT_1/after_finish.sh (newrow.py).
- Headers changed (5): engine/CCombatAbilityBlockDefBase.h, engine/CCombatAbilityBlockingData.h, engine/CHeroCombatDef.h, engine/CMeleeCombatAbilityDef.h, stlport/fable_containers.h. New (2): engine/CMeleeCombatKnockdownEffects.h, engine/CPlayerInventoryDef.h.
- Drafts: $L/v12/hs. README draft written.
- Done: every draft equals Fable.exe one by one. Header comparison repeated today on 539c061581 or later: 33,661 rows, 0 outside (takes about 25 minutes). All HOME_CHANGE lines are granted, also 0x00739760 (main).
- Not done: flagline, descwas, selfwas, the test checks and the name checks on the present head; pretrial.sh was never run for this kit, so clashes and used copies are UNVERIFIED.
- **To ask main:** claims.py shows 0x00458B81 as free. It needs a claim before the build. If the builder leaves it out, it goes into $L/k/C_HEROCOMBAT_1/model.tsv.
- stlport/fable_containers.h is also in the waiting kit C_COPYHOMES_1 (other places of the file); the README says so.
- "On the header comparison: if the text of an includer outside the kit changes, tell me before the build." (main)

### C_CTCLIST_1: components that own a list of things
- Rows: $L/pm/pt_C_CTCLIST_1.lst (34 edited; 0x004E141B and 0x004E183A join) and the new row 0x004E1B46, added by $L/k/C_CTCLIST_1/after_finish.sh. All claimed.
- Headers changed (5): engine/CTCCarrying.h, CTCParticleAttachmentTracker.h, CTCTargetingPlayer.h, CTCTargetingSpirit.h, CTCThingOwner.h. No new header.
- Drafts: $L/v12/ct. README draft written. bash $L/v12/ct/runt.sh ADDR runs a new test; ROWOBJ=$L/v12/ct/obj/004e3401.obj is needed for 0x004E3401, whose test links the row's object.
- HOME_CHANGE.tsv has five lines, all on the MAY list at the head: 004d7a76 004e2763 004e3ee1 004e74f8 0075fc40.
- 0x004D7A76 is thin on the file of 0x004E2250 now. Reason: with its right name the strong form clashed with three pick-any copies; its home and its caller stand in tc_register.obj, UpdateTargetList 0x00804020 with two expansions in tc_targeting_player.obj, in both PDBs' lists (ghidra_out/egor_obj_functions.tsv, fablewin_obj_functions.tsv).
- Done: all drafts equal Fable.exe; all changed tests pass; header comparison 296 rows, 0 outside; name checks 0; trial: 0 clashes, 17 class tables, none wrong. In the last trial run one part of the slot 0 check lost its head export (my own ktree.sh ran beside it), so repeat pretrial.sh.
- **Open in the code:** the objects of 004defa7, 004e141b, 004e1437, 004e2250 and 004e37a3 now hold a USED copy of the deleting destructor of CIntelligentPointer<CThing> (home 0x004A9710) in the size form, 28 bytes for 30: `pop ecx` for `add esp, 4`. At HEAD only 0x004D7A76 had it. Lists: $L/C_CTCLIST_1.usedcopies.trial.log; for HEAD run usedcopies.py on $L/pm/uch. Idea, not tried: class template members take the optimize state of the end of the file, so set the state back with `#pragma optimize("", on)` as the last line, and check that the row and the deleting destructors 0x004E37A3 etc. stay equal. If no cure works, the README must name it. It stands in $L/UNCURED_COPIES.tsv.
- The mark @@COPYUSE@@ in the README needs one sentence: are the copies in 0x008039A0 used? Not looked up yet.
- 0x004E2763's HEAD test and three others kept HEAD's model; the README lists every changed test.

## 6. Planned after these

- Rows of C_R1CTOR_1: $L/claims_libpk/C_R1CTOR_1.rows (004d33b0 and 004d50a0 are done; 00c45070 is not part). Put each into the family kit that opens its class or header; the rest becomes one small kit.
- Missing rows: 0x00535890, 0x00C15180, 0x00C15680, 0x00C158C0, 0x00C2CDA0; without a row: 0x00C09880 0x00C09AC0 0x00C14760 0x00C45050 0x00C45060 0x00C098E0 0x00C09E20 0x00C0A510 0x00C16610 0x00C1E250; and 0x004E407D (~CArray), 0x004E4D7E (~CVectorMap): basis is the order in c_register.obj, see NOTES_LATER.md.
- Open tables without a draft: $L/OPEN_TABLES_NO_DRAFT.tsv (383 lines); names for later: $S/research/NAMES_LATER.txt. CB2 has C_AISTATE_*, inventory screens, opinions, particle components, statics, GUI definitions. Main: "Send me rows and headers of each before the build, for the claims."
- Small things: comment in 0x00C2A640; names CVtable_012b4150, CVtable_012b465c, 0x00C45030; wrong comment in engine/CCreatureDef.h line 87.

## 7. Traps met lately

- Stopping a build while drive2w.sh ran emptied C_SHOTTAB_1.patch once. The tool now writes a new file first; still compare the patch with its copy after a stop.
- mkkit.sh KIT FOLDER writes the inputs in $L/k anew: save HOME_CHANGE.tsv of kitfiles/ first and copy it back (done for C_CTCLIST_1). Do not run it for the other two kits.
- A result file of an earlier run looks like a finished run: check its time or the process id.
- A missing include or a `#error` makes the compiler hang under Wine: use timeout.
- A subagent of this lane must not end its turn before its last report; commands go to the background when a message arrives, their result comes later.

## 8. Folders that may go once C_BANK_CLASS_2 has landed

$L/v12/kb2, $L/out, $L/run_C_BANK_CLASS_2, $L/run_pre_C_BANK_CLASS_2, $L/s56_C_BANK_CLASS_2 (about 0.5 GB). The kit itself, $KITS/C_BANK_CLASS_2, stays until main says otherwise. Disk: 5.3 GB free.
