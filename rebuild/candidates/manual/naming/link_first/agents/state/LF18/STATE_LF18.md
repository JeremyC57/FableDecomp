# STATE_LF18 (link-first group 1 collisions, successor of LF17)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessor: $S/p9_lf17/STATE_LF17.md (last RESUME POINT).
Env $S/p9_lf18.env (prefix LF18_, INFLIGHT $S/p7_inflight/LF1.txt). Kits $S/p9_lf3/kits; build p9_lf10/tools/build_kits.sh 3 via lf5lock; gate p9_lf15/tools/gate_kits.sh 3.
Tools: p9_lf17/tools (try.sh, clerr.sh, curbind.py, pdblines.py), p9_lf16/tools.
## Log
- start: LF1.txt backup p9_lf18/LF1.bak.start. B_RTREEDTOR_15 landed 404582f049; census delta running (no 6b until main posts done).
- RFTRAITS_1 landed 7ab2d96434: its 3 LF1 lines cleared. RTREECALLEE_2 queued (lands after the delta): keep its 3 lines.
- RTREECALLEE_3: LF1 +007223d0 (~CTCHeroMorph, joins the kit).
- RTREECALLEE_3: +0x007223D0 (~CTCHeroMorph): row-local CRetailTree_erase0071f8f0 -> std::map<CCharString, pair<long,CDateAndTime> > CustomToBankIndex (Ego_r name) + FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY; RELOCATION_MATCH; COMDAT_CMP.tsv (kit dir) all IDENTICAL; HAND_ADD +1; META rows_count 4 + notes. Built at bc70f251be: 4 rows, LEFT 0, hpcheck OK. Probes p9_lf18/rc (alt/ = plain form without DECL_ONLY, also RELOCATION_MATCH).
- c1.sh (p9_lf18/c1.log) waits for `touch p9_lf18/GO_GATES` (after main's delta FINAL_OK), rebuilds, hpcheck, gates.
- Finding: 0x00720130 (?Detach_0071f8f0@CTCCarryable / CTCCarryable_OnKill row) is byte-identical to ?clear@?$_Rb_tree<CCharString,pair<const CCharString,pair<long,CDateAndTime>>> (51 bytes): follow-up respell.
- Scope note sent to main (~20:45): LF18_PTRAITS_1 (0x0046BA4B -> ?TransferBinaryIn@?$CPersistTraits@VCMusicSetEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCMusicSetEntry@@@Z, FableWin + Ego_d carved; run: GFSerialiseVectorBinaryIn<CMusicSetEntry> 0x0046B9B0 before, erase<vector<CMusicSetEntry>> after; binder 0x0046B9B0 retype) + new header engine/CMusicSetEntry.h (main commits alone). Probes p9_lf18/pt: p1.cpp (shared-header form, RELOCATION_MATCH first try), b0.cpp (binder retype, RELOCATION_MATCH, leaf bytes = HEAD). Proot header p9_lf18/proot/rebuild/include/engine/CMusicSetEntry.h. WAITING for main's approval.
- Next same-form family: 0x004E9D34 / 0x004E9E0B = CPersistTraits<NParticleAttachment::CParticleAttachmentInfo> TransferBinaryOut/In (run ends resize<vector<CParticleAttachmentInfo>> 0x004E9F47; layout = CMusicEntry's). Binders 0x004E9CE8 / 0x004E9D71 (misnamed GFSerialise <CMusicEntry> pick-any); 0x004E9D71 also calls one-arg resize 0x004E9F20 (spelled CMusicEntry) -> 5-6 rows.
- Held/skipped (sent to main): 0x006F19A0/0x006F2350 (callee 0x006EFC30 = _M_erase map<ulong, CombatDialogueManager::TSpeechGroupInfo>; no classic/member-run witness), 0x0056A320/0x0056A5C0 (callee 0x00569A80 DownloadedClanScoreboard tree; stand-in neighbours), @ilog@4 libvorbis statics (needs a ruling: `static`).
- PTRAITS_1 checks sent to main (4 rows: 0046ba4b, 00466c8e selves; 0046b9b0, 00466beb binder retypes; CSoundDef.h opt-in for CMusicSetEntry, no new header). LF1 +4.
- main: PTRAITS_1 approved at 4 rows (basis = caller chains, README). CALLEE_3: minimal port kept; full CTCHeroMorph.h move logged as follow-up (META notes) after respells of 0x004B8050 / 0x005B26E9. Gate both only after main's GO_GATES. Holds: 0x006F19A0 pair, @ilog@4. Next cheap work: A-side clear() rows (0x00720130, 0x0079F070, 0x00566BA0) in B_RTREECLEAR_2 form (528875603a) -- send main a short note first.
- PTRAITS_1 kit dir p9_lf3/kits/LF18_PTRAITS_1 (src 4, KIT 2 X_self, HAND_ADD 2 binders, META). b2.sh build -> p9_lf18/b2.log. Tool: p9_lf18/tools/c13lines.py (Ego_r C13 line records).
- STABFINISH_1 (0x0087E840 -> ?FinishAction@CCreatureAction_StabbedToDeath@@UAEXXZ, RTTI slot 4 + Ego_r/FableWin; shared virtual model; HAND 00694430 binding). Main confirmed known form. Kit p9_lf3/kits/LF18_STABFINISH_1; LF1 +1. c3.sh builds now, gates after c2 + GO_GATES.
- GO_GATES touched by main (delta FINAL_OK 1fe1e5c776); chains c1 -> c2 -> c3 gating.
- 21:39 RTREECALLEE_3 GATES_PASS at 1fe1e5c776 (built bb37a1a7a1), 4 rows, 6b 6/6 identical, REPORTED.
- 21:50 PTRAITS_1 GATES_PASS at b8e6951634, 4 rows, 2 moves, REPORTED.
- 22:00 STABFINISH_1 GATES_PASS (built 0bf9b0aeba), 1 row, 1 move, REPORTED.
## RESUME POINT (LF18, ~22:00)
Kits (all reported to main; clear their LF1 lines when main says each landed):
- LF17_RTREECALLEE_3: GATES_PASS, queued (behind CX1_CODASNPHDR_1). LF1: 0071f8f0 007208e0 00720e80 007223d0.
- LF18_PTRAITS_1: GATES_PASS (b8e6951634), 4 rows. LF1: 0046ba4b 00466c8e 0046b9b0 00466beb.
- LF18_STABFINISH_1: GATES_PASS (0bf9b0aeba), 1 row. LF1: 0087e840.
- LF17_RTREECALLEE_2: queued by main (lands first); LF1 00527860 00528ca0 00529d20 stay until main says landed.
Next:
- After PTRAITS_1 lands: send main a note for the CParticleAttachmentInfo family (0x004E9D34 Out / 0x004E9E0B In -> CPersistTraits<NParticleAttachment::CParticleAttachmentInfo>, FableWin both + Ego_r Out; binders 0x004E9CE8 / 0x004E9D71 misnamed GFSerialise<CMusicEntry> pick-any; 0x004E9D71 also calls one-arg resize 0x004E9F20; 0x004E9CBA TransferBinary stand-in binds unresolved spellings -> LEFT). Not pre-approved.
- Def::Transfer pair 0x004DE772 / 0x004E39A2 (?Transfer@S; slot 18 of CBoastingPodiumDef 0x0123BF0C / CWaspQueenBattleDef 0x01242DD4; PDB ?Transfer@C..Def@@UAEXAAVCPersistContext@@@Z in Ego_r+FableWin; members HeroOnPodiumRadius +0x28 float / NumFramesPauseBetweenAttacks +0x3C long): needs headers (only _quarantine exists) -> scope note first.
- Holds (main): 0x006F19A0 pair, @ilog@4, 0x0056A320 pair; clear() rows 0x00720130/0x0079F070/0x00566BA0 are CX1-owned (passed to CX1).
- Follow-ups logged: CTCHeroMorph.h full move after 0x004B8050 / 0x005B26E9 respells; CPersistTraits header-body pick-any family; 0x00720130 clear (CX1).
Chains: none running (c1/c2/c3 done). Kit build trees: delete codex_review/kits/<kit> work only after landing.
- RTREECALLEE_3 landed e95520703d; LF1 lines cleared. PTRAITS_1 landing, STABFINISH_1 queued. Tools ff0cbbac5e (funclet grading): re-sync worktree before next gate.
- KEYPRESSED_1 (0x0041E10D -> ?IsKeyPressed@CManager@NUISystem@@QAE_NW4EUsedKeys@12@@Z): kit p9_lf3/kits/LF18_KEYPRESSED_1, LF1 +1, scope note sent; b4.sh builds; gate on main's OK.
- 22:12 KEYPRESSED_1 GATES_PASS at e282e1f612 (1 row, 0 moves; README has SHIP_LOCALMODEL_OK items), REPORTED.
## RESUME POINT (LF18 hand-back, ~22:15) -- supersedes the earlier block
Kits:
- LF17_RTREECALLEE_3: landed e95520703d (LF1 cleared).
- LF18_PTRAITS_1 (4 rows): GATES_PASS b8e6951634, landing (main). LF1: 0046ba4b 00466c8e 0046b9b0 00466beb -> clear when main says landed.
- LF18_STABFINISH_1 (1 row): GATES_PASS 0bf9b0aeba, queued. LF1: 0087e840.
- LF18_KEYPRESSED_1 (1 row): GATES_PASS e282e1f612, reported (main approved form; ship with SHIP_LOCALMODEL_OK). LF1: 0041e10d.
- LF17_RTREECALLEE_2: queued by main; LF1 00527860 00528ca0 00529d20 until main says landed.
Next for a successor:
1. After PTRAITS_1 lands: note to main for CParticleAttachmentInfo family (see earlier entry: 0x004E9D34 / 0x004E9E0B selves; binders 0x004E9CE8 / 0x004E9D71 misnamed GFSerialise<CMusicEntry> pick-any; 0x004E9D71's one-arg resize 0x004E9F20; 0x004E9CBA LEFT). Layouts of CMusicEntry and CParticleAttachmentInfo identical (ulong/long, CDefString, float, bool) -> caller chains needed as basis (main's PTRAITS ruling).
2. Def::Transfer pair 0x004DE772 / 0x004E39A2: scope note first (headers only in _quarantine; family spelled <Class>_Methods).
3. Remaining two.tsv: mostly stand-in template helpers (SwapKeyedRecord, Dest_val, FindInTreeRange, tree iterator ++ "SetMiniMapRegionExitTextOffsetX", etc.) needing per-address type identification from callers.
Tools: p9_lf18/tools (try.sh, clerr.sh, curbind.py, callers.py, hpcheck.py, mkproot.sh, c13lines.py = Ego_r C13 line reader). No chains running.
- PTRAITS_1 landed f7f15461ca, STABFINISH_1 landed 9a13267aa3: LF1 cleared. KEYPRESSED_1 shipped (SHIP_LOCALMODEL_OK). Open collision left alone: 0x00765CC0 / 0x00768FA0 ??0CObjectAugmentationSoundSet (FableWin has one default ctor; no second name to prove).
- RTREECALLEE_2 landed dace2126fc: LF1 cleared. Correction owed: PTRAITS README/rows cite FableWin 0x019D7F16 / 0x019C68A8 (value-returning overloads); the void reference-form procs are 0x019D7F57 / 0x019C68E9 (comment fix follow-up); first scope note's 'Ego_d carved' should read Ego_r obj proc list.
- 22:30 PTRAITS_2 (CParticleAttachmentInfo) note sent: rows 0x004E9CE8, 0x004E9D34, 0x004E9D71, 0x004E9E0B, 0x004E9F20 (all CMusicEntry-spelled, twins 0x0046B422/46E/4AB/545/65A). Evidence: Out differs WriteULONG (CMusicEntry::ID ulong) vs WriteSLONG (ParticleIndex long); chain CParticleAttacherDef::Transfer 0x004E9CAA (vt 0x01242364 slot 18) +0x28 ParticlesToAttach -> 0x004E9CBA -> GFSerialise. TransferBinaryIn void form = FableWin only (one PDB). 0x004E9CBA stand-in binder LEFT (or 6th row). Also fold PTRAITS_1 FableWin address comment fix (void procs 0x019D7F57 / 0x019C68E9). WAITING for main's OK. Tool p9_lf18/tools/identscan.py.
- disk: removed _work/gate trees of landed CALLEE_3/PTRAITS_1/STABFINISH_1 and p9_lf18/try probes.
- main APPROVED LF18_PTRAITS_2 at 5 rows (0x004E9CE8, 0x004E9D34, 0x004E9D71, 0x004E9E0B, 0x004E9F20), 0x004E9CBA LEFT (+ follow-up line: retype 0x004E9CBA). Basis: element-run rule with the stronger witness (chain to Ego_r ParticlesToAttach +0x28; WriteSLONG vs WriteULONG = long ParticleIndex vs ulong ID). TransferBinaryIn reference form = FableWin only: proven, no descriptive line, README notes "one PDB (FableWin)". Check resize(n) spelling against the PDB string. Linkage: family strong form; header-body pick-any homes = family follow-up. Fold PTRAITS_1 comment fix (FableWin void procs 0x019D7F57 / 0x019C68E9; landed rows 0x0046BA4B / 0x00466C8E cite 0x019D7F16 / 0x019C68A8) -- that adds those two rows as comment-only edits (check the build tool accepts a comment-only row; else leave to a later kit and say so). Run reserved.py before building. Correction (a) needs no reword (EXTRA_RULES cites PTRAITS_1 only). NOT STARTED: LF18 handed back (context). Successor: write the 5 sources on shared headers (CPersistTraits.h, CMemoryDataInputStream.h, CDataOutputStream.h, a CParticleAttachmentInfo model: grep for an existing definition first, e.g. engine/CTCParticleAttachmentTracker.h / CParticleAttacherDef), probe each with try.sh (RELOCATION_MATCH), add LF1 lines, KIT.tsv 5 X_self, HAND_ADD for 0x004E9D71 -> 0x004E9E0B / 0x004E9F20 and 0x004E9CE8 -> 0x004E9D34 bindings, META (basis caller chain), build, hpcheck, gate.
