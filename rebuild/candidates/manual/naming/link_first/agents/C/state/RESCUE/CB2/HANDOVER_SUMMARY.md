# Handover of builder CB2 (account C), 27 December 2026, 07:08 UTC

For a reader who knows nothing of the chat. S=/tmp/claude-0/s/912842151751/scratchpad, L=$S/lanes/CB2. Things marked **UNVERIFIED** were not run or not looked at.
The owner ordered a pause: no build or gate runs after C_OPINIONVEC_1. Go on only when main says so.

## 1. Rules first
Read $S/lanes/HANDOVER_RULES.md, $S/lanes/BUILDER_BRIEF.md, $S/lanes/BUILDER_BRIEF_2.md, $S/lanes/FAMILY_KITS.md (all binding). The ones broken most easily:
- Report to "main" with SendMessage. Only main commits, pushes, lands and FETCHES. No `git fetch` in any command (I did it once, 27 Dec 06:41, and reported it). A newer head: ask main. `git -C $S/wt_cb2_h checkout -q --detach origin/FullDecomp-C` only uses what is already there and is fine.
- Order per kit: claims by main, build, pre-check, README, stage sha to main, main's yes, gate, verdict line to main. One gate of this builder at a time, load below 16.
- A check that stops is never weakened, logs are written only by their tool, no gate tool is edited, nobody writes PRE6 / REFOK lines by hand. rebuild/oracles/size_stretch.tsv, the MAY list (home_change.py) and vtgate2.py are A's.
- New kind of exception, MAY line, VT_ACCEPT, DIFFCOPY_OK, PK_DEBT: ask main first with the address and the proof.
- $S/orphan_cache and $S/census/cache are read-only. Stop only processes you started, by id.
- $S/wt_coord is main's tree: read only. Builder trees: wt_cb2 (build), wt_cb2_g (gate), wt_cb2_h (trials).

