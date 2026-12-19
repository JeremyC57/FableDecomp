# STATE_MC2 (2026-12-18)
- Gate worktree $W=wt_p2_root is SHARED with Q2 (Q2_CTHING_1 dirty there at 22:02). Do not reset it while Q2 works.
- Harness: tools/q2.py ADDR SRC LEAF (retail bytes from exe, extent from REFERENCED.tsv); headers read from $W.
- Kit 1 candidate MC2_BOAST_1: 19 CHeroBoastsScript::Boast* (missing109, no manifest row) all RELOCATION_MATCH in src/:
  ce3d90 ce3f50 ce4290 ce4410 ce4770 ce48a0 ce4a40 ce4df0 ce4f20 ce5250 ce53a0 ce54f0 ce57a0 ce58e0 ce5a20 ce5b60 ce5c80 ce6090 ce61b0
  Model: landed sibling BoastBreakSiegeNoAssistance 0x00CE5050 (CLevelScriptBase<CQ_SunnyvaleMasterData>, Ego_r flag offsets).
  TODO: tests, headers/comments, kit files (NEW_ROWS manifest=new, GAPS, LABELS), gate.
- 22:32 MC2_BOAST_1 GATES_PASS at 8f5b38d264, handed to main ($S/missing_code/kits/MC2_BOAST_1). Lessons: tests must not contain the word `naked`;
  EXPECTED_MOVES empty when binders already made the address agree_pdb; use shared engine/CQ_SunnyvaleMasterData.h + FABLE_RETAIL_CCHARSTRING.
- Next: MinimapTheme vector unit (6436c0 + 6435a0, 6433d0, 6431e0, 643430), model 0x0085E6C0 unit (/Gr, shared stlport opt-ins).

## 2026-12-18 MC2_MMVEC_1 handed back and queued (600321533e); INFLIGHT cleared, W reset.
Next: 0x00F09830 (278), FadeCreatureUp 0x00D2D410, 0x00CB2440, DoMission 0x00D68AE0 ...
- 0x009056F0 moved to MC1 (main, 2026-12-18): skip.
- MC2_SCRIPT_1 landed 745e45466d; cleared.
## 2026-12-18 later
- MC2_SCRIPT_1 (0x00F09830, 0x00D2D410, 0x00CB2440, 0x00D68AE0 + EndMission 0x00D68CD0 respell) landed 745e45466d.
- MC2_UI_1 (0x005453D0 CSpellContainerList::AddChildAndSetOffsets) GATES_PASS at 745e45466d, handed to main; INFLIGHT holds 0x005453d0 until it lands.
- Kit builders: tools/mkkit_s1.py (template with replace/OWNERS/NOHOME/VT_ACCEPT), tools/mkkit_ui1.py (single row + PK_DEBT).
- Lessons: VC7.1 under Wine spins forever on #error (missing FABLE_RETAIL_SUSPENDABLE_PROCESS etc.): grep #error conditions instead of waiting.
  Template CSpawnedFunc vftables have no RTTI -> VT_ACCEPT + vtnortti log. Map operator[] visible body -> PK_DEBT emitter 00546320.
- Next: 0x00AB6B10 CJoystickDX::EnumAndInit (506), then 0x00905A20 (0x009056F0 moved to MC1), 0x00548F40, ...
- MC2_JOY_1 GATES_PASS f5966811ed; INFLIGHT 0x00ab6b10 0x00ab6de0
- UI_1 landed b545942ea8 (released 0x005453d0); JOY_1 queued; 0x00905A20 -> MC1; now 0x00548F40
- MC2_TSL_1 GATES_PASS f8cb64a010
- HOLD 0x00DBE890 WatchBarrels (src3/00dbe890.cpp, 596v647): the body matches except the per-site inline split of ~vector<CScriptThing> 0x008AC970.
  Retail expands the first wait-loop return and the function end, and calls the post-wait return and the AttackOver return.
  Tries (all failed): inline_depth(0) on s2/s3; /d2inlT sweep 30..200; both combined; a do-while form plus the sweep. None expands the end without also expanding s2.
