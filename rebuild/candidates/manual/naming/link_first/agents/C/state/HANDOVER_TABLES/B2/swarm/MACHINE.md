# Five agents on five kits: what can run side by side on machine 2

Read only, 28 December, 21:02 to 21:20 UTC. S = SCRATCH. T = S/cr/tmp1. No script was changed. "Estimate" marks what is not measured.

## Short answer
- **Hand work on five kits at once works today**, if each kit has its own lane folder (the form of lanes/CD2/n1, n2, n3, made by d4/mklane.sh) and five shared folders are respected (table 2).
- **Builds: two at once, one per work tree** (wt_cb3 and wt_cd2). They do not share a tree, a lane folder or an output folder. What kept them apart until 21:17 was only lanes/build.lock, which covers both trees.
- **One after the other:** two builds in the same tree or lane, gates (one tree, wt_gate), changes to the same shared header, moving wt_census, landing.
- **Processors:** at most two builds plus one light trial, or one gate, one build and one light trial. Five agents must not compile freely.
- **Disk:** 4.0 GB free. That is enough for five hand folders, two builds and a gate (about 1.3 GB, estimate), if the folders of landed kits go first (about 0.75 GB).
- **The build is the narrow place, not the gate.** Per swarm/TIMES.md a kit of n rows costs 294 + 14 n s to build and 93 + 3.5 n s to gate. For the average kit of lanes 3 and 4 (59 row sources + 9 thin rows, ORDER.tsv) that is 21 min and 5.5 min. For the 59 kits left: 20 h with one build seat, about 10 h with two, 5.5 h of gates (estimates from that fit, no slow-down counted). BUILDERS.md says "the gate costs an hour": the longest of 63 passed gates took 1,011 s, the median 146 s.

## 1. Steps: folders, locks, two kits at once
"Lane" = lanes/CB3 or lanes/CD2. "Yes" = read in the script, not tried with five.