## 2. Files and tools
- Kit drafts: `$L/r/KIT/`: in.txt and all.txt (row list, must be equal), e/ROW.cpp (new row text), inc/engine/*.h (new header text), et/ROW.cpp and patches/ROW.test.patch (new tests), HAND0.tsv (row, old name, new name, address), new_names.tsv, rd.py (README text), mkreadme.py. Side files of the kit: `$L/extra/KIT/`.
- Built kit: `$S/codex_review/kits/KIT`; hash list: `$L/stages/`; claims lists: `$L/claims/`; saved small logs: `$L/keep/KIT/`.
- Backup in the repository (made by main): rebuild/candidates/manual/naming/link_first/agents/C/state/RESCUE/CB2/. Compare it with this folder before using it: files changed after about 07:05 may be older there.
- State: `$L/STATE.md` (one line per step), `$L/NOTES_LATER.md` (things for later kits), `$L/HANDOVER_MESSAGES.txt` (messages of main up to 26 Dec), `$L/HANDOVER_OLD.md` (the long older handover: compiler facts, recipes per class family, older rulings; search it with grep).
- Exe: `export S L FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"`. Tree environment: `. $L/e_g.sh` (it overwrites S, L and the folder: set S and L again).

### Before every build
1. `git -C $S/wt_cb2_h checkout -q --detach origin/FullDecomp-C`
2. `python3 $L/tmp/headlost_h.py KIT` (header lines of the head that the draft would lose), `bash $L/tools/rehd.sh KIT` (makes the patches), `bash $L/tools/draftbase.sh KIT` (unedited rows show as "fail" with an empty patch: no meaning), `python3 $L/tools/joinrows.py KIT` (0 wanted)
3. `bash $L/tools/hdreqd.sh KIT`, then `grep HDREQ $L/r/KIT/hdreqd.txt`: "outside" must be 0
4. `bash $L/r/trn.sh KIT tall $(cat $L/r/KIT/in.txt)`: rows must be EQUAL. A thin row (only comments and one include) shows DIFF here; compare it in the parent's object: `python3 $L/r/thinp.py KIT ROW` gives the parent, `python3 $L/tools/eqretail.py $L/r/KIT/e/PARENT.obj ROW 'REGEX of the name'` must say EQ
5. `bash $L/r/vt6.sh KIT` (result r/KIT/vt6.txt), `python3 $L/tools/allslots.py KIT`
6. `KT_RAW=1 TT=wt_cb2_h bash $L/tools/ktest.sh KIT` (r/KIT/ktest.out). Look at the time of ktest.out: if the patch does not apply, the old file stays. Without KT_RAW an old patch.final is used.

### Build, pre-check, sha, gate
- The build queue runner `$L/q.sh` is stopped with this handover. Start: `(nohup setsid bash $L/q.sh >/dev/null 2>&1 &)`. Queue a build: `( flock 9; echo "GO KIT $S/r2/R3" >> $L/queue.txt ) 9>$L/queue.lock`. It runs go.sh (checks before the build), then the build and the pre-check. Results: `$L/r/KIT/go.out` ("GO done" or "GO STOP reason"), `$L/bk_KIT.out` ("PRE6 OK" or "PRE6 STOP").
- After PRE6 OK: `(nohup setsid bash $L/tools/shaseq.sh KIT NROWS >/dev/null 2>&1 &)`; read `$L/r/KIT/shaseq.out` and the README; `bash $L/tools/rdme.sh KIT` after a change of rd.py; send the sha to main.
- Pre-check again on wt_coord's head: `bash $L/tools/p6now.sh KIT`. Compare a built kit with the head: `bash $L/tools/headcmp.sh KIT`.
- Gate after main's yes: `(nohup setsid bash $L/gate.sh KIT >> $L/gates.out 2>&1 &)`; end line "PASSED KIT head". Then `bash $L/tools/gated.sh KIT` and `S=$S python3 $S/research/selreadme.py $S/codex_review/kits/KIT`; send the last line of logs/land_check.log.

### Tools changed on 27 December
- outclash.py: a class table and a weak alias (`??_E` to `??_G`) now count as use of a copy. Before, it called such copies "not used".
- finu.sh / finu_ok.py: README steps for a kit whose ONLY pre-check stop is step 6b with exactly the copies of DIFFCOPY_OK.txt. The README says "stopped at step 6b"; no OK line is written.
- refs.py REGEX OBJ..: who refers to a symbol. vftcand.py: class tables per type name in Fable.exe. selchange.py also asks for TO_STRONG.tsv (needed when a pick-any function becomes strong; the gate stops without it, the pre-check does not look).

## 3. Kits

### C_OPINIONVEC_1 (7 rows, 2 headers), last kit before the pause
Rows: 00456ffe 00471f60 0047200d 00472033 00479574 006c5d70 006c9c30. Headers: engine/COpinionDeedReactionDef.h, engine/COpinionSourceDef.h.
- **Full gate passed**: KIT_C_OPINIONVEC_1_GATES_PASS on eca025de13, 27 Dec 07:06:14. Stage sha 75d8b90a0da7658d5289d9017f99e61890f17c49 (11 files), accepted by main. Kit: `$S/codex_review/kits/C_OPINIONVEC_1`.
- Open, for main: store it and hand it to A. **Ship with SHIP_UNUSED_OK=1** (13 unused copies in DIFFCOPY_OK.txt; the README's Landing section says so). The gate's step 6b lists the 13 and passes; only my own pre-check ends with PRE6 STOP because of them, and that line was left as it is.
- After it has landed: copy the small files of `$L/w_C_OPINIONVEC_1` and `$L/run_C_OPINIONVEC_1` to `$L/keep/C_OPINIONVEC_1/`, look, then delete the two folders (about 250 MB).

### C_AISTATE_2 (68 rows, 11 headers): claimed, free to build, not built
Rows: `$L/r/C_AISTATE_2/in.txt`; headers: `$L/r/C_AISTATE_2/inc/engine/`; both in `$L/claims/C_AISTATE_2.txt`. engine/CAIStateGroup_ShopkeeperWatchPlayer.h is a new file.
- Answered: 0x008FD8D7 and 0x008FE5DD are on the MAY list (16a49b395b); A's vtgate2.py change is at the head (ba6652cbf4). It ends "retail vftable ambiguous 0128b954,01449880" for CAIStateGroup_MeleeCombatNearbyBase.
- Done on 6b069060d6: all 68 rows equal, 68 of 68 tests, slot names right, nine rows stopped only by the ambiguity above. Done on eca025de13: patches apply, 0 rows outside change, 24 HOME_CHANGE lines and README text written.
- **UNVERIFIED**: after that I put `mutable bool NeedsCleanup` of the StealStealableItem and RecoverStealableItem headers behind the kit's _VIRTUALS switches (outside a switch it changed 13 other rows). Since then nothing was compiled and no test or table check was run. Do steps 4 to 6 again; the nine rows should be OK with A's tool.
- VT_GONE.tsv: 0x00918230, 0x009182D0, 0x00927C00 stop writing ??_7CBaseIntelligentPointer; emitter 0x00A01C50 was compiled from the head and is right. A trial prints STOP for them ("no verdict for the emitter"); the gate reads the emitter.
- 0x008FFAD0 and 0x00901310 lose alignment 16; both are in size_stretch.tsv. go.sh stops at alignchk for them: write `$L/r/C_AISTATE_2/align.ok` naming the two rows and their lines.
- CATALOG_EDITS.tsv gives 0x009621F0 `/d2inlT160`.
- A's old drafts in ED2/HOME_2/edits_E2_HOME_4.patch touch ten of the rows; main has the list.
- No row of the kit is waiting for an answer.

### C_AISTATE_5 (81 rows, 15 headers): claimed, free to build, not built
Rows: `$L/r/C_AISTATE_5/in.txt`; headers: `$L/r/C_AISTATE_5/inc/engine/`; both in `$L/claims/C_AISTATE_5.txt`.
- **Free to build when main says go: A has added the three size_stretch.tsv lines** (b3cb9f3238, seen in wt_coord at 85f3b13744): 008fe880 ??1CAIStateGroup_ApprenticeHero, 008ffcf0 ??0CAIStateGroup_TellStory, 00901750 ??1CAIStateGroup_TavernServer. Before queueing write `$L/r/C_AISTATE_5/align.ok` naming the three rows and that commit (go.sh reads only that file; the gate reads the list itself).
- Done on 2e83114786: all 81 equal, tables OK, slot names right, 0 rows outside change, patches apply. Tests 81 of 81 on 6b069060d6. The build stopped in go.sh at alignchk (06:53), so no kit exists. go.sh's steps behind alignchk were **not run** on this head.
- 0x00900B65 stops writing three tables (VT_GONE.tsv). The emitters 0x008FD255 (14 slots), 0x0099A2E0 (1) and 0x00A01C50 (1) are landed rows outside the kit, compiled unchanged on 2e83114786, all slots OK. The README names them.
- Main wants with the sha: the comparison of 0x008FE105 (??_GCAIStateGroup_HoverMovementBase, 34 bytes, calls 0x008FD769, table 0x0128A1DC) on the BUILT object of its parent. It was equal in the trial object.
- rd.py names the new unused copy of 0x008FDA12 in the object of 0x00902BE4 (18 bytes, equal to the home).
- 0x008FD288 is not in the kit any more (it landed as a thin row of 0x008FD255).

### C_PSCTAB_1 (31 rows, 5 headers): claimed, not built
Rows: 30 in `$L/r/C_PSCTAB_1/in.txt` (0x00AF7B60 was added at the pause) and the new row 0x00AF1550 in `$L/r/C_PSCTAB_1/newrow/`. Headers: `$L/r/C_PSCTAB_1/inc/engine/`: CParticle.h, CResourceList.h, CRightHandedSet.h, NParticleEngine_CParticleDataBank.h (new), NParticleEngine_CParticleEmitterInfo.h.
- 0x00AF7B60 (`~CParticle`): text in e/00af7b60.cpp, compiles equal, table 0x0129F4F0 right, its test is a model of its own and stays. rd.py names it. Its patch is not made yet: run rehd.sh.
- Done on 6b069060d6: go.sh passed everything up to "outside copies that differ (1)", which was 0x00AF7B60. Tests 29 of 29 on 2e83114786 (without 0x00AF7B60). **UNVERIFIED**: go.sh with 31 rows and the corrected outclash.py; the patches on the present head.
- Do not run mk8.py again without adding the three HAND0 lines again.
- Main wants shown on the built kit: the second bindings (`?__copy@@YIPAV...` on 0x00AF1CE0, `?Resize@CParticleEmitterInfoArray@@...` on 0x00AF2170), `?SetDefault` gone, the files of the new row, all tables OK. 0x00AF1CE0 is a template member: no MAY line.
- Step 6 may say "STOP GONE" for ??_7…BankFile@N_009d6490, CBankSecondaryBase, BankFile@N_009d5f80: then VT_GONE.tsv lines are needed, with emitters checked first.
- Main's earlier word not to edit engine/CBankFile.h before C_BANK_CLASS_2 (CB1) has landed: ask whether it has (its gate was running at 06:10).
- After landing 0x00AE89E0 and 0x00AE8A80 keep old names of 0x00AF1280 / 0x00AF1480: later caller kit.

### Order given by main
C_AISTATE_2, C_AISTATE_5, C_PSCTAB_1. Then the planned ones; for each, ask main for claims first and compare the draft with the head:
- Surface cache: C_SURFCACHE_1 has landed; ask main what is still meant.
- STATICS_2 and GUI definitions: A's saved kits E4_STATICS_2 and E4_GUIDEF_1, given to us (names only). No draft of mine. **UNVERIFIED** against the head.
- C_IPTR_5: 71 landed rows with a local CIntelligentPointer<T> whose slot 0 is `v00`; behind the table kits. List: NOTES_LATER.md.
- Missing-rows kit, caller kit (0x00AE89E0, 0x00AE8A80), C_SUBDEF_1 (0x008CCD70 0x00905550 0x008CC8E0), the #endif in CAIStateGroup_MinionReactToCriminal.h, C_FONTCOPY_1 and the name kits: NOTES_LATER.md and HANDOVER_OLD.md.
- Rule since 27 Dec: normal kits by family, with open tables of the same family mixed in (FAMILY_KITS.md). Look first in $S/lanes/CB1/OPEN_TABLES_NO_DRAFT.tsv and $S/research/NAMES_LATER.txt. CB1 has shot definitions, hero stats with combat abilities, CTC lists and C_BANK_CLASS_2.
- 13 unused copies of 0x00472033 and one used copy in 0x00993B50 are open work: `$L/UNCURED_COPIES_ADD.tsv`.

## 4. Traps
- The head moves often. Line numbers of link_order.txt in a README or DIFFCOPY_OK.txt must be read again on the head of the gate.
- A copy is "used" also when only a class table reaches it through `??_E`. Read refs.py before calling a copy unused.
- DIFFCOPY_REF.tsv is for USED copies. With that file in the kit, ship.sh refuses SHIP_UNUSED_OK=1.
- A header line changed outside a switch changes every landed row that includes the header (gate step 4b).
- A new header shows 0/0 in a diff loop: test that the head file exists before deleting "unchanged" files.
- Objects of rows with an unnamed namespace carry a hash of the compile path (`?A0x` and eight digits): set it to zero before comparing whole objects.
- wt_cb2_h has no tests checked out; ktest.sh fetches the files it needs from git itself.
- cl 13.10 makes the members of class templates and compiler-made functions in the mode that stands at the END of the file.
