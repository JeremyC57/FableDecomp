# STATE_LF19 (link-first group 1 collisions, successor of LF18)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessor: $S/p9_lf18/STATE_LF18.md (last RESUME POINT).
Env $S/p9_lf19.env (prefix LF19_, INFLIGHT $S/p7_inflight/LF1.txt). Kits $S/p9_lf3/kits; build p9_lf10/tools/build_kits.sh 3 via lf5lock; gate p9_lf15/tools/gate_kits.sh 3.
Tools: p9_lf19/tools (copied from p9_lf18/tools, paths fixed).
## Log
- start: LF1.txt backup p9_lf19/LF1.bak.start. KEYPRESSED_1 queued (LF1 0041e10d stays until main says landed).
- KEYPRESSED_1 landed e4dc964849: LF1 0041e10d cleared.
- PTRAITS_2 started (kit p9_lf3/kits/LF18_PTRAITS_2): LF1 +7 (5 selves + comment-fold 0046ba4b 00466c8e). reserved.py free (P3 env), no pause hits, no exact-spelling binders beyond selves (census grep).
- PTRAITS_2: 5 selves probed RELOCATION_MATCH (p9_lf19/pt, pragmas after includes to avoid /Os ??0CDefString NEQ copy); header opt-in FABLE_RETAIL_CPARTICLEATTACHMENTINFO_CTOR (hdr/LF18_CParticleAttacherDef.patch); comment fold only 0046ba4b (00466c8e cites no FableWin address; LF1 line dropped). b1.sh building.
- b1 build #1: 9 differ (moved __LINE__ assert) -> pinned _AT(22); 0046ba4b comment-only row reverted by respell_batch (LEFT) -> fold dropped, follow-up; MOVES_ADD 4 split_unknown->split_fixable (tracker check). Rebuild #2 running.
- 22:5x PTRAITS_2 build #2 OK at bab796b469: 5 rows, 0 LEFT, 3 differ (own opt-in rows), hpcheck OK. c1.sh gating.
- 23:0x scope note DEFTRANSFER_1 sent (0x004DE772/0x004E39A2; probes dt/ RELOCATION_MATCH; headers in proot engine/CBoastingPodiumDef.h, CWaspQueenBattleDef.h). WAITING main.
- main: DEFTRANSFER_1 approved option (b), headers committed c168363c35 (build at/after). Follow-up: stale self_symbols lines 0x004DDB66/0x004DEC1C. OWNER: report PTRAITS_2 after gate then WAIT for main (pause/continue) before anything else.
## RESUME POINT (LF19, ~23:10)
- LF18_PTRAITS_2 (5 rows 004e9ce8 004e9d34 004e9d71 004e9e0b 004e9f20; hdr patch p9_lf3/hdr/LF18_CParticleAttacherDef.patch; MOVES_ADD 4): gating via c1.sh (log p9_lf19/c1.log). LF1 lines: the 5 selves.
- LF19_DEFTRANSFER_1: approved (b); headers committed c168363c35. Sources ready in p9_lf19/dt/004de772.cpp, 004e39a2.cpp (probes RELOCATION_MATCH). NOT started (owner: wait for main's continue/pause after PTRAITS_2 report). Kit to make: p9_lf3/kits/LF19_DEFTRANSFER_1 (KIT 2 X_self -> ?Transfer@CBoastingPodiumDef@@UAEXAAVCPersistContext@@@Z / ?Transfer@CWaspQueenBattleDef@@UAEXAAVCPersistContext@@@Z; no HAND, no binders; LF1 +2).
- Follow-ups: PTRAITS_1 comment fix (0x0046BA4B cites 0x019D7F16, should be 0x019D7F57; build tool refuses comment-only rows); retype 0x004E9CBA as TransferVector<CParticleAttachmentInfo>; stale self_symbols lines 0x004DDB66/0x004DEC1C (?Transfer@S).
- two.tsv survey: remaining tree-dtor pairs are all held (LF16: unproven-type callees / fail check 1); remaining others are stand-in template helpers (list in this log's survey) needing caller type identification.
- main: continue (CX1k paused). DEFTRANSFER_1 kit p9_lf3/kits/LF19_DEFTRANSFER_1, LF1 +2, b2.sh queued (waits lf5lock behind PTRAITS_2 gate).
- 22:50 PTRAITS_2 GATES_PASS at d6f3f5714d (5 rows, 4 moves), REPORTED.
- DEFTRANSFER_1 built at 2c714b852f: 2 rows, 2 predicted moves matching, 0 LEFT, hpcheck OK; c2.sh gating.
- main: PTRAITS_2 shipped (queued behind CX1's last two). Follow-ups in STATE: PTRAITS_1 comment fix (0x0046BA4B 0x019D7F16->0x019D7F57), 0x004E9CBA retype -> TransferVector<CParticleAttachmentInfo>. LF1 5 lines stay until landed.
- DEFSTRICMP_1 (0x006AEB10 -> ?EqualsCaseInsensitive@CDefString@@QBE_NABVCCharString@@@Z FableWin one-PDB; caller retype 0x008953A0 from ??8CDefString@N_006aeb10@@ unresolved): probes eq/ RELOCATION_MATCH; kit p9_lf3/kits/LF19_DEFSTRICMP_1, LF1 +2; b3.sh building; scope note sent; gate after main OK.
- 22:53 DEFTRANSFER_1 GATES_PASS at 77f3563aa3 (2 rows, 2 moves), REPORTED. main approved DEFSTRICMP_1 (a) with README wording (3 points, SHIP_LOCALMODEL_OK, namespace spelling retired; follow-up port to CDefString.h via opt-in).
- main: DEFTRANSFER_1 shipped/queued after CODAREL_1, PTRAITS_2.
- 22:56 DEFSTRICMP_1 GATES_PASS at 937fbf2cc4 (2 rows, 1 move), REPORTED. LF1: 006aeb10 008953a0.
- Survey (two.tsv): _Fill_n_v12 0x00466F54/0x00467445 has 3rd identical body 0x0046BD11 (CBrainUpdateZone/CBrainBehaviour/CMusicSetEntry 12-byte; no PDB names for STLport fill_n) -> left for main.
- ELEM20 family: 0x0046ACCE = vector<CSoundBankEntry>::resize(n,const&) (binder 0x0046ACA8 already binds exact STLport spelling ...QAEXIABVCSoundBankEntry@@@Z), callees erase 0x0046AD17 (alloc form OK) / _M_fill_insert 0x0046AD59 (no-alloc self; binds _M_insert_overflow 0x0046AECC no-alloc + uninitialized_fill_n 0x0046AEAA). 0x005C2A13 = vector<NInventory::CItem>::resize(n,const&), callees erase 0x005C1ECC (alloc OK) / 0x005C2831 stand-in CItemVector::_M_fill_insert (its insert_overflow 0x005C276C alloc-form IAEX). Binders of 0x005C2A13: 0x005C2AA9 resize(n) (no-alloc self, binder 0x005C2AD8) and 0x005C2A5C = ?Resize@?$CPersistContext_TransferableVector@VCItem@NInventory@@@@EAEXJ@Z (vt 0x01253CA4 slot 1, both PDBs). PDB resize spellings are by-value (FableWin/Ego_r) -> STLport const& names are std basis.
- main: DEFSTRICMP_1 shipped. HELD: _Fill_n_v12 0x00466F54/0x00467445 (+0x0046BD11) -- third body goes to main, no PDB name for STLport fill_n. ELEM20: scope note before build (smallest closure, never raise net unresolved).
- DEFSTRICMP_1 REWORK (b): CDefString.h opt-in FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE (hdr/LF19_CDefString.patch); both rows on shared headers, re-probed RELOCATION_MATCH (eq/*b.cpp); rebuild+gate bc3.sh -> c3.log.
- main APPROVED ELEM20RESIZE_1 (6 rows: 0046acce 0046ad59 0046aecc 005c2a13 005c2831 005c2a5c; LEFT 005c2aa9). STLport spellings not in PDB sets -> DESCRIPTIVE lines (basis one-source:caller-binding or element evidence). Follow-ups: 005c2aa9+005c2ad8 alloc-less model; non-template uninitialized_fill_n binding (0046ad59).
- PTRAITS_2 landed 41d8cc1125: LF1 5 lines cleared.
- ELEM20 probes: rows 0046acce + 005c2a13 RELOCATION_MATCH on fable_containers.h (e20/).
- ELEM20 row 005c2a5c RELOCATION_MATCH (needs CITEM_TRANSFERIN opt-in for implicit ~CItem).
- DEFTRANSFER_1 landed 2be409608c: LF1 cleared. ELEM20: row 3 DIFFER 190v250 on shared header -> proposed 3-row kit (0046acce 005c2a13 005c2a5c); rows 2/3/5 follow-up; LF1 lines for them dropped.
- ELEM20RESIZE_1 3-row kit (approved (a)): p9_lf3/kits/LF19_ELEM20RESIZE_1 (DESCRIPTIVE.add + POST_BUILD.sh), bc4.sh build+gate -> b4.log/c4.log. Follow-up (HOLD until main schedules header batch): callee kit 0046ad59/0046aecc/005c2831 via new guarded STLport opt-ins in fable_containers.h.
- NEXT CANDIDATE (surveyed, not started): ?SetData@T@@ pair 0x004193A0 / 0x0041940C = boost::scoped_ptr<CPlayerManager>::reset / scoped_ptr<CDisplayEngine>::reset
  (FableWin one-PDB names 0x018AA0A1 / 0x018AA30C; FableWin order PlayerManager, GamePlayerInterface, World, DisplayEngine = retail 0x004193A0, 0x004193C4 (landed boost name), 0x004193E8 (landed boost name), 0x0041940C;
  callers' members: CMainGameComponent +0x1C PPlayerManager / +0x28 PDisplayEngine (Ego_r scoped_ptr<...> at 28 / 40)).
  Binders on unresolved global-namespace spellings ?reset@?$scoped_ptr@VCPlayerManager@@@@... : 0x0041732A InitPlayerManager, 0x00417418 InitDisplayEngine (local scoped_ptr templates; must move to boost/scoped_ptr.h, e.g. FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30 decl form; a local boost:: wrapper would be a new local model). Model selves on 0x004193E8 (FABLE_RETAIL_SCOPED_PTR + _RESET, explicit instantiation). Needs a scope note (4 rows).
- 23:14 DEFSTRICMP_1 (rework b) GATES_PASS at 2be409608c (2 rows + CDefString.h, 4b 3597 includers 2 differ kit rows only, 1 move). ELEM20 built (3 rows, 4 moves incl. erase rows 0046ad17/005c1ecc -> agree_std, 0 LEFT); gating c4.
- 23:2x ELEM20RESIZE_1 GATES_PASS at f75a1a3d8e (3 rows, 4 moves, 0 LEFT), README LEFT note rewritten post-gate, REPORTED.
## RESUME POINT (LF19 hand-back, ~23:30) -- supersedes earlier blocks
Kits (all GATES_PASS and reported; clear LF1 lines when main says each landed):
- LF18_PTRAITS_2: landed 41d8cc1125 (LF1 cleared).
- LF19_DEFTRANSFER_1: landed 2be409608c (LF1 cleared).
- LF19_DEFSTRICMP_1 (shared-header rework, CDefString.h opt-in FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE; hdr p9_lf3/hdr/LF19_CDefString.patch): shipped, queued. LF1: 006aeb10 008953a0.
- LF19_ELEM20RESIZE_1 (0046acce 005c2a13 005c2a5c; DESCRIPTIVE.add + POST_BUILD.sh): GATES_PASS f75a1a3d8e, reported. LF1: 0046acce 005c2a13 005c2a5c.
Follow-ups (logged to main):
- PTRAITS_1 comment fix: 0x0046BA4B cites FableWin 0x019D7F16 (value overload) -> 0x019D7F57 (respell_batch refuses comment-only rows; fold into next kit touching 0x0046BA4B).
- Retype 0x004E9CBA as ??$TransferVector@VCParticleAttachmentInfo@NParticleAttachment@@@CPersistContext@@QAEXAAV?$vector@...@Z (one-arg release form) so its calls bind 0x004E9CE8 / 0x004E9D71.
- Stale self_symbols lines 0x004DDB66 / 0x004DEC1C (?Transfer@S@@).
- Port DEFSTRICMP done (b). 
- ELEM20 callee kit (HOLD for main's header batch): 0x0046AD59 / 0x0046AECC / 0x005C2831 allocator-form respells need new guarded STLport opt-ins (malloc allocate, forceinline uninit copy/fill); shared body DIFFER 190v250 on 0x0046AECC (probe p9_lf19/e20/0046aecc.cpp).
- 0x005C2AA9 + binder 0x005C2AD8 (allocator-less vector<CItem>); 0x0046AD59's non-template uninitialized_fill_n binding (0x0046AEAA).
Held: _Fill_n_v12 0x00466F54/0x00467445 (+3rd body 0x0046BD11; no PDB name) -- third body goes to main.
Next for a successor: scoped_ptr reset pair (see entry above; scope note first, 4 rows). Remaining two.tsv: mostly no-caller stand-in template helpers (Dest_val, FindInTreeRange, SwapKeyedRecord, std_list_*, DList_Init, SetMiniMapRegionExitTextOffsetX tree-iterator, pair _Cons_val) + caller-bearing: 005cc0cb/005d8417, 004e77b6/00594de2, 007fdb10/008e60d0, 0059326d/00593288, 00513500/006c2aa0, 004cbed0/004d04f0, 005f8d4d/005f8d82, 0076d6f0/0076d850 -- each needs caller type identification. 00c26670/00c37980 (vtable refs, CODA region) likely CX1's domain.
Tools: p9_lf19/tools (+ rttibases.py = RTTI base chain + slot 18). No chains running.
## FINAL (LF19 hand-back, ~23:40) -- supersedes earlier blocks
- DEFSTRICMP_1 landed 68f15dc065: LF1 006aeb10 008953a0 cleared. ELEM20RESIZE_1 shipped, queued.
- LF1 lines still held (clear when main says landed): ELEM20RESIZE_1 -> 0046acce 005c2a13 005c2a5c.
- SUCCESSOR'S FIRST ITEM: scoped_ptr reset pair. Selves 0x004193A0 -> ?reset@?$scoped_ptr@VCPlayerManager@@@boost@@QAEXPAVCPlayerManager@@@Z, 0x0041940C -> ?reset@?$scoped_ptr@VCDisplayEngine@@@boost@@QAEXPAVCDisplayEngine@@@Z
  (FableWin-only names 0x018AA0A1 / 0x018AA30C = one PDB, proven; FableWin order PlayerManager, GamePlayerInterface, World, DisplayEngine = retail 0x004193A0, 0x004193C4, 0x004193E8, 0x0041940C, the middle two landed with boost names; callers' members CMainGameComponent +0x1C PPlayerManager / +0x28 PDisplayEngine per Ego_r layout).
  Binders 0x0041732A InitPlayerManager and 0x00417418 InitDisplayEngine bind unresolved global ?reset@?$scoped_ptr@VC..@@@@ spellings through row-local scoped_ptr templates -> move both onto boost/scoped_ptr.h (no local boost:: wrapper: that is a new local model). Model the selves on 0x004193E8 (FABLE_RETAIL_SCOPED_PTR + _RESET, explicit instantiation). 4 rows; scope note to main first.