| Step | Writes to | Reads | Lock | Two kits at once today? | Smallest change |
|---|---|---|---|---|---|
| stage.sh / stage.py | only DIR | T/ord, wt_census (by way of cr/wt_coord), TREE | none; stops while run.lock lives | Yes, with different DIR | none |
| trycheck.py KIT | T/ord/tc/KIT (deleted at start and end), tc/KIT.tsv | T/ord, wt_census | none, one cl | Yes for two kits. No for the same kit twice | Hand work is not seen: it reads ready/. d4/trymy.py KIT DIR reads DIR, but its table MINE of earlier kits is edited by hand: make that an argument |
| owncheck.py | T/cp/mech/oc<PID> | wt_census, draft folder | none, two cl | Yes | none (pass --drafts) |
| mech.py | OUTDIR/_t | wt_census | none, 3 workers | Yes with different OUTDIR | give 1 as WORKERS |
| Hand trials, CD2 form (cc.sh, all.py, hobj.sh, run7.sh, objmut.py) | own folder n1, n2, .. | lanes/CD2/tree | none | Yes | none; mklane.sh makes the folder |
| headtry.sh | lanes/CD2/d4/hi, deleted at start | git, lane | none | **No**, the second deletes the first | `H=$L/$N/hi` |
| stagecheck_kit.sh (called by d4/ct2.sh) | d4/ovlk and d4/sc.sh | tree, kit stage | trial.lock, taken **after** the delete | **No**, a second start deletes the tree of a running check | move the two lock lines to the top (one ovlk = 266 MB, so not one per kit) |
| d4/calltgt.sh | d4/ctnames, written again each run | tree | none | **No** | flock as in research/calltgt.sh, or skip when BASE is unchanged |
| vtpre.sh, uckpre.sh | nv/vtp/KIT | ht | trial.lock through chkkit.sh, else none | Yes in CD2. In CB3 **not while a build starts**: CB3/ht is wt_cb3_t, and line6.sh checks that tree out | CB3: a frozen copy like CD2/tree |
| offcheck_ht.sh | nv/off_HEADER | ht | trial.lock through chkkit.sh, else none | Yes, but not for the same header | add the kit to the folder name |
| chk.sh, sd6b.py, clash.py | qk/KIT, tt/sd6b_KIT, r/KIT.*, **homeobj/** | work tree of the lane (CD2), wt_gen (CB3) | trial.lock | One after the other by the lock | homeobj per head, see 3 |
| kitchk0.sh, tools/kitchk.sh | lane, checks out wt_cd2 | | build.lock, then trial.lock inside | No | leave |
| Build line: chain_hdr.sh, mk.sh, post_cb.sh, sd_cb.sh | work tree (checkout, edits, throwaway commit), b/KIT, sd_KIT, KITS/KIT, KIT.*.log, hc/ | census cache, S/orphan_cache, S/pp_cache | build.lock | **One per tree** | one lock per tree, see 4 |
| preb.sh | same tree, runb_KIT, orph_KIT, **st4b**, lane orphan_cache | same | inside the build line | One per lane | `st4b_$K`, see 3 |
| ct2.sh, after.sh | LANE/ct2 | **st4b** | trial.lock for the last part only | Not while another kit is in preb.sh of that lane | same |
| finkit.sh, presha.sh, homechk.sh | KITS/KIT, uck_KIT, **ovl.txt, ovl.keys, tools/home_change.py** | built objects, wt_*_t | none | Mostly; the three fixed files can be mixed up | put $K into their names |
| expect.py, rdm.py, fin.sh, pre2.sh | own lane folder, in/KIT, b/KIT | tree | pre2.sh: build.lock | Yes, except the pre-check in pre2.sh | none |
| fin6.sh, close.sh (CB3) | sh2/*_KIT*, KITS/KIT | wt_census, wt_cb3, wt_cb3_t | none | Yes, not while line6.sh moves these trees | per-tree lock |
| Gate: gate1.sh, run.sh, gates_t.sh, pre.sh | wt_gate, GATE/run_KIT, **GATE/gates.log, st4, ovl.txt** | caches | gate_slot.sh has 2 slots, but there is one tree and gates_t.sh takes no lock on it | **No: one gate** | flock on lanes/gate.lock in run.sh, so that a second call waits |
| publish.sh | /home/user/FableDecomp, B2/STATE.md, push | kit | none | No, main alone | none |
| Landing | the other account | | | No | none |

vtpre, uckpre and stagecheck are not single files with those names: they are tools/vtpre.sh, tools/uckpre.sh, S/research/stagecheck.sh, tools/stagecheck_tree.sh and d4/stagecheck_kit.sh. The tracker runs inside respell_batch.py and land_check.sh; its files are trk0, trk1, base.json, after.json in the folder of the kit.

## 2. Rules for five hands without any change of a script
1. One folder per kit: `d4/mklane.sh LANE KIT TITLE README`, after stage.sh into LANE/st. The four kits C_NSOUND_1 to _3 and C_SHARED_3 stood side by side in this way.
2. Nobody but the build seat runs htup.sh, checks out a tree, or runs kitchk, line.sh, pre2.sh.
3. headtry.sh, stagecheck_kit.sh and d4/calltgt.sh: one user at a time, under a common `flock` around the whole command.
4. A hand agent hands over in/KIT and a README draft. The build seat fills nothing in by hand.
5. BACK.tsv: one line per write with `>>`, as now.
6. **wt_census must not move while a trycheck, owncheck or stage runs.** They read it live, and trycheck builds its include tree from links into it. Today nothing guards this. Smallest change: readers take `flock -s lanes/census.lock`, the one who moves it takes `flock -x`.
7. Two kits that change the same shared header never run side by side. In all lanes 38 headers and 313 of 7,152 sources stand in more than one kit (KIT_FILES.tsv). Example: the gate refused C_GETSUBDEF_1 at 21:00 as STALE because CTCBed.h had changed since its build; the build runs again.

Of the 59 kits left in lanes 3 and 4, 42 need no other unlanded kit by the column "needs kits" (landed or built kits of BRIEF_ORDER.md taken as done). So five independent kits are easy to find. swarm/DEPS.md goes deeper; I did not check it against this.

## 3. Two faults that matter more with more kits
- **st4b is one folder per lane.** preb.sh deletes and fills it, and ct2.sh / after.sh copy the "built objects" of the kit from it. pre2.sh gives the build lock back before it calls ct2.sh. If the next kit of the lane reaches preb.sh first, the objects are missing or belong to another kit. ct2.sh prints OLD lines only for objects older than base.txt, which would not catch this. Cure: `st4b_$K` in preb.sh, ct2.sh (both), after.sh.
- **homeobj/ keeps HEAD's objects by address only.** sd6b.py and clash.py take a file when it exists, whatever head it was made at. By file time against git log of the last 5 days, the source of 843 of 1,410 objects in CB3 and 581 of 1,523 in CD2 was committed later than the object was made. So those checks may compare with an old HEAD. How many really have other code was not checked. The gate and preb.sh do not use this folder. Cure: `homeobj_<head10>`; hn/headpairs.py already starts anew when the tip moves.
- CB3/tools/sd6b.py also reads wt_gen, which stands at 4b37a93047, 2,207 commits behind FullDecomp-B.

## 4. Do two builds disturb each other, or the gate?
**No fault found in the scripts:**
- Trees: wt_cb3, wt_cd2 and wt_gate have their own files. Only old records under rebuild/candidates/manual/batches are hard-linked between trees (333,868 files, 1.5 GB). Sources, tests, headers, tables and tools have no shared file (link count 1 in all of them).
- Shared caches: S/orphan_cache and S/pp_cache write under a temporary name and then rename. The census cache is only read here. orphan_cache keeps two texts per row, so three different heads at once cost some compiles again. If an entry vanishes between the check and the read, a run can stop with an error; run it again. It cannot give a wrong answer, because the key is the text.
- S/stubinc_equiv only holds empty stub files; the real include folder is searched first.
- kit_tests uses a folder per kit and process. The kit folders in codex_review/kits are per kit.
- Wine: one wineserver and one prefix serve everybody. `wineserver -k` or a pkill would stop all builds and the gate.

**What happened:** the gate of C_SHARED_2A (12:00:56 to 12:06:23) ran beside the build of C_LASTTABLES_2 (12:01:53 to 12:07:05). Both passed. At 21:17:20 D1's C_GETSUBDEF_1 started under a new build2.lock beside C_NSOUND_1 in wt_cd2: the first two real builds at once that I saw. Their end was not seen.

**Limits:**
- build2.lock is right in substance: one lock per tree. Cleaner: `build_cb3.lock` and `build_cd2.lock`. But everything that uses wt_cb3 / wt_cb3_t must take the same lock, also hand checks.
- Give the base by BASEREF or PIN, never `origin/FullDecomp-C`: that name can move between the chain and preb.sh.
- For kits of the CD2 form in wt_cb3: chain_hdr.sh, mk.sh, post_cb.sh, sd_cb.sh and sel_cb.sh already take an environment file (`ENVF`). preb.sh does not (one line: `source ${ENVF:-...}`), and sd6b.py and clash.py name wt_cd2 in the text (one line each: read W from the environment). Not tried. Until then lane 3 builds in wt_cb3 with its own tools, lane 4 in wt_cd2.
- A whole lane per kit is the larger way: 126 of 353 files in CD2/tools name the lane or the tree in the text. Not needed.

## 5. Processors (4)
- A build compiles one row after the other. C_NSOUND_1: 213 rows, 20:54:27 to 21:13.
- A gate uses GATE_JOBS=3 in the slow steps, orphan_check 3 jobs (2 in preb.sh), trycheck 1, owncheck 2.
- 60 s sample at 21:18, both builds alive (one in step 6, one at its start): 2.45 of 4 processors busy, 0.5 cl.exe on average, wineserver 0.16. Memory is no limit: 14.4 of 16.1 GB available.
- **Sensible: three compiling streams, four at the most** (estimate from these figures, no trial with five).

| Running | Beside it |
|---|---|
| 2 builds | 1 trial (trial.lock) |
| 1 gate (3 jobs) | 1 build and 1 trial; no second build. With GATE_JOBS=2 a second build is possible, not tried |
| nothing | 3 trials |

- The third seat needs one common lock for all trials. Today trycheck, owncheck, all.py and run7.sh take none, so five agents could start five to ten compilers. Smallest change without touching them: start each as `flock $S/lanes/trial.lock nice -n 19 ...`. **Not** for chk.sh, chkkit.sh, ct2.sh, stagecheck_kit.sh: they take the lock themselves and would wait for ever.
- Reading, editing, writing tests and README need no processor: that is where five agents gain.

## 6. Disk (df: 4,005 MB free at 21:19; floor 2 GB)
| Per kit | MB |
|---|---|
| hand folder, CD2 form (n1, n2, n3) | 84 to 100 |
| nv/vtp/KIT, CB3 form | 258 to 262, of it 253 in t/, a tree of links |
| b/KIT (nearly all _work: base.json, after.json 45 each, head_pairs.json 21) | 149 to 153 |
| runb_KIT (base.json, after.json 45 each, two tables 11) | 97 to 125 |
| orph_KIT | 11 |

Five hand folders 500 + two builds 580 + one gate run about 125 (as runb_, estimate) + 100 rest = **about 1.3 GB** in the CD2 form (estimate). Five vtpre trees in the CB3 form add 1.3 GB: too much without cleaning.

**Could go, all landed (git log origin/FullDecomp); main gives the word, nothing was deleted:**

| Folder in lanes/CD2 | MB |
|---|---|
| runb_C_SHARED_2A, runb_C_LASTTABLES_2, runb_C_ACTIONDTOR_1 | 125 + 97 + 97 |
| b/C_LASTTABLES_2, b/C_ACTIONDTOR_1, b/C_SHARED_2A: _work | 148 + 4 + 1 |
| s2, ad | 97 + 117 |
| lt, **without lt/w and lt/v** (texts of later kits) | up to 64 |
| orph_ of the same three kits | 33 |
| Sum | about 780 |

STATE_D4.md (ah) already plans this, except orph_, for the end of the C_NSOUND_1 build.
- Can be made again: d4/ovlk 266 (when no stage check runs), GATE/look/ovl_C_LASTTABLES_1 29.
- Stay: C_SHARED_3 (s3 98, b 149, runb 97: gate passed, not landed), C_GETSUBDEF_1 (is building), s1, both orphan_cache (244 each, save time).
- After PREBDONE only preb.sh, preb_t.sh and an old hn/w5.sh name runb_: its two .json could go at the end of each pre-check (90 MB a kit).

**The large reserve is in the work trees.** All seven are full checkouts of about 6.0 GB each. Old records make up 1,527 MB (pending) and 1,864 MB (batches) of that. S/mk_lane.sh makes sparse trees without them, except pending/2026-12-10_codex_pass32, which gate step 9 reads. Making the five trees wt_cb3, wt_cb3_t, wt_cd2, wt_cd2_t and wt_gen sparse would free **about 9 GB** (estimate: 5 x 1.5 pending + 5 x 0.3 batches that are not hard-linked; the linked 1.5 GB only goes when wt_gate follows). It is a writing git command: only with main's word, tree by tree, while nothing uses the tree. I did not test that every tool of the lanes works without these folders. A new tree would cost about 2.4 GB (estimate from git file sizes): with that a third build tree is possible, but the processors do not carry it beside a gate.

## 7. Proposed set-up
1. Five hand agents, one kit and one folder each; two build seats (tree wt_cb3 = lane 3, wt_cd2 = lane 4); main gates. A build seat can be a script queue, it needs no agent while it runs.
2. Before the start: st4b_$K, lock first in stagecheck_kit.sh, own folder for headtry.sh, homeobj per head, one lock per tree, census.lock. All are changes of one to four lines.
3. Delete the landed folders of section 6.
4. Start with two builds and one trial. Watch the first pair (C_NSOUND_1, C_GETSUBDEF_1) to its end before relying on it.
5. Build in the order of landing, so that a kit is not stale when the gate takes it.

## Not checked
- Nothing was run: no trial with five agents, no two builds to their end, no timing of a gate beside two builds.
- lanes/CB3/hn, d1 and sh2 were read only where the present line calls them; of the 353 files in CD2/tools about 40 were read, the rest searched for lane names.
- Whether stale homeobj objects changed a past verdict.
- wt_gate tools beyond land_check.sh's folders and caches; the other machine; the landing scripts.
- Figures of swarm/TIMES.md are another agent's. I compared only the gate totals: 63 gates, the same totals in the rows I looked at.