- MC2_WHIS_1 GATES_PASS 149050122d; INFLIGHT 0x00d9d650
- MC2_VORB_1 GATES_PASS 0ece2bbda6; INFLIGHT 0x00ca3150. 0x004FFF1A skipped: a mid-function tail (lea ebx,[ebx] filler, no prologue) inside CWorldMap::Update 0x004FF920's real extent, not a function start
- MC2_FEL_1 GATES_PASS e74232b6a8; INFLIGHT 0x0054d170
## Plan change (main, large-function track)
1 WinProcedure 0x009A5B60. 2 mid: B122C0, B11C70, 7A4660, 7A56B0, 7A2640, D109F0, D0FE80, E801A0, ED3370.
3 huge smallest first: D4DEA0 D92940 E93EB0 F21880 D4EFE0 D4C720 CF4EC0 D95910 D93C30 F22D80 E20600. 4 auth11 only w/ new idea.
Fetch origin/FullDecomp before every gate; NAME_FIXES respells may land; never reintroduce old spellings.
- MC2_WP_1 GATES_PASS b29ee15127; INFLIGHT 0x009a5b60. Next: ED3370 CSingingStone::Main (inflight)
- WP_1 accepted c2ff0326b7. Rule: spelling-only respells fold into kit; signature/kind respells -> NAME_FIXES line.
- MC2_SS_1 GATES_PASS 8f8f53931d; INFLIGHT 0x00ed3370. Next B11C70 (inflight)
- SS_1 accepted bf3593292a
- EM_1 (B11C70 + B10220 respell) GATES_PASS 75793d0ee5, handed back
- EM_1 accepted eb1b54c660
- IP_1 GATES_PASS 218981fa54
- IP_1 accepted 6a5fd0026e; now 7A2640 WillLightning FrameUpdate (donor FableWin 026B66D0, tools/fw.py)
- 2026-12-19: MC2_WL_1 GATES_PASS on 2b3a05de07 (0x007A2640 CTCWillLightning::FrameUpdate new + 0x0079FD90 IsTargetValid respell folded; NAME_FIXES 0x008BCB80 PAV->AAV). Builder tools/mkkit_wl1.py, headers hdr_wl/. Next: 0x007A56B0 CTCForcePushPower::FrameUpdate.

## 2026-12-19 MC2_FP_1 gated (0x007A56B0 CTCForcePushPower::FrameUpdate)
- KIT_MC2_FP_1_GATES_PASS on 1447ab6493; RELOCATION_MATCH 1998 B, test PASS; builder tools/mkkit_fp1.py; headers hdr_fp/; defines pruned 76 -> 63 (pk set unchanged, tools/prune2.sh).
- Next: 0x007A4660 CTCWillEnflame::FrameUpdate (donor FableWin 0x026BC6E0, Ego_r 0x007A97D0, disasm we/; all callees landed).
## 0x007A4660 CTCWillEnflame::FrameUpdate (in progress)
- src3/007a4660.cpp (blkc form: IS_THING_ALIVE blocks in both loops), size 2284 matches; levers: FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND (retail inlines the GetTC<CTCSpecialAbilities> LowerBound), scoped named CCharString class_name for AddTC, packed local CTCWillEnflame (PTarget +0x21).
- header opt-in hdr_we/CTCBurntEffect.h (FABLE_RETAIL_CTCBURNTEFFECT_RESET, Reset 0x007CDD10) - in W.
- Residue: object loop OnHit, `lea ecx,[esp+7Ch]` scheduled after the SetCreateParticleEffectOnHit store (retail before), 0x007A4D4D. Receiver/cast lever exhausted (8 variants).
- HOLD 0x007A4660 (2026-12-19): only residue is the object-loop `lea ecx,[esp+7Ch]` (OnHit arg) scheduled after the `mov byte [esp+9Fh],0` store + vtable load at 0x007A4D4D (retail: lea first); same length 2284, all else matches (q2 DIFFER(2284v2284)). Diagnostic: creature loop stays lea-first even with the enemy chain removed (not block context). Levers tried: receiver cast/local/type (8), comma-expression arg, named reference arg. Donor FableWin copies the object pointer to a second local right after AddDamageWithAttribute, used only as OnHit's receiver (mirrored, no effect). Source kept as holds_007a4660.cpp; pk not yet checked (INLINE_LOWERBOUND vs 0x0040F020 copy; 0x007A5190 binding; OVERLAPPINGCIRCLE_BODY dropped).
- MC2_HC_1 gated 4c392b7263 (0x00D0FE80 from Codex pass33 selected, flags /Og- /d2vol9); builder tools/mkkit_hc1.py
- MC2_BK_1 gated 8fdb36917b (0x00D109F0, Codex king-finish63); builder tools/mkkit_bk1.py
- MC2_CE_1 gated 7b028ea752 (0x00D0EE70 Codex selected); builder tools/mkkit_ce1.py
- MC2_CE_1 accepted, queued bc49fffbaa
- RULE (owner via main 2026-12-19): >=6 distinct real attempts before hold; list attempts in hold note. 7a4660 had 5 variants (cast/local/type/comma/ref) -> revisit with 1+ more before Fable run if time.
- 2026-12-19 MC2_FO_1 0x00E801A0 CFishCompOrganiser::Main: RELOCATION_MATCH base flags (src3/00e801a0.cpp: auto_inline(off) CCP<Movie> dtor spec, inline ~CScriptThing, EMPTY_SCRIPT_ALIVE_CTOR_PASS31, no NOVTABLE/IMPLICIT_COPY), test PASS, kit builder tools/mkkit_fo1.py, hdr_fo/ (FABLE_RETAIL_FISH_ORGANISER_MAIN), NAME_FIXES 4 lines (e80cd0 e80d60 e81d10 e80cf0).
  gate1: pk NEQ4 + 3 nohome stops -> fixed (PK_DEBT 4 lines: movie copies = 00d524a0, ??_GCIsThingAlive/~CSpawnedFuncBase = 00e33ea0; TABLE_CHANGES bind CSpawnedFunc slots 0/4 -> e7e1f0/e7e1e0; dropped NOVTABLE -> ~CPredicateBase = booked emitter e799f0).
  gate2: CHAIN_STOP vtgate2: ??_7MovieBase slot0 ??_G 46B vs retail 87B (the auto_inline(off) copy). Tried: SCOPED_MOVIE_PASS33 base (2751), body-after (2751), PASS33+/Og- vol6..14 (best vol8 2662), SpeechMovie wrapper (2720 / reached NOADDR copies), inline_depth(1)/(0) at brace / whole arm (2751/2605/2494), /d2inlT50..90 (no), F3 = PASS33+wrapper+vol9+depth0 exits (2635, sched diffs). Fo/v/*.cpp variants.
- MC2_FO_1 GATES_PASS on 58d385d080 (VT_ACCEPT per a11_d9c680 precedent). Sent to main. Next D4DEA0 CBirdKiller::Main (bkl/).
- 2026-12-19: MC2_FO_1 accepted+queued by main. Standing ruling: VT_ACCEPT movie ??_G on huge Mains OK without asking if PK_DEBT emitter comdat-identical and README lists variants.
- 2026-12-19: MC2_BKL_1 (0x00D4DEA0 CBirdKiller::Main, 4404 B) RELOCATION_MATCH on 2nd compile; GATES_PASS on b052c01147; handed to main. Work dir bkl/, mkkit_bkl1.py. Lesson: PK_DEBT symbols must be copied verbatim from pk tsv (hand-built mangles miss '@@').
- Next: 0x00D92940 CGranny::Main (dir gr/).
- 2026-12-19: MC2_BKL_1 accepted+queued by main.
- 2026-12-19 MC2_GR_1 (0x00D92940) KIT_GATES_PASS on fb7094f780, handed back. Next E93EB0 (pass33 haunt63).
- MC2_GR_1 accepted+queued by main.
- 2026-12-19 MC2_HH_1 (0x00E93EB0) GATES_PASS on 6b77883a9f (pass33 haunt63 as-is). Next F21880 CRoth.
- MC2_HH_1 accepted; GR_1 landed 2076546f28.
- 2026-12-19 MC2_RH_1 (0x00F21880) GATES_PASS on ec89ba8590 (if(false){}else loop head from FableWin). Next D4EFE0.
- MC2_RH_1 accepted (9857139124). Rule: if(false){}else loop head only where donor shows xor/je, cite address.

# ===== HANDOFF to Fable 5.2 successor (2026-12-19 ~07:05 UTC) =====
Env: `source $S/p8_mc2.env` (S=/tmp/claude-0/s/998039617953/scratchpad, W=$S/wt_p2_root, FABLE_P5_WORK=$S/p8_mc2, INFLIGHT=$S/p7_inflight/MC2.txt).
Never edit /home/user/FableDecomp, never commit/push. Gate: `nohup bash tools/gate.sh <KIT> > gate_<x>_run.out &` (waits for a gate slot,
output empty meanwhile; resets W to origin/FullDecomp; results in gate_<KIT>/). q2: `python3 tools/q2.py ADDR src LEAF --len N --flags /O2 /Oy /W3`;
header overlays via `FABLE_HDR_OVERLAY=<dir>` (dir holds engine/<X>.h). Compare COMDATs: `python3 $W/$LT/coordinator/kit/comdat_cmp.py SYM a.obj b.obj`.
Kits done (handed back): FO_1 CE_1 BK_1 HC_1 FP_1 EM_1 IP_1 WL_1 FEL_1 WP_1 SS_1 JOY_1 UI_1 TSL_1 WHIS_1 VORB_1 BKL_1 GR_1 HH_1 RH_1 WA_1 SFWE_1 SA_1 CF_1 (+ earlier BOAST_1, MMVEC_1, SCRIPT_1).
SA_1 RETAIL BUG: retail 0x00D4D514 (FableWin donor 0x0372C686) countdown updates HUD_ICON_ARROW score counter with HighestSkillScore instead of the HUD_ICON_MULTI_ARROW best counter; overwritten with SkillScore the same frame.

## MC2_ET_1 (0x00E20600 CTraderToEscort::Main, 14510 B, RELOCATION_MATCH) -- gating at base 90bcacb022+ (see gate_et1_run.out)
- Row src3/00e20600.cpp (pass33 source $S/codex33/fabledecomp_codex_pass33_2026-12-12/codex32/t1b/00e20600/), test tests/00e20600_test.cpp.
- Builder tools/mkkit_et1.py -> $S/missing_code/kits/MC2_ET_1; inputs in et/: owners.py (composes 9 owner sources: HEAD evidence block
  kept verbatim, reworded lines marked `(pass33 respell, 2026-12-19)`, pass33 registration-unit body), own/leafs.tsv, nohome_book.tsv
  (3 CPredicate_And addr: lines), README.md (DRAFT: has GATE_LINE placeholder, needs `## Landing` subject/body + pass33 credit), old/ (stale vt files).
- ALL 9 owner swaps done and q2-graded: 00e1db00 R, 00e24c30 R, 00e1e7a0 R, 00e1ed50 R, 00e1e840 M, 00e1edf0 M, 00e1ee30 R, 00e1ee00 M,
  00e1e850 M (the self respell `Hook` stand-in -> ?OnPredicateFail@CTraderToEscort@CQR_EscortTraderScript@NScript@@EAEXXZ: RENAMED +
  CATALOG_EDITS Module _gapscan->NScript::CQR_EscortTraderScript::CTraderToEscort + ORACLE_EDITS name + RESIDUAL_OK for the generic
  `?Hook@T@@QAEXXZ` spelling (57 other gapscan selves + comments; 0 bindings)). Gate fixes so far: pk (NOHOME addr:), catalog_edits
  (field is `Module`, name lives in ORACLE_EDITS), census (RESIDUAL_OK). Expected next stops: vtgate2 (NScript no-RTTI -> et/vt_accept.txt
  + et/vt_<a>.expected copied from gate_MC2_ET_1/vt_<a>.txt + vtnortti via $LT/coordinator/session_kit/vtnortti.py <obj>), EXPECTED_MOVES
  for 00e1e850 (et/expected_moves.tsv), strongdef 6b IsOpenDoor.
- IsOpenDoor: row emits a pick-any ?IsOpenDoor@CScriptThing@@UBE_NXZ (vtable emitted). HOME_FIX_NEXT.txt=004ab000 (ruling a), valid only if
  the row link shows 0 LNK2005 for it; otherwise fold MC2_SCRIPTTHING_1 into ET_1.
## MC2_SCRIPTTHING_1 (next; rule 3 pilot home 1 of 20) -- prepared in st/, all q2-verified
- st/hdr/engine/CScriptThing.h: HEAD + guarded add-only FABLE_RETAIL_CSCRIPTTHING_INLINE_ISOPENDOOR (in-class slot 64 body of 0x004AB000).
- st/home_new.cpp: home 0x004AB000 with opt-in + anonymous `#pragma inline_depth(0)` ReferenceIsOpenDoor scaffolding -> MATCH 18 B, copy selection 2.
  (Used scaffolding per ruling (b); ruling addendum says "Option S thin row" -- note in README; test st/home_test_head.cpp unchanged.)
- et/st1.cpp: ET row with opt-in define, local FABLE_FORCEINLINE IsOpenDoor removed -> leaf RELOCATION_MATCH unchanged; copy IDENTICAL to home's.
- st/d1/new.cpp: 0x00D129C0 with opt-in: leaf Main object IDENTICAL; its IsOpenDoor copy changes 21 B (HEAD, rereads PImp) -> 18 B retail-identical.
  HEAD's D129C0 already has a pick-any copy vs the NODUPLICATES home (existing break). Ask main whether "bytes unchanged" covers this (leaf unchanged).
- Kit needs: header replace, home owner, D129C0 owner, ET row (owner if ET_1 landed first); README rule 3 pilot 1/20 with before/after link items.
## D93C30 CNymph::Main (paused; ndiff 330) -- see ny/STATE.md. No pass33 source exists (written from scratch; preamble from landed CJames).
  Files ny/hdr/CQ_HobbeCaveScript.h (CNYMPH opt-in), ny/gen.py, ny/body1.inc / body2.inc, ny/try.sh. Attempts: n1 while(!HIT) 511, n2 for(;;) 330.
## Remaining queue: D93C30, F22D80 (no pass33 source found under $S/codex33), one more try on 0x007A4660 (holds_007a4660.cpp, 5 variants so far).
## Holds (for final Fable run): 0x007A4660 (above + holds_007a4660.cpp), 0x00DBE890 (src3/00dbe890.cpp, notes above), 0x004FFF1A (not a function
  start: tail inside 0x004FF920), 0x00D95910 (holds_00d95910.md + .cpp + _CQ_HobbeCaveScript.h).
## Standing rulings: VT_ACCEPT for movie ??_G / comdat-identical PK_DEBT emitters / NScript no-RTTI (vtnortti); if(false){}else loop head only
  where FableWin donor shows xor/je (cite address); >=6 distinct attempts before hold, never >2 same failing call; owner swaps per CF_1 with HEAD
  evidence blocks kept; credit Codex pass33 in README where reused; RETAIL BUG lines in handback; split kit if swaps >~25.
## ET_1 last gate (07:01): CHAIN_STOP pk -- 3 no-home ??_G copies (parent/trader/bandit; homes 0x00E24C60 / 0x00E1E860 / 0x00E1EE10 landed but no
  self_symbols line). Added 3 addr: lines to et/nohome_book.tsv and rebuilt the kit (NOT re-gated). If pk grades them NEQ instead, swap those 3
  ??_G homes as owners (CF_1 did exactly that: OWNERS lines for ??_G...). Then expect vtgate2 (see above). Successor: re-run
  `nohup bash tools/gate.sh MC2_ET_1 > gate_et1_run.out 2>&1 &`.
INFLIGHT also holds 0x004ab000, 0x00d129c0 (SCRIPTTHING_1).

## Coordinator notes for the successor (main, 2026-12-19 07:10)
- Ruling: 0x00D129C0 switching to FABLE_RETAIL_CSCRIPTTHING_INLINE_ISOPENDOOR is OK. "Bytes unchanged" means the row's graded leaf, which is identical. Its IsOpenDoor copy going from HEAD's 21 B (rereads PImp, already clashing) to the retail 18 B form is a fix, not a change. Say so in the SCRIPTTHING_1 README.
- 0x004AB000 home: the anonymous-namespace scaffolding reference is the approved form. A `#pragma inline_depth(0)` lever needs an `// Inline-budget:` line. Mark the scaffolding "Fidelity: scaffolding, not retail". The kit is rule 3 pilot home 1 of 20.
- MC2_ET_1 pk fallback: if the 3 addr: bookings for ??_G 0x00E24C60 / 0x00E1E860 / 0x00E1EE10 grade NEQ, swap those homes as owners (CF_1 pattern, evidence blocks kept). That is approved.
- 0x004FFF1A is not a function start (a tail inside 0x004FF920). Drop it from the missing-code list and say so in the final report.
- Holds go to $S/missing_code/FABLE_HOLDS.tsv for the final Fable run. 0x007A4660 still needs one more distinct attempt (6 minimum).

# ===== MC2b (successor, 2026-12-19) =====
- ET_1 regate 1: pk passed (3 ??_G addr: bookings graded EQ -> no owner swap of the ??_G homes needed). Stop: vtgate2.
- Wrote et/vt_accept.txt (10 lines: row + 9 owners), et/vt_<a>.expected, et/vtnortti_<a>.txt from et/vtw/ (vtgate2/vtnortti run on gate_MC2_ET_1/lv objects;
  tool path is $LT/coordinator/vtgate2.py). Only BAD lines = RETAIL_LONGER x5 (adjacent tables verified in reloc_bindings + auto-re-candidates).
- Regate 2 running. After pass: check LINK_with_lnk2005.log for IsOpenDoor (HOME_FIX_NEXT excuses it in strongdef/lnk_gained; brief: if LNK2005 present -> fold SCRIPTTHING_1 into ET_1).
- Do NOT rerun mkkit_et1.py after the passing gate without regating; README final must be in et/README.md before the last build.
- ET_1: strongdef stop -> 4 more owners (00e24c60 00e24c80 00e1e860 00e1ee10; ??_G bookings dropped). Real link row obj + HEAD home 0x004AB000 = LNK2005
  (st/lnk/before_et.txt) -> SCRIPTTHING_1 FOLDED into ET_1 (header hdr_st/, home st/home_fold.cpp, D129C0 st/d1/port.cpp = opt-in + header port onto
  engine/CQ_BanditCampHoldingScriptScript.h since owners regrade strict). Backups et/*_pre_fold*. README in et/README.md has GATE_LINE + LINK_ITEMS placeholders.
- D93C30 CNymph::Main RELOCATION_MATCH 7386: ny/n5.cpp (ny/body3.inc + define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO). Fixes over n2: donor loop
  structure `if(false){}else for(;;NSF){T; if(HIT){angry; while(true){NSF;T} T}` (FableWin 0x037CC055), follower loops if(false) heads (0x037CCEF9, 0x037CE3F5),
  found=true before sacrifice=. Header overlay ny/hdro/engine/CQ_HobbeCaveScript.h. TODO kit MC2_NY_1 (test, pk, gate).
- 0x007A4660: 6th attempt (donor FOREACH loop heads, we/var_foreach.cpp) -> same residue. FINAL HOLD recorded in FABLE_HOLDS.tsv with the 6 attempts.
- NY_1 ready to build: src3/00d93c30.cpp, tests/00d93c30_test.cpp, tools/mkkit_ny1.py, ny/README.md (GATE_LINE), ny/pk_debt.tsv (5 lines). Gate after ET_1.
- 0x00F22D80 CWhisperAlly::Main: dumps wa2/{rt,rta,fw,fwa}.txt, condensed donor wa2/fwf.txt (tools/fwcond2.py; debug offset - 100 = Ego_r offset; retail = debug - 0x7c). Template: src3/00f21880.cpp (CRoth).

## MC2b 07:50 — ET_1 handed back
- MC2_ET_1 KIT_MC2_ET_1_GATES_PASS on 245a742caf (1 row + 15 owners; SCRIPTTHING_1 folded; README/GATED_AT/land_check.log done in kit, do NOT rerun mkkit_et1).
  Message sent to main. INFLIGHT entries stay until main lands it. gate_MC2_ET_1 tree: delete after landing.
- Next: build+gate MC2_NY_1 (tools/mkkit_ny1.py). WhisperAlly 0x00F22D80 first draft wa2/t/a1.cpp (try: wa2/try.sh <src> /O2 /Oy /W3);
  condensed retail wa2/rtc.txt, donor wa2/fwf.txt. Me.Msg* slots: 0x54 MsgIsHitBy, 0x6c MsgIsTalkedToBy, 0xa4/0xa8 special ability, 0xb8 MsgHitEnemyWithMeleeWeapon.

# ===== MC2b STOP hand-back, 2026-12-19 08:05 UTC (owner order: stop, main pushes everything) =====
Nothing committed or pushed by MC2b. All my processes are stopped (NY_1 gate killed while still waiting for a gate slot; hung WhisperAlly compiles killed).

## Kits
- MC2_ET_1: KIT_MC2_ET_1_GATES_PASS on 245a742caf, handed back, main committed and queued it. 1 row 0x00E20600 + 15 owners; SCRIPTTHING_1 folded in
  (rule 3 pilot home 1 of 20). Do NOT rerun tools/mkkit_et1.py (README gate line, logs/GATED_AT.txt, logs/land_check.log were finished in the kit in place).
  gate_MC2_ET_1/ tree can be deleted once landed.
- MC2_NY_1 ($S/missing_code/kits/MC2_NY_1): IN PROGRESS, built, NOT gated to the end.
  Row 0x00D93C30 CQ_HobbeCaveScript::CNymph::Main, q2 RELOCATION_MATCH 7386 (src3/00d93c30.cpp, overlay ny/hdro), test tests/00d93c30_test.cpp PASS (g++).
  Gate run 1 (base 259531cf8d or one before): passed regrade and pk, stopped at vtgate2 (GATE2 BAD: no-RTTI CIsThingAlive / CPredicateBase tables + the booked
  46-byte ??_GCIsThingAlive debt copy). Fixed: ny/vt_accept.txt (1 line), ny/vt_00d93c30.expected, ny/vtnortti_00d93c30.txt, README "## Vtable gate"; kit rebuilt.
  Gate run 2 was killed in the slot queue (no output). Next step: `source $S/p8_mc2.env; cd $S/p8_mc2; nohup bash tools/gate.sh MC2_NY_1 > gate_ny1_run.out 2>&1 &`;
  on stops after vtgate2 expect at most: strongdef (none expected, row defines no strong self but Main), tracker moves (EXPECTED_MOVES has 00d93c30 - agree_pdb).
  On pass: replace GATE_LINE in the kit README in place (ET_1 / CF_1 pattern), add logs/GATED_AT.txt and logs/land_check.log (scrub the scratch path), hand back.
  Header change: engine/CQ_HobbeCaveScript.h, guarded FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CNYMPH_MAIN block (CNymph class), FABLE_STATIC_ASSERT_AT(244,...).
  Levers in the row: `if (false) {} else for` loop heads per the FableWin donor; `#pragma inline_depth(1)` ~CIsThingAlive with an Inline-budget line;
  CBasicString opt-ins TEXT_EQ_COMPARE_ZERO + COMPARE_BODY + BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27. PK_DEBT 5 lines, all comdat_cmp IDENTICAL.
- 0x00F22D80 CQ_ArenaScript::CWhisperAlly::Main (10936 B; Ego_r 0x00CF7310, FableWin 0x0366A860; entity vtable ptr 0x012F9D14): IN PROGRESS, no kit.
  First full draft: wa2/t/a1.cpp (whole body written from the donor; never graded). Try script: `wa2/try.sh wa2/t/a1.cpp /O2 /Oy /W3`.
  BLOCKER: cl hangs in the front end on a1.cpp (8 min CPU at /O2, 150 s timeout at /Od; even preamble + a one-line Main, wa2/od/pre.cpp, did not finish in 100 s,
  though the box was at load 13). The body macros are plain, so suspect one of the includes I added to the CRoth preamble (src3/00f21880.cpp compiles fine):
  engine/CScriptDef.h, engine/CDefPointer.h, engine/CQ_SunnyvaleMasterData.h, engine/CRGBColour.h, engine/ETargetingType.h, or the row-local
  `inline CScriptThing::IsAlive / IsDead` + `inline CWhisperAlly::GetMasterData`. Next step: bisect the preamble with /Zs (copy the define set of
  rebuild/src/compiled/00/d6/NScriptCQHangingTreeGoodScript_Main_00d6f4b0.cpp, which includes CScriptDef.h + CDefPointer.h and needs FABLE_RETAIL_DEF_CLASS_BASE,
  FABLE_RETAIL_CDEFSTRINGTABLE, FABLE_RETAIL_SUSPENDABLE_PROCESS; a missing define there is the likeliest cause). Then grade and iterate with tools/nd.py.
  Reading aids: wa2/rta.txt (retail, annotated), wa2/rtc.txt (retail condensed, 1237 lines), wa2/fwa.txt (FableWin debug, full), wa2/fwf.txt (donor condensed, 1331 lines).
  Facts established (only in my head until now):
  * The "G.Msg..." labels in rta/rtc on `call [reg+0x54/0x6c/0xa4/0xa8/0xb8]` are wrong: they are CScriptThing (Me) virtuals: 0x54 MsgIsHitBy, 0x6c MsgIsTalkedToBy,
    0xa4 MsgIsHitBySpecialAbilityFrom(HERO_ABILITY 0xe, name), 0xa8 MsgIsHitByAnySpecialAbilityFrom, 0xb8 MsgHitEnemyWithMeleeWeapon. "G.GetAllThingsWithScriptName"
    at +0x12c is CScriptThing::IsAlive (slot 75) inlined / called through the vtable inside inlined IsDead. "G.IsXbox" +0x18 after GetHero is CScriptThing::GetPos.
  * 0x00BFEB16 = rand (import thunk): `if (rand() % 60 && !IsDistanceBetweenThingsUnder(Me, hero, 5.0f)) MoveToPosition(hero pos, 3.0f, 1, false, true)`.
  * Constants: 0x01237F0C 10.0f (GetHealth(enemy) < 10.0f), 0x0123078C 0.25f (yield health = health / 4), 0x0122DED8 1.0f, 0x0122DEDC 0.0f.
  * Locals (debug ebp): -0x1b bool (true; false after targeting SUMMONED_CREATURE, true after ArenaEnemy), -0x44 long creature total, -0x40 CTimer, -0x50 CScriptThing enemy,
    -0x24 long max health, -0x1d / -0x1c bools (quarter / half said), -0x3c long yield health, -0x10 CTimer, -0x19 bool (true, dead), -0x18 CTimer, -0x14 long plead number.
  * Loop heads: creature count loop and the last plead loop are `if (false) {} else for` in the donor (0x0366ABD6 `xor eax,eax; je`, 0x0366ACFD, 0x0366D41C,
    0x0366E9D9); the others are plain `while` with a trailing terminate check (WAIT_UNTIL shape); the UpdateQuestInfoBar loop has no trailing check.
  * pGlobalScriptDef 0x0143E90C ->ArenaKillWhisperMorality (+0xAF0); master data +0x74 WhisperKilledByHero; jump table 0x00F25824 (5 plead cases).
  * CRGBColour args: health bar (255,255,0,255); AddQuestInfoBar both (255,0,0,255); targeting types 0x1a and 0x3a (TALKABLE|SHOOTABLE|MELEE [|ZTARGETING]).
  Rule reminder: >=6 distinct real attempts before a hold. Attempts so far: 0 graded.

## Remaining huge Mains, in order
1. 0x00D93C30 (kit MC2_NY_1 above, needs its gate run). 2. 0x00F22D80 (above). No other huge Main is left in the MC2 list
   (D4DEA0 D92940 E93EB0 F21880 D4EFE0 D4C720 CF4EC0 E20600 are handed back; D95910 is held).

## Holds (FABLE_HOLDS.tsv, $S/missing_code/FABLE_HOLDS.tsv)
- 0x007A4660 CTCWillEnflame::FrameUpdate: FINAL HOLD after 6 distinct attempts (list in the TSV line). Residue: `lea ecx,[esp+7Ch]` at 0x007A4D4D
  scheduled after the store. Near-miss holds_007a4660.cpp, 6th attempt we/var_foreach.cpp (donor FOREACH heads, FableWin 0x026BCC5F / 0x026BD08D).
- 0x00D95910 CQ_HobbeCaveScript::CJames::Main: hold, DIFFER 6222 v 6238, 8 attempts in holds_00d95910.md. Worth one retry with the Nymph findings
  (donor loop heads + the three CBasicString opt-ins), which were not known when it was held.
- 0x00DBE890: hold, source src3/00dbe890.cpp, see the MC2 section above. Unchanged by MC2b.
- 0x004FFF1A: not a function start (tail inside 0x004FF920). Drop it from the missing-code list.
- No RETAIL BUG found by MC2b.

## Other
- p7_inflight/MC2.txt now holds only 0x00d93c30 and 0x00f22d80.
- Tools list: $S/p8_mc2/TOOLS_MC2.txt.

## MC2b resumed 08:25 (owner: keep going until all work is landable)
- MC2_NY_1 KIT_MC2_NY_1_GATES_PASS on aff44cca7d, reported to main 08:32. HOME_FIX_NEXT 0x004AA8B0 GetName (identical copy; rule 3 slot offered to main).
- 0x00F22D80: RELOCATION_MATCH 10936 (src3/00f22d80.cpp; hang = CScriptDef.h without SUSPENDABLE_PROCESS/DEF_CLASS_BASE/CDEFSTRINGTABLE defines).
  Test tests/00f22d80_test.cpp PASS. Kit MC2_WHAL_1 (tools/mkkit_whal1.py, whal/README.md with GATE_LINE) in gate: gate_whal1_run.out.
  RETAIL BUG recorded in README (FIGHTING_HERO line unreachable, 0x00F24958).
- Next: retries 0x00D95910 (holds_00d95910.md), 0x00DBE890, 0x007A4660 with Nymph findings.

## MC2b final, 2026-12-19 (after the 08:25 resume)
GATES_PASS and reported, all accepted and queued by main: MC2_ET_1 (landed 7e5c4798a2), MC2_NY_1 (aff44cca7d), MC2_WHAL_1 (0c23cb7fd6, 0x00F22D80),
MC2_GETNAME_1 (a4f89dcf98, rule 3 pilot slot 19, home 0x004AA8B0), MC2_WB_1 (348e0450be, 0x00DBE890 off hold: donor `if (false) {} else for` head).
Holds left (FABLE_HOLDS.tsv): 0x007A4660 (7 attempts; residue = one lea at the object-loop OnHit), 0x00D95910 (13 attempts; ebp constant hoist).
0x004FFF1A is not a function start. p7_inflight/MC2.txt is empty. Gate trees deleted. Kit builders added: tools/mkkit_whal1.py, mkkit_getname1.py, mkkit_wb1.py;
try scripts ja/try.sh, wa2/try.sh. RETAIL BUG reported: 0x00F24958 (FIGHTING_HERO line unreachable).
Lesson worth keeping: before any hold on a script function, dump the FableWin donor and grep for `xor reg,reg; je` at loop heads; and CScriptDef.h needs
FABLE_RETAIL_SUSPENDABLE_PROCESS + FABLE_RETAIL_DEF_CLASS_BASE + FABLE_RETAIL_CDEFSTRINGTABLE or cl hangs in the front end.
