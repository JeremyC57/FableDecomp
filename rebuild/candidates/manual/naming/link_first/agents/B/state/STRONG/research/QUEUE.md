# Kit queue of the three builders (main keeps this file; researchers read it, builders follow it). State 2026-12-22 06:20 UTC
Sheets: /opt/fable_lane/sr/sheets/<GROUP>/. Kit contents: KITPLAN.tsv and KITPLAN.rows.tsv beside this file. 20 to 30 rows per kit; a group that fails a pre-check comes out at once unless one line fixes it.
Before a kit: check STALE_ROWS.tsv beside this file.
Order after the queued kits: PROBE_ORDER.tsv beside this file (findings of the trial link of 2026-12-22 per kit; most strong duplicates first, as A asked).
Free since 2026-12-22 12:44 (NE2_LINK_1, b336fc28c0, has landed; start from the new header text): sheets HDR_MAPINDEX_3 HEROLOGBOOK TREEIT_INC (CHeroLogBook.h: nested classes open with FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS or FABLE_RETAIL_CHEROLOGBOOK_GIVENQUESTS), VECOVF_PTR, MINIMAPDATA. NE3_STL_1 (A, queued) edits stlport/fable_deque.h.
Rule: never run git in /home/user/FableDecomp, not even `git status` (index lock), and write no file there. Merge FullDecomp into your own tree before a new build. Rulings: /opt/fable_lane/sr/BUILD_NOTES.md (end of the file).
- B4: B_SH_RANGEHOMES_1 (early, A asked: LISTERASE + RANGEDESTROY + LIGHTNINGBRANCH + 0046ece7 0046ec57 0046ebe4 of HDR_TREE; with 00450a3c, free since 13:01), B_SH_SCALAR_READERS, B_SH_ABILITY, B_SH_SPLINEPOS_CTOR
- B6: B_SH_VECOVF_POD (28 rows, ready to build), B_SH_FIND_LONG (25 rows with 007b3760 and B_SH_PERCEIVERS_FIND, without SUBEVENT, which B7 has in B_STRONG_31), B_SH_SORT_SKELMORPH (27 rows: SORT_SKELMORPH, BLURRED_ATTITUDES, MEMBERDTOR), LHNETWORKLIB part 1, CTCCOMBAT_1 and CTCCOMBAT_2 (when A frees 007355f0). Out: B_COPYTATTOO_1 (00721f70 + 00768210; facts in /opt/fable_lane/p9_b6/B_COPYTATTOO_1/FACTS.txt)
- B7: B_GETSUBDEF_1 (whole, 24 rows; NE3_NR6_A has landed, start from its text; carries the table repair of 008c5a50, after B_SH_EFFECTSDEF_2; 25 rows, in its last pre-check), B_LINK_ROWBUGS_1 (A's rebuild/candidates/manual/naming/link_first/LINK_ROWBUGS.tsv: rows that name the wrong library function; without 004012ce 00401312), B_TIMESETEVENT_1 (00ca6f90 00cb0c10), B_STRONG_35 = MSGEVENT + CITEM + FIRSTTHING_0056D050 + GETALLTHINGS_004BAA50 + STRIKEEVENT + THINGLIST_004FE030, B_SH_ANIMEVENTS = ANIMEVENTS + HEAP_SCRIPT + THINGSHUFFLE + HEAP_THING + OVF_COIN, B_STRONG_34 with RING, 31 (with 005bfd5e, sheets INVSELECTED and INVENTORY_005BF482), 32, LIGHTNING, B_GETEVENT_2 (sheet GETEVENT_2: three units, two header opt-ins), B_ANIMFILTER_1 to _4 (sheet MODECTORS goes into _2; 00742da0 moves from _3 to _2)
NOTE 13:42: order after the claimed kits depends on A's list of open names (see BUILD_NOTES 13:42).
- 13:50: B_LINK_ROWBUGS_1 = 8 rows; 0092e7e0 0092e810 0092da20 -> B_LINK_ROWBUGS_2 (after GETSUBDEF_1; two tests include the .inl like the landed test of 0092e3e0, must be told to A). BODYPARTMESH takes 0086cc50 0086bb60 0086d740 with 0086bfb0 (trial sources in p9_b6/B_SKEL/dropped*); SORT_SKELMORPH = 24 rows.
- 13:58: B_SH_FIND_LONG = 21 rows; bribe deque group 007b3760 007b5400 007b5530 007b5560 + 007b4f70 007b5270 007b5030 = new sheet BRIBEDEQUE on stlport/fable_deque.h (trial sources p9_b6/k37/dropped). Builder hint (B6): a short ??_G copy (30 bytes, calls the dtor) can come out expanded when an anonymous-namespace helper holds a local object of the class (worked for 004ab170 with FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR, 00625160, 0067c520); mark the helper as scaffolding in source and README.
- landed: B_GETSUBDEF_1 39ebbb10a9 (13:48), B_SH_VECOVF_POD 52a9d820e7 (13:53). 51 landed.
- 14:02: comdat_cmp.py cannot read static functions (storage class 3): UnboundLocalError 'hit', shown by the gate as 'debt copy changed'. Told A. 00c174a0 waits for the fix in B_LINK_ROWBUGS_2 (with 0092e7e0 0092e810 0092da20); ROWBUGS_1 = 7 rows.

# ORDER 14:55 (A's LINK_OWN_NAMES.tsv: 317 rows ours; replaces everything not yet built above)
Sheets in sr/sheets/. Rows = edited rows. A kit agent takes his next line; if his column is empty he takes the first line of "free".
| Kit | Sheets | Rows | Who | State |
|---|---|---|---|---|
| B_SH_RANGEHOMES_1 | (fix of A's stop) | 19 | B4 | gate |
| B_SH_SCALAR_READERS | + LISTSIZE_1 (75 blocks) | 23 | B4 | next |
| B_TREEIT_1 | TREEIT_DEC, TREEIT_INC | 29 | B4 | |
| B_DSHOW_1 | DSHOW_SLOTS (grants given), VORBIS_ILOG2 | 22 | B4 | |
| B_VECCLEAR_1 | VECCLEAR_1 | 22 | B4 | |
| B_SH_SORT_SKELMORPH | - | 23 | B6 | building |
| B_LISTBASE_1 | LISTBASE_1 without the opinion half, LISTDTOR, home 0048ca60 | ~22 | B6 | |
| B_DTORHOMES_1 | VECCLEAR_2, DTOR_HOMES (48 blocks) | 33 | B6 | |
| B_FORWARD_1 | FWD_GAME, FWD_LIGHTNING (after RANGEHOMES_1), LIBPK_REGIONKEY / SEGMENTREADER / SEQUENCETRACK | 27 | B6 | |
| B_TREE_ERASE_1 | TREE_ERASE_1 + 005797fa | 22 | B7 | building |
| B_OWN_1 | OWNNAMES_SINGLETON, CTXDEF_PAIR (61 blocks) | 22 | B7 | trials match |
| B_TREE_ERASE_3 | 0042fe07 00430046 004301f3 + nine definers + 004e35d4 004e4108 (sheet PRIMITIVEHANDLE_DTOR) + 004308f0 | 15 | B7 | ready |
| B_TREE_ERASE_2 | TREE_ERASE_2, TREE_ERASE_4 without 005794c3 | 26 | B7 | |
| B_DEFDTOR_1 | DEFDTOR_1, DEFDTOR_2 | ~30 | B7 | |
| B_TREEITER_1 | TREEITER_1 | 26 | B4 | |
| B_TREE_BOUNDS_1 | TREE_BOUNDS, TREE_BOUNDS_2 (10 rows; the name of 00513420 in TREE_BOUNDS was corrected 15:10, read the sheet again) | 31 | B6 | |
| B_SCRIPT_SLOTS_1 | SCRIPT_SLOTS (grants given) | 21 | B7, waits for the owner (class tables without type descriptors) | |
| B_OWN_2 | MAPCTOR_3, SHORT_HOMES_29, 2 of CODA_DTORS | 17 | B7 | |
| B_DATAVALUES_1 | DATA_VALUES_1 without 009a25d0 and 006d7e10 | 27 | B4, after VECCLEAR_1 | |
| B_SH_TREEIT_2 | eight ++ homes and their eight insert_unique callers | 16 | B4, after DATAVALUES_1 | |
| B_DATAVALUES_2 | DATA_VALUES_2 (without the 14 text-only rows) + 009a25d0 (needs leafeq_per_offset.patch on FullDecomp) + 006d7e10 with FIND_POINTER_PAIR | ~25 | B4, after TREEITER_1 | |
| B_CALLTARGETS_1 | CALL_TARGETS_1 (without 005359a0; 0074b770 from alt/, no header edit) + EXPLOSION_2 + CARRAYUSHORT_COPY (2) + home 0074fae0 with 0074f900 | ~24 | free, second | |
| B_CALLTARGETS_2 | THING_PEEKWORLD (8) + HOLYSITE + POINTER_OWNERS + QUESTBOAST_COPY (1) | ~20 | free, third | |
| B_PRIMHANDLE_1 | PRIMITIVEHANDLE_DTOR (ten rows, header opt-in) + twelve rows of PRIMITIVEHANDLE_LOCAL_2 with the extra virtual (00bdfd80 goes with B_DELDTOR_3); all drafts compiled and match; 0041c4a0 stays strong | 12 now, 10 wait for the owner (class-table check) | B7, after B_TREE_ERASE_3 | |
| B_PRIMHANDLE_2 | PRIMITIVEHANDLE_LOCAL src/ (23 rows, wrong code) + 00839940 (CIVCountedPointer.h opt-in) + 009c8890 (double Delete); all drafts compiled and match | 25 | B7, after B_PRIMHANDLE_1 | |
| B_TREE_BOUNDS_2 | TREE_BOUNDS_3 (6) + ERASEKEY_SCAN (6): wrong code in linked copies, urgent | 12 | B6, after B_DELDTOR_1 | |
| B_ERASEKEY_GUARD (edits fable_map.h: after B_TREE_ERASE_3 has landed) | #error in the shared tree header for ERASE_KEY without _POSTINC / _DECL_ONLY / _UNUSED; the seven harmless rows (00990430 005bab9d 009d5bf0 0098eff0 0098eb20 00639250 00734320) take _UNUSED with one comment line; SAMEOBJ.tsv; one GOTCHAS line; README: every ERASE_KEY row and test compiles, a row without the way out stops (A, 17:28) | 7 | B6, after B_TREE_BOUNDS_2 has LANDED | |
| B_OWN_3 | OWNNAMES_PLAIN, GUILDSEAL_QUEUE, FILTER_SHOTFIRED, ROUGHAREA_BIND3, LIBPK_RETURNEVENT, REPEATEDMESH, VORBIS_PACKCOMMENT | ~27 | free | |
| B_SOUNDPARAMS_1 | given to A (NE3) 22nd 18:55 with the sheet | 0 | A | |
| B_SALREVERB_1 | SALREVERB (10 rows, header opt-ins claimed; 00c6ac50 in written form) | 11 | B4 | |
| B_REVERB_1 | REVERB_DSPMODULE (with 00c77650 00c77590 00c77470; claimed) | 29 | free | |
| B_DELDTOR_1 | nine rows with a table verdict OK or HEAD: 00415d10 00419300 004174f1 0044c3ee 0067c2f0 0067c330 0067c350 0067f570 00678760 | 9 | B6 | |
| B_DELDTOR_3 | the 18 held rows + 00be65a0 00be8dc0 00be63f0 00be8db0 00be5ca0; after GEN5 has landed the 14 HIT_1 slots and 00bdf6d0; no VT_ACCEPT line before the owner decides on VT_QUESTION.md + 009d8180 009d80a0; five rows on the owner list: 009d61f0 00d1fa00 00d85b40 00d9f6c0 00d408b0 | 25 | B6, waits | |
| B_DELDTOR_2 | OWNNAMES_DELDTOR_2 without 00a3e290 00a3f9c0 00a3f9e0 00a3ef00 (A, GEN5) + SET_EWEAPONCLASS (00739760, 00453e1a) + its definers + 005f9f14 005f9f37 005f4b30 005f64dd 0064db2b 00594be8 00594c10 | ~14 | B6 | |
| B_STLHOMES_1 | STLHOMES_1, LIST_EHEROABILITY_CLEAR, LIPSYNC_DELETEDATA, PAIR_CCHARSTRING_DTOR, MEMBERDTOR, DESTROY_PAIR_1 | 24 | B7 (21 + blocks) | |
| B_VECMEMBERS_1 | VEC_MEMBERS_27 (27 blocks; 00448380 and 00454b4c first) | 22 | B7 | |
| B_IPTR_1 | IPTR_CTORS, MEMBERHOMES_1, SPOTADDITION_DTOR | 25 | free | |
| B_FILLN_1 | FILL_N, COMBATACTION_VEC, CLOTHINGSUITPART_FIND, VECMEMBERS, SORT_MORPHENTRY | ~25 | free | |
| B_RESIZE_1 | HDR_VECRESIZE, EXPERIENCESPEND_RESIZE, APPEARANCEENTRY_RESIZE, VERTEXBLEND2_ERASE, SORT_PARTICLEVEC | split if over 30 | free | |
- Waits: SAL_SYSMIXERCTRL (9) for NE3_NR6_D; 005794c3 for TREE_BUILDING.
- Set aside until the list is done: STRONG_35/34/31/32, SH_ANIMEVENTS, LIGHTNING, GETEVENT_2, ANIMFILTER_1-4, SH_ABILITY, SPLINEPOS_CTOR, LHNETWORKLIB, CTCCOMBAT, BRIBEDEQUE, BODYPARTMESH, GetSubDef<CCreatureDef>.
- Replaced sheets, do not build: TREEITER_2, TREE_SCOREBOARD, TREE_MEMBERS_1, TREE_BUILDING_FIND, SCREENEFFECT_SET, CBASELIST, ctxdef, VILLAGE_LISTDTOR, MEMBERDTOR, GLOBALDEF_DTORS, OPINIONDEED_DTORS, CAMEVENT_DTOR (rows of A's list).
- 55 of 56 finished kits have landed.
- For the next message to A: 004c3760 and 00a2adc0 share a find name (A holds both); callers 004bfe20 00a26c60 have strong local copies. Facts in sheets/TREE_BOUNDS_2.
- 15:08: all 317 rows of LINK_OWN_NAMES.tsv are placed: 311 in queued sheets, 0048ca60 in B_LISTBASE_1, 00594697 / 0092da20 / 0086c620 in kits, 009d2a40 009f9f70 00c10940 settled without an edit. Research is finished except TREE_BOUNDS_2 (two finds).
- 15:20: A accepts the proof for 00a2adc0; the README of the TREE_BOUNDS kit names the addresses (00a26ad0 allocates 0x7c, constructor 00a4ee10, node 0x1c in 00a2c4e0, Ego_r CAnimationData.Animations +0x1c). RANGEHOMES_1 queued by A (0b2ceba3b3).
- 15:58: LISTSIZE_1 back in B_VECCLEAR_1 (27), with DIFFCOPY_REF.tsv and the three tests A asked for.
- Side finding (B6, LISTBASE_1): bodies landed as ~list that are ~_List_base: 004db5bb 0053c9bc 0090b7d0 009c6730 009c67d0 00a16cb0. Later kit, with 006153c0 005fbd90 00936910 00936c70.
- 16:20: after B_VECCLEAR_1 has landed: small kit B_REFPAIRS_1 = 005bc080 005bc0a3 (B6 sources), 004da6f7 with FWD_LIGHTNING (B6), 00440bd0 0053cc6a (B7), with DIFFCOPY_REF.tsv. Six wrong ~list bodies are ours if we want them (after link-breaking rows).
- Follow-up from A, no hurry: engine/CBaseVideoRenderer.h: give its CAMEvent the destructor behind an opt-in, 00ca6370 and 00cb01b0 use it instead of local models (with the next kit that edits that header).
- PAIRS_2 (005b26e9 with four rows): A says yes, after B_VECCLEAR_1; joins B_REFPAIRS_1.
- 17:05: B_DATAVALUES_2 stays open until A has sent the result of calltargets.py over every landed row. 00827e40 is ours now (extern). README shows the new test of 00c36150. respell_batch_witness.patch is on FullDecomp (edb058a67d).
- 17:00 (22nd): CALL_TARGETS.tsv is settled (sheet CALL_TARGETS_1). 005359a0 goes with STLHOMES_1 (B7). A freed 0056cb40 0058301a 0074fae0: all in B_CALLTARGETS_1. 005794c3 calls its right target with B_TREE_ERASE_2 (own name later, TREE_BUILDING), 0076aae0 is in B_RESIZE_1. 00725b70 stays with A (NR5_C).
- 0074b770: the sheet's header.patch changes a member type for everyone and is inferred: use the alt/ draft.
- Sheet BLENDEDPARTICLE_HDR (15 rows, new header, all claimed): after the link-breaking kits.
- 17:00 (22nd): leafeq_per_offset.patch is merged on FullDecomp; B_DATAVALUES_2 is the first real gate run with it: keep its step 7d output in the kit's logs/ (A asks). Sixth column of LEAFEQ.tsv = hex offset of the relocation, __real@ constants only.
- 17:15 (22nd): 00475026 and 008ae380 (left out of B_TREE_BOUNDS_1) are settled in sheet TREE_BOUNDS_3 (6 rows, claimed): kit B_TREE_BOUNDS_2 = TREE_BOUNDS_3 + the rows of the ERASE_KEY-without-POSTINC scan (sheet ERASEKEY_SCAN, SR30).
- 17:10 (22nd): 00c73ea0 00c88890 go back into B_OWN_2 as out-of-line user-declared destructors with their real class names on the shared libpk header, no home change (A, 17:07: all three source forms give the same 7 bytes). README says the bytes do not show whether retail declared them.
- 17:35 (22nd): 00739760 is settled (sheet SET_EWEAPONCLASS, no header edit): goes into B_DELDTOR_2 with 00453e1a. 0045358b is ~set<EWeaponClass>, a 5-byte function no row covers (manifest-gaps.tsv). Later: 004549b2 needs its own name; its ??_G copy in 00739760 differs.
- 17:35 (22nd), from A: the played link takes only the home's definition of a name that has a home, so a differing copy hurts only where the name has no home (private per object). Such copies are worth repairing too.
- 17:58 (22nd): B_DSHOW_1 stopped at gate step 6 on 00a3bd00 (its table verdict loses one line). No accept line: B4 tries a smaller edit, else 00a3bd00 and 00caaac0 leave the kit. Cases for the owner: p9_b6/k42/VT_QUESTION.md, p9_b4/VT_QUESTION.md. Later: the five CTextureRenderer tables of 00a3bd00 hold __purecall where retail has CBaseRenderer functions.
- 18:00 (22nd): B_DSHOW_1 = 23 rows; 00a3bd00 and 00caaac0 are open (with the owner's list of VT_QUESTION.md).
- 18:02 (22nd): 00c73ea0 00c88890 are out of B_OWN_2 again: their table verdict changes only by the class name (libpk has no type descriptors), which would need an accept line. On the owner's list (p9_b7/VT_QUESTION.md). SALREVERB_1 will meet the same.
- Low priority: 005cacb9 keeps a 77-byte copy of erase(const key&) (home 005cc31b, 73 bytes).
- After 0041c4a0 has become pick-any: the 19 rows of PRIMITIVEHANDLE_LOCAL take equal/ (both copies equal the homes).
- 18:18 (22nd), from A: 00caefb0 is ??1CMediaPosition@@UAE@XZ by its own vendor-proof line (landed as ??1CAudioObjectBase00caefb0): in B_DSHOW_1 if not yet gated, else the next DirectShow kit.
- 18:25 (22nd): B_DSHOW_1 = 16 rows (with 00caefb0). B_DSHOW_2 (waits for the owner): 00ca7340 00ca73d0 00ca7a20 00caaf90 00cab750 00cabc60 (class-table verdict), 00ca7310 00caa410 (needed by them), 00a3bd00 00caaac0. Five have tables of multiple inheritance, which vtgate2 does not read: change 2 of the owner's question should cover them too (table found by its landed binding, every slot compared).
- 18:55 (22nd): owner said yes to the class-table changes; patch at A (agents/B/tools/vtcheck). B_DSHOW_2 is a class-model job (tables really wrong): sheet DSHOW_MODEL by SR30 first. B_DELDTOR_1 at A. B_DELDTOR_3 + 009bdc00 009bdc10 009bdc30 009d5d30.
- 19:05 (22nd): B_OWN_2 at A. B_PRIMHANDLE_1 19 rows; B_PRIMHANDLE_2 22 rows (after PRIMHANDLE_1 and the class-table patch landed; 0064e978 with VT_GONE -> 0041c500); 00c73ea0 00c88890 read OK, free for a later kit; SR29 on VT_CURES (4 rows), SR30 on DSHOW_MODEL.
- leads from A (Codex returns pass32/pass33 respell/, never landed; a landed caller binds the new name): 00807b70 remove_copy_if<CTargetPoint*...> (compare B_STRONG_30), 00991e10 ?DeleteData@?$CCountedPointer@VCLipSyncDataBank@@@@SIXPAX@Z (sheet LIPSYNC_DELETEDATA); no caller yet: 00c12940 00c133d0 00cd325f (last one is in VECCLEAR_1).
- 19:15 (22nd): B_SCRIPT_SLOTS_1 = 26 rows, all tables OK under the new check (cures 00cdff50 00d732a0 00e54990 00e57aa0; two header opt-ins claimed); builds after B_VECMEMBERS_1 landed and the check patch is on FullDecomp. B_PRIMHANDLE_2 = 23 rows (+00839940). Open of the 28: 00485d30 and SR29's four.
- 19:25 (22nd): B_VECCLEAR_1 = 22 rows; out: 00cd325f 00cd3d0b 00cd36df 00cd3dcd 00cbfb7d (cure: _M_insert_overflow of vector<float> / vector<C3DVector> first; Codex pass32/33 respell/ has a unit for 00cd325f). B_TREEITER_1 + 0056a370.
- 19:30 (22nd): class-table check is on FullDecomp (8d2fcbe635). Free to build: B_DELDTOR_3 (after GEN_HIT_0), B_SCRIPT_SLOTS_1 (after VECMEMBERS_1), B_PRIMHANDLE_2 (after PRIMHANDLE_1). A: 258 landed tables read wrong, list to be asked.
- 19:45 (22nd): **B_DSHOW_2** (B4, after B_DSHOW_1 landed): sheet DSHOW_MODEL; rows 00caaac0 00ca7a20 00caaf90 00cab750 00cabc60 00caa410 00ca7340 00ca73d0 00ca7310, parents 00ca6370 00ca9690 00a3b970, slot rows 00a3b5f0 00a3bdc0 00ca6080 00ca6620 00ca6a30 00ca7620 00ca77f0 00ca8420 00ca8590 00ca9ec0 00caa290, 00ca4f40 00cabe00. Out: 00a3bd00 (its CUnknown table has no emitter; asked A). Needs from A: 00a3bcd0, vendor_names.patch. Headers claimed.
- 19:45 (22nd): **B_VTCURES_1** (B7, after B_PRIMHANDLE_1 landed): sheet VT_CURES; 00b012e0 00b1dfd0 004dc737 00afb7c0 00af29c0 00af29d0 00b1db00 00b1ba10 00b1b810 00afe480 007f5070 (00b1ffc0 stays in PRIMHANDLE_1 with the sheet's text). Headers claimed.
- 19:55 (22nd), A: wrong tables of landed rows wait (the build writes 2,416 of 2,419 from the exe). Best use of B's time: B_DELDTOR_3, B_PRIMHANDLE_1 (real bug), B_VECCLEAR_1, rows in LINK_BREAKING_OPEN. Do not start on LINK_TABLES_OPEN.
- 20:00 (22nd): A merged vendor_names.patch; 00a3bcd0 landed as ?GetSetupData@CBaseFilter@@UAEPAU_AMOVIESETUP_FILTER@@XZ (c731a17288). B_DSHOW_2 waits only for B_DSHOW_1. Tables HEAD has and retail does not: kitplans/PHANTOM_TABLES.tsv (rows stay out; A brings one proposal to the owner if more turn up).
- 20:05 (22nd): link_first/LINK_OPEN_NOW.tsv (641 names) replaces LINK_BREAKING_OPEN; not to be prepared by hand until A's link agent has closed what the build can close and A splits the rest.
- 19:25 (22nd), B6: open, taken out of B_DELDTOR_2: 005f9f14 005f9f37 (homes, ~vector and _M_clear of vector<CDefPointer<const CHeroAbilityDef>>) with 005f4b30 005f64dd 0064db2b. The edit that makes the definers' copies equal the homes also changes reached helper copies without an address. Step 5: `005f4b30 no-home (reached) STOP NOADDR: ??$_Construct@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V1@@std@@YAX...`, the same for __uninitialized_copy, __uninitialized_fill_n and _M_insert_overflow of that type (005f64dd too); 0064db2b `NEQ debt changed: ?HasTC@CThing@@...`. Sources and KIT lines: p9_b6/k43/dropped.
- 20:25 (22nd): sheet B_LEFT92 (SR28): of our 92 unplanned claimed rows 39 are cured, 15 strong copies / shared names, 38 alias rows (home mostly right, callers bind another name); none stands in LINK_OPEN_NOW. New: IS_THING_ALIVE defined strongly in several objects (sheet IS_THING_ALIVE by SR29). 007786f0 runs a shortened copy of 00778610 (real wrong behaviour; cured by B_STRONG_31, so B_STRONG_31 comes right after B_PRIMHANDLE_1). 007a91a0 / 008258d0 have crossed names.
- B_STLHOMES_1: 004dd7ea is a second caller beside 004da6c8 and 004e1c5c. B_STRONG_31: 005bdec1's own name is not listed for respelling.
- 20:35 (22nd): A_INFLIGHT.txt = A's new list A_INFLIGHT_NOW (2,669 rows). Released to A: 48 rows (list in the claims file); B_IPTR_1 loses 00c1f540 00c350f0 00c35120 00c35160 00c35170. Asked to keep: 004549b2 00bbcf70 00bfbd80 00cabe00. A row neither in that list nor in LINK_OPEN_NOW may be claimed without asking.
- 20:40 (22nd): A: 004549b2 00bbcf70 00bfbd80 00cabe00 are B's. Build on HEAD's text: 00bbcf70 (GEN_HAND_1), 00bfbd80 (GEN_GDEL_2: CMovableResource slots 2, 3 declared only, bind 009d50f0 009d5100), 00cabe00 (NE3_NR6_D: calls 00cb12e0 00cb1540 by name).
- 20:55 (22nd): DirectShow (strmbase, renbase) belongs to B from now on (A). 00ca71e0 00ca7200 ours; 00ca4870 00ca7a10 may be taken on request. CSoundPlayParameters is NE3's entirely.
- 21:10 (22nd): 00ca7200 landed as Vendor-library row (7ae83602d5). B_DSHOW_2 waits only for B_DSHOW_1. A's queue is empty.
- 21:20 (22nd): B_STRONG_31 = 18 rows (no header edit), B_STRONG_31B = 18 (OBJECTMAP SUBEVENT INVENTORY_005BF482; opt-in in fable_containers.h claimed), B_STLHOMES_1 = 19.
- 21:35 (22nd): B_TREE_ERASE_3 shipped (2d148137bf). B_THINGALIVE_1 (sheet IS_THING_ALIVE, 12 rows, header claimed) -> B6 after B_DELDTOR_3. B_DELDTOR_3 = 25 rows. 008258d0: take out of HDR_OVERFLOW_1 / B_SH_DANGERSTATUS. for_GETDEF_CTHINGBASEDEF.txt belongs to that set-aside kit (005b4eba).
- 21:50 (22nd): TREEITER_1 kit of B4 ships as B_TREEITER_2 (name clash with a landed kit of 12-20). B_VTCURES_1 = 15 rows (+00b05ad0 00b1ffa0 00afe5a0 004de431).
- 22:00 (22nd): B_THINGALIVE_1 = 10 rows (0040dce0 004cc340 released).
- 22:10 (22nd): B_STRONG_31B waits for A's NE3_SOUND_PARAMS_1 (00c199a0). B_DELDTOR_2 gate passed, in review.
- 22:20 (22nd): B_DELDTOR_2 shipped (32b37d634c).
- 22:35 (22nd): landed B_TREE_ERASE_3, B_DELDTOR_2. B_DSHOW_1 shipped (0ce8e61fec). B_TREEITER_2 in the gate again under its new name.
- 23:00 (22nd): B_DSHOW_1 landed dde0533cea -> B_DSHOW_2 free.
- 23:20 (22nd): B_TREEITER_2 regated at 38218663d8, pushed 7d28650ce5, A asked to queue. B_DSHOW_2 = 45 rows (13 funclets, comments only).
- 23:45 (22nd): B_PRIMHANDLE_1 shipped (afdaa3eda4). B_STRONG_31 = 17 rows (00c5c130 out, waits for a change of respell_batch.py).
- 00:05 (23rd): A queued B_PRIMHANDLE_1 (69a1ee70a5) behind B_TREEITER_2. SR30 on sheet TOOL_STATIC_SELF (patch for respell_batch.py, A's five conditions).
- 00:15 (23rd): B_CALLTARGETS_1 and _2 -> B7 (preparing, built after the ordered kits). B_STRONG_31 at the gate, 17 rows.
- 00:35 (23rd): B_STRONG_31 shipped (45ea6b2f2c).
- 01:05 (23rd): landed B_PRIMHANDLE_1 (abf9365ace), B_STRONG_31 queued. static_self patch with A (fe5361edb9). 00c5c130 -> B_STRONG_31B after the merge.
- 01:15 (23rd): landed B_TREEITER_2 (35d9fe750e), B_PRIMHANDLE_1; B_STRONG_31 landing.
- 01:20 (23rd): static_self merged (c8f1ea0860); 00c5c130 -> B7's next unbuilt kit with room, agree_descriptive + DESCRIPTIVE line gamecoda-sdk.
- 01:45 (23rd): 00c21f30 (sheet LIBPK_RETURNEVENT) and 00c133d0 to NE3 (NE3_EVENT_SET_1); LIBPK_RETURNEVENT out of B_OWN_3.
- 02:00 (23rd): B_VECMEMBERS_1 at the gate. B_CALLTARGETS_1 = 23 rows (00a5dee0 released, 00c5c130 in), _2 = 15 (+2). Later unit: 00488b20 -> 0048d5c0, 004a0940 -> 004adcb0 (private callee names, need a port to shared headers).
- 02:25 (23rd): B_VECMEMBERS_1 in review. B_OWN_3 -> B7 (without LIBPK_RETURNEVENT). Guard form: typedef with an undeclared identifier as array size (B6).
- 02:35 (23rd): B_VECMEMBERS_1 shipped (62ad350b9f).
- 03:00 (23rd): A's played link: 67 open names (was 641), list link_first/LINK_STILL_OPEN.tsv; 17 hang on 00c33400 = B_DATAVALUES_2, now B4's first priority. A splits the rest after a new snapshot.
- 03:30 (23rd): B_OWN_3 (24 rows) claimed with seven headers, after B_PRIMHANDLE_2; left out 008e60d0 008e57d0 (trial kept by B7), 00c5d550 00c5d5b0 (A).
- 03:45 (23rd): NE3_CREATE_REVERB_1 landed 82f3c351fe (engine/CSalSwReverb.h); A's queue empty. B_DATAVALUES_2 at the gate.
- 04:00 (23rd): B_DATAVALUES_2 shipped (2472e62d10), front of A's queue.
- 04:10 (23rd): B_DATAVALUES_2 queued first at A, then NE3_SOUND_PARAMS_1 (00c199a0). B_STRONG_31B free after that; 00c133d0 out if NE3_EVENT_SET_1 is not in.
- 04:20 (23rd): libpk/CObjectMap.h claimed for B_STRONG_31B; 00c133d0 out of it.
- 04:30 (23rd): landed B_DATAVALUES_2 (200a29d704). 31B: SObjectKey = LHA::CET (A).
- 04:40 (23rd): B7 prepares B_REVERB_1 (29 rows, REVERB_DSPMODULE). CSoundEventManager.h claimed for 31B (edit in PASS33 block).
- 04:55 (23rd): CSoundEventManager.h edit out of 31B (debt), follows with 00c133d0 after NE3_EVENT_SET_1. A's rows near B_REVERB_1: GEN5 00c6ac00 00c73ed0 00c73ee0 00c73f80 00c73fb0 00c888a0 00c888d0 00c888e0 00c88900 00c70040 00c70a60 00c54090 00c540e0-00c547a0; NE3 00c6d350 00c6cac0 00c73e60 00c73e70 00c6ac20 (none in our 29).
- 05:00 (23rd): NE3_SOUND_PARAMS_1 landed 2272477f7e; B_STRONG_31B free.
- 05:15 (23rd): reverb names from the SDK (CFloatReverbEngine 00c6afc0 00c6ae90, CFloatReverbDspEngine 00c6a650 00c6a780 00c6a3d0, CReverbDspEngine table 012bf0c8, CFloatReverbParameterTranslator 00c77770) sent to A; land in B_REVERB_1 (B7), may split into _1 and _2.
- 05:30 (23rd): B_REVERB_1 (26 rows, CReverbDspProcessor unit) then B_REVERB_2 (SDK engine classes, 00c6afc0 00c6ae90 for GEN5). engine/CSalSwReverb.h is GEN5's.
- 05:40 (23rd): reverb in three kits: _1 = CReverbFns/CReverbFnsSSE tables (14 kernels claimed, 00c74360 00c88a30 00c763d0 00c74450 00c74480; opens ApplyFilterOrder2_quad; asked A for 00c73fb0 00c88a40), _2 = CReverbDspProcessor + 20 callers, _3 = engine classes. _1 comes third in B7's order.
- 06:30 (23rd): A released 00c73fb0 00c88a40 to B_REVERB_1. No small kit for 00c6afc0/00c6ae90 needed.
- 07:00 (23rd): B_DELDTOR_3 shipped (d8df6e1631). B_REVERB_1 = 22 rows (+00c763c0, CReverbFnsSSE.h claimed). Later: 00d9f6c0 CTimer strong pair -> B_DELDTOR_4. A_INFLIGHT copy refreshed from A_INFLIGHT_NOW.
- 07:15 (23rd): 005482d0 out of B_PRIMHANDLE_2 (22 rows). New kit B_MOVIE_1 (005482d0 00548530 00548540 00548520, CMovie.h) for B7. B_REVERB_1 building.
- 07:25 (23rd): B_THINGALIVE_1 = 20 rows (ten callers with a wrong copy added).
- 07:45 (23rd): B_DELDTOR_3 landed b0ad245e28. 0067f710 0067f770 0067f7b0 given to GEN5; B_DELDTOR_4 = 00bdf720 00bdfb50 00bfaa80 00bfac70 00bfbc50 00d408b0 + 00d9f6c0 CTimer.
- 07:55 (23rd): GEN5 drafts for the three hit-location rows in agents/B/handover/gen5_hitlocations; headers Cylinder/Mesh/Sphere released. NOTE: sync_research.py copies only .md/.tsv; when pointing A to drafts, copy the .cpp into handover/ first. Sheets DSHOW_MODEL VT_CURES B_LEFT92 IS_THING_ALIVE TOOL_STATIC_SELF synced (without .cpp).
- 08:50 (23rd): tool patch funclet_head_object with A; B_REVERB_1 (23 rows) waits for its merge, then B7 builds. B4 order: B_VECCLEAR_1 (24), B_DSHOW_2 (45), B_SALREVERB_1 (12). Later kit: 0047a3ea ??_GCAbilityTrackDef copy (optimize s).
- 09:20 (23rd): SAL_SYSMIXERCTRL (9) given to GEN5 (GEN_SDK_5). B_REVERB_2 = 33 rows with funclets. EVENT follow-up kit (after NE3_EVENT_SET_1 lands): 00c133d0, five header lines, plus 00c131c0 00c13310 (PlaySoundList) and callers, CObject_00c196a0 -> CNamedEntry.
- 09:35 (23rd): tool patch merged by A (c33aad944b); B_REVERB_1 may build.
- 09:50 (23rd): played link at 23 open names. B_LINKREPAIR_1 (12 rows, claimed f79b34cddc) FIRST for B6 after B_ERASEKEY_GUARD; sheets LINKREPAIR_ENGINE (SR29), LINKREPAIR_SOUND (SR30) being made.
- 10:05 (23rd): B_REVERB_3 = 3A engines / 3B parts, 39+1 more rows claimed. 00c54170 ours; 00c54090 00c54110 are GEN5's: A asked to release them to 3A or respell after it. B_REVERB_1 built (23 rows, 6 moves), pre-check.
- 10:15 (23rd): A released class CSalSwReverb (9 rows + header engine/CSalSwReverb.h) to B_REVERB_3A; 00c3e640's object must stay equal.
- 10:25 (23rd): B_DSHOW_2 = 54 rows (34 changed), repair after 5/6b pre-check; B4 order VECCLEAR_1 (gate, 2nd run), SALREVERB_1, DSHOW_2. CSalSwReverb rows claimed (dca273ebc6).
- 10:45 (23rd): B_REVERB_3 -> 3A (CReverbDspEngine 10 + 4 callers), 3B (float engine unit + parts + new row 00c69840), 3C (CFloatReverbEngine + CSalSwReverb, after SALREVERB_1). 13 headers claimed. OWNER QUESTION open: SDK debug type records as proof for compgen destructors + default constructors (00c69870 00c69880 00c698d0 00c6a280 00c75530); stay {} until answered.
- 10:55 (23rd): B_REVERB_3A = engines + parts joined (~41 rows, 3-4 sources, ~20 comment-only funclets); 3B = CFloatReverbEngine + CSalSwReverb.
- 11:15 (23rd): B_LINKREPAIR_1 = sound, 8 rows, sheet READY (CSalHrtf.h claimed); engine half = B_LINKREPAIR_2, sheet being made. filter44 has 2222 records (checked in exe). Later: SUnprovenImpulse52 rows 00c70f80 00c705b0 00c71120 00c70750 -> FirFilter.
- 11:40 (23rd): B_LINKREPAIR_2 = 16 rows (10 allocator, 5 range compressor, 0090d030), sheet LINKREPAIR_ENGINE READY, 3 headers claimed; fable_containers.h before B_STRONG_31B's edit: one after the other. TotalDecompressTime/Data in 3 PDBs -> same kit (00f39ed0).
- 11:55 (23rd): A agrees to CMemoryAllocator.h replace (tests of 009a0ae0 009f1f90 0122a9a0 run; no g_AllocatorInfo left). NE3_EVENT_SET_1 queued 22:35.
- 12:05 (23rd): OWNER ANSWER: "Allow all five" (compgen form for 00c69870 00c69880 00c698d0 00c6a280 00c75530 with SDK debug type records). These five rows only. A writes it into EXTRA_RULES.
- 12:20 (23rd): B7 writes tool patch leafeq --eh (krw/toolpatch) for funclet rows of unit parents (B_REVERB_3A, _2); I check, then A. Gate order: THINGALIVE_1, VECCLEAR_1, REVERB_1, PRIMHANDLE_2; LINKREPAIR_1 to the front when built.
- 12:50 (23rd): B_THINGALIVE_1 shipped (c04692b9ee). ERASEKEY_GUARD in gate. LINKREPAIR_1/_2 match, use DATA_ADDEND.
- 13:10 (23rd): B_THINGALIVE_1 accepted by A, queued. Free small kit B_THINGALIVE_2 (14 called copies: 0047d21c 0047d78b 0062cf90 0064b668 0064d6a8 0064d92a 00659164 0065ac0e 0065b0b4 0065c781 00689df0 00690480 00896a30 007bdd77; same opt-ins), not urgent, unclaimed.
- 13:30 (23rd): 00b38780 claimed into B_PRIMHANDLE_2 (23 rows). B4 order: SALREVERB_1, VECCLEAR_1 (rebuilt after LNK2005 in 7b), DSHOW_2 (54). B6: LINKREPAIR_1 first in gate queue, then ERASEKEY_GUARD, LINKREPAIR_2. B_THINGALIVE_2: list is from A (homes 0043dbd0 + 007bdd77), check the calls first.
- 13:45 (23rd): NE3_EVENT_SET_1 landed (205808a6e2). Follow-up rows 00c133d0 00c131c0 00c13310 claimed; B7 may join them to B_STRONG_31B.
- 14:20 (23rd): B_REVERB_1 shipped (cc6ca98891); it does NOT supply 00c88e60 (library row, link must take it from ReverbFns_SSE.obj). B_LINKREPAIR_1: 00c33770 keeps self InitTimerGlobals; self goes to GEN_SDK_3. 31B = 23 rows with event follow-up, builds after LINKREPAIR_2. B_THINGALIVE_2 = 13 rows (without 007bdd77).
- 14:35 (23rd): NE2_CLASS_3A withdrawn by A; after REVERB_2/3A/3B no CVtable_012bf050 / CVtable_012BF050 / CDspObject may be left; rest = last small kit. LINKREPAIR_1 keeps old self (Way 1) although A would accept the backward move: step 3b refuses it.
- 14:45 (23rd): B_REVERB_4 = test-only (13 + 29 tests with CReverbDspProcessor stand-ins), very last for B7, unclaimed.
- 15:00 (23rd): B_REVERB_1 accepted, queued. A agrees: HOME_CHANGE.tsv (address from to rule) for leafeq --eh, only the five reverb rows. After B_LINKREPAIR_1 lands: release 00c33770 to A (GEN_SDK_3).
- 15:10 (23rd): B_SALREVERB_1 + 00c6ad70 00c6ad90 00c6abf0 00c540f0 (claimed; 00c540f0 out of 3B) + 00c54090 (one call); 00c6ac00 asked from A (GEN5).
- 15:40 (23rd): tool patch funclet_eh with A (asks to widen rule 2: parent = kit row with own LEAFEQ line; hits DSHOW_2 13 rows, SALREVERB_1 1). SALREVERB_1 = 19 rows (+01216100).
- 23:05 UTC: B_THINGALIVE_1 landed (ec5b268c0f), B_REVERB_1 in A gate. A accepts wider rule 2 for leafeq --eh; B7 makes ONE complete patch + list of the 339 rows. After it: replace agents/B/tools/funclet_eh.
- 23:10 UTC: asked A for LEAFEQ_SITE.tsv (B_DSHOW_2 row 01216c00: old name for two functions 00cb1890 / 00ca7a10). Follow-up DSHOW: 00ca48c0 landed as CScopedSectionLock (also bound as CAutoLock_00ca98e0), vendor proof says ??1CAutoLock.
- 23:06 UTC: B_REVERB_1 landed (3c6d650f40). A queue empty -> B_LINKREPAIR_1 next, goes straight in.
- 23:08 UTC: LEAFEQ_SITE.tsv agreed by A (separate part of funclet_eh). B_DSHOW_2 waits for that merge; B_SALREVERB_1 before it.
- 23:12 UTC: B_ERASEKEY_GUARD shipped to A.
- 23:08 UTC: B_ERASEKEY_GUARD accepted, A lands it now + GOTCHAS line. B_LINKREPAIR_1 goes in front of everything at A.
- 23:15 UTC: B_SALREVERB_1 takes class CSalSwReverb from 3B (00c54090 00c54110 00c54780 00c547a0 00c54170 00c54100 00c54190 00c546e0 00c540e0 + 01216100 01216120 + engine/CSalSwReverb.h); 00c6ad70 00c6ad90 stay as at HEAD (table 012b95c4 bound as data only). 3B = CFloatReverbEngine only. If it needs the real CFloatReverbEngine: behind 3A.
- 23:20 UTC: 3A = 43 rows (renames 00c6a3d0 to Destroy@CFloatReverbDspEngine), 3B = 00c6ae90? 00c6afc0 00c6af50 00c77770 + 3 funclets + call in 00c54170 (private name @FableSub_c54170@4 until then).
- 23:25 UTC: DECIDED: B_SALREVERB_1 = joint kit by B4 after B_REVERB_3A landed: 15 SALREVERB rows + CSalSwReverb (9 + 2 funclets + header) + former 3B (00c6afc0 00c6ae90 00c6af50 00c77770 + 012166e0 012166ee 01216710). B7 has no 3B any more. B4 next: VECCLEAR_1 gate, REFPAIRS_1, DSHOW_2 after tool merge. Notes /opt/fable_lane/p9_b4/k_sa/NOTE.txt, /opt/fable_lane/p9_b7/k3b/for_B4/
- 23:30 UTC: 00c6ac10 00c540e0 00c71740 00c6ac00 00c540f0 (link-breaking plain slots) go early in B_REFPAIRS_1; 00c71730 00c71750 00c71820 00c6abf0 stay for the joint kit.
- 23:20 UTC: B_LINKREPAIR_1 rebuilt, waits at gate.lock behind B_VECCLEAR_1 (6b); README, tables and four data relocations already checked in the exe by main.
- 23:30 UTC: B_VECCLEAR_1 shipped (974f685540). Complete funclet_eh patch with A. B_LINKREPAIR_1 2nd gate run (Leaf line fixed). 3A: 00c6ae90 left out completely; 00c6afc0 only the callee name of 00c6a650 changes there, rest B4. B_REFPAIRS_1 = 14 rows, gate after VECCLEAR lands.
- 23:35 UTC: B_STRONG_31B 23 rows (+012117f8). 3A: 00c6afc0 takes engine/CFloatReverbDspEngine.h with engine and constants member; class name, self, record member 00c77770 stay for B4.
- 23:40 UTC: B_LINKREPAIR_1 shipped. After landing: release 00c33770 to A (GEN_SDK_3).
- 23:45 UTC: B_DELDTOR_4 = 20 rows (7 + 13 of B_THINGALIVE_2), claimed; order B6: LINKREPAIR_2, TREE_BOUNDS_1, DELDTOR_4.
- 23:48 UTC: sheet GETDEF_CTHINGBASEDEF (00659164, home 005b4eba, 00512fe0; five opt-ins, row draft not compiled) must start from the 00659164 of B_DELDTOR_4 -> build after that lands.
- 23:30 UTC: leafeq --eh merged (8ae2f0d2a2). B_VECCLEAR_1 in A gate, B_LINKREPAIR_1 next. A wants: LINKREPAIR_2, DSHOW_2, reverb kits.
- 23:38 UTC: B_VECCLEAR_1 (310f74eaf3) and B_LINKREPAIR_1 (59feb0a775) landed. A queue empty after GEN_SDK_5.
- 23:42 UTC: B_LINKREPAIR_2 built (16 rows), waits at gate.lock behind B_PRIMHANDLE_2; README, headers, tables already checked by main. Follow-up idea: 00a66750 has four names (operator_delete self, ReleaseAllocator, ReleaseAllocator_00a66750, FreeSelf@CMemoryAllocatorVariableSize).
- 23:55 UTC: B_DSHOW_2 = 55 rows (+00ca7210); 7 thunks (00ca6170 00ca6180 00ca6190 00caa720 00caa730 00caa740 00caa770) become include rows; owner answer 2026-11-08 "Keep, label as library" (EXTRA_RULES 132-134): row, label, readable class text (shared header) must stay; tell A. B_REFPAIRS_1 = 15 rows (+00721240).
- 00:05 UTC (24th): B_PRIMHANDLE_2 shipped. 00bfb590 -> B_DELDTOR_4 (21 rows). B_REVERB_2 built, pre-checks; B_REVERB_3A text done, builds after _2 landed, 16 homes strong->pick-any (ask A), 00c69840 left out (builder has no new-row path).
- 00:15 UTC (24th): B_DELDTOR_4 21 rows incl. 00bfb590 (wrong operator delete, FreeVirtual 00bd9b90). Lead for B_CALLTARGETS_2: 009e6530 = CCharString::FastCompare (home right); callers 009e5120 (binds operator<) and 009e6fa0 (binds SymbolString::operator<) to respell. B_TREE_BOUNDS_1 built, 27 rows, 12 moves, pre-checks.
- 00:20 UTC (24th): B_PRIMHANDLE_2 queued at A (96835ffdec). 3A 16 homes agreed in 3 groups (??_G only where HEAD has a stand-in name, no gthin). 00c69840 evidence -> k3b/NEW_00c69840.md, then to A (GEN lane).
- 00:30 UTC (24th): A agrees: six pick-any ??_G rows become include rows (3A five, 00c75a00 in REVERB_2 = 34 rows). 00c69840 to A after 3A landed. B_PRIMHANDLE_2 in A gate.
- 23rd 00:05 UTC: B_LINKREPAIR_2 shipped. When landed: B7 may build B_STRONG_31B (fable_containers.h). B_TREE_BOUNDS_1 last pre-checks.
- 00:25 UTC (23rd): A container replaced 00:09, landing stopped until owner gives the game again. FullDecomp frozen at 99eedfeed7 (B_PRIMHANDLE_2 landed). B_LINKREPAIR_2 (dc2422be74) and B_REFPAIRS_1 handed over, wait. WIP rescue: sr/backup_wip.py go, commit with every ship.
- 00:35 UTC (23rd): 009e5120 + 009e6fa0 moved up into B_CALLTARGETS_1 (link takes operator< copy instead of FastCompare). B_TREE_BOUNDS_1: A agreed on 00cd39b1; asked about 009d2ba0 00a2ac30.
- 00:40 UTC (23rd): A: no hold on B_TREE_BOUNDS_1 three rows. 009e5120/009e6fa0 = B7 next kit (B_CALLTARGETS_1). Research WRONG_BODY given to SR29 (names bound to X with other self + differing definition elsewhere).
- 00:45 UTC (23rd): B_CALLTARGETS_1 + 009e51c0, 009e5120, 009e6fa0 (drafted in kc1). B_REVERB_2 = 37 rows (+00c77410 00c77430 00c77470 from 3A), steps 4-6b pre-check.
- 00:55 UTC (23rd): NEW kit B_FASTCOMPARE_1 (B7, folder kfc, 33 rows claimed): sorts of CCharString maps bind operator< at 009e6530 = FastCompare; link sorts by text and searches by FastCompare. Order B7: REVERB_2 gate, CALLTARGETS_1, FASTCOMPARE_1, MOVIE_1.
- 01:05 UTC (23rd): B_SH_LISTBASE_2 (B6, k53, 23 rows) claimed. Switch "~_List_base declared only, ctor inline" for fable_containers.h -> into B_STRONG_31B (then 004db5bb + 8 callers, 00770d60 00770990). 009e6530 callers 009e65d0 009e66a0 00a6ebb0 00a6eef0 00a74880 00cb9900 00cbaf20 are unreferenced functions, not in the catalog.
- 01:10 UTC (23rd): A lands LINKREPAIR_2, then CALLTARGETS_1 + FASTCOMPARE_1 as a pair, then REFPAIRS_1. WRONG_BODY gets a reachable column (A).
- 01:15 UTC (23rd): CHANGED: B_FASTCOMPARE_1 = 36 rows incl. 009e5120 009e51c0 009e6fa0, lands alone (no pair) behind LINKREPAIR_2; B_CALLTARGETS_1 = 23 rows, after it.
- 01:20 UTC (23rd): B_TREE_BOUNDS_1 28 rows (+0064dd9a, one-line opt-in, from HEAD with VECCLEAR_1). B_SH_LISTBASE_2 28 rows (+0065f1fa 0065f300 00660611 005bb5ae 005f8908).
- 01:30 UTC (23rd): B_VECCLEAR_3 (B4, k_v3, 20 rows) claimed. B_DSHOW_2 pre-check again (SELF_MULTI_OK added), then gate. Follow-up DSHOW: 00a3b510 copy of ??_GCTextureRenderer calls ~CBaseVideoRenderer.
- 01:40 UTC (23rd): B_VECCLEAR_3 26 rows. 00a3b510 (one line, virtual ~CTextureRenderer) -> next DSHOW kit.
- 01:50 UTC (23rd): B_DELDTOR_4 = 19 rows; out, claims kept: 00d408b0 (CPREDICATEBASE_NOVTABLE switch drops the table store in copies of 00cddb10; same fault in landed 00d3e2e0 00db5330 00dc4d70), 00689df0 (needs lmap.py: $name$NNNN goto labels). B_SH_LISTBASE_2: 00456dc0 out -> later with 00456da4 (~COpinionDeedEffectsDef, header opt-in). HDR_FOR_31B.md ready for B7.
- 00:36 UTC (23rd): user typed in A session "Rebuild, and ask B if it remembers the drive links": links sent to A by direct message. lmap_goto patch in agents/B/tools/lmap_goto. B_SH_LISTBASE_2 = 25 rows; out with claims kept: 00729a00, 004792cf (needs 00479369 0047931e), 00456dc0.
- 00:45 UTC (23rd): B_VECCLEAR_3 all 26 match; headers CExplosionDef.h CTCHeroMorph.h CSkeletalMorphs.h claimed (opt-ins).
- 00:50 UTC (23rd): also COpinionDeedReactionDef.h claimed for B_VECCLEAR_3. B_REVERB_2 gate PASS, in review.
- 00:58 UTC (23rd): B_REVERB_2 shipped. At A: LINKREPAIR_2, (FASTCOMPARE_1), REFPAIRS_1, REVERB_2, DSHOW_2. 3A must fix the 00c75a00 copy of ~CReverbDiffuser (include row).
- 01:02 UTC (23rd): A has game and debug files (SHA-1 equal), lane rebuilt; census cache fills about 1 h, then landing resumes: LINKREPAIR_2, FASTCOMPARE_1, REFPAIRS_1, REVERB_2.
- 01:10 UTC (23rd): B_SH_LISTBASE_2 27 rows (+005f8197 00a17570).
- 01:20 UTC (23rd): FASTCOMPARE_1 built 36/36, pre-checks. Wrong line ??MCCharString -> 009e6530 stays in reloc_bindings (witness 00428494 only defines a copy); follow-up B7: nohome booking or ask A for a no-home line.
- 01:28 UTC (23rd): B_DSHOW_2 58 rows (+00ca48c0 00ca98e0 01216d00). Next DSHOW kit: 00cb0bc0 -> ?AmGetLastErrorToHResult@@YGJXZ (7 binders, two spellings), 00a3b510.
- 01:35 UTC (23rd): B_DELDTOR_4 = 14 rows. Later kit LOCALDETAIL_DTOR: 00bdf720 00bdfb50 00bfaa80 00bfac70 00bfbc50, waits for 00bdf6d0 (A, GEN5; asked).
- 01:42 UTC (23rd): 00bdf6d0 released by A; kit LOCALDETAIL_DTOR = 6 rows + its binders. A has no builders until the owner says go.
- 01:55 UTC (23rd): B_FASTCOMPARE_1 37 rows (+006fa4e0, its own FindSymbol + LowerBound copy). operator< has 7 copy shapes: A asked for a no-home line in reloc_bindings.
- 02:05 UTC (23rd): FASTCOMPARE_1: 006fa4e0 keeps a FindSymbol body (identical to home). Follow-up B_FINDSYMBOL_1 (b7): inline member opt-in in engine/CSymbolMap.h, 009e5170 strong->pick-any + 006fa4e0; NOT in STRONG_LIST.
- 02:20 UTC (23rd): B_TREE_BOUNDS_1 = 26 rows (0064dd9a + 00787f29 out, need a fable_string.h switch: p9_b6/hdr_fable_string.md; collect more needs, one kit FABLE_STRING_HDR). LOCALDETAIL_DTOR 7/7 match. FINDSYMBOL_1 claimed. Coverage count: scratchpad cov.py (566 names have a sheet and no kit; unresearched 0052bb40 0057f5e1 00737cf0 007e9250 009e11a0 00ad5030 00adb670).
- 02:25 UTC (23rd): WRONG_BODY ranked by kind: a no home row, b PRIVATE_COPIES called by own object, c home row (last). Commit for LK2 (A) before 02:15 UTC real time. LINK_DUPLICATES (26) gets split by A after the snapshot.
- 02:30 UTC (23rd): "inline only" table DROPPED: retail has operator< at 0042a990 (gap, unreferenced). B_CHARLESS_1 (new row 0042a990 + table line) waits for A answer. Idea for WRONG_BODY/unmatched: other MISSING unreferenced functions may be true homes of bound names too.
- 02:35 UTC (23rd): B_CHARLESS_1 agreed by A, 0042a990 claimed. After it lands: calltargets over all landed rows that bind ??MCCharString or FastCompare.
- 02:42 UTC (23rd): A allows DIFFCOPY_REF for 00490be0 00cbfb7d in B_CHARLESS_1 (trial + disassembly in README).
- 02:50 UTC (23rd): WRONG_BODY: under gen_cut.py no wrong body reached so far (161/164 bound, sample b 0). Class A = later work (link without generated input). LINK_DATA etc unaffected. Sheet to be committed before 02:15 real UTC.
- 02:55 UTC (23rd): A: no builder on class A before the first start. When LK2 new open list is there (after ~02:15 real UTC), its names come FIRST; until then the open kits.
- 03:00 UTC (23rd): B_TREE_BOUNDS_1 pre-checks PASS, gate behind FASTCOMPARE_1. hdr_fable_string.md ready (no line shift). k54 = LOCALDETAIL_DTOR.
- 03:05 UTC (23rd): 00490be0 (drop CCHARSTRING_LESS_INLINE) goes into B_FINDSYMBOL_1, which then lands after B_CHARLESS_1.
- 03:12 UTC (23rd): WRONG_BODY done + committed. Kit idea B_WRONGTYPE_1 = group 12 (callers with a wrong type in the source): 0062b070 0056cb40 005fb4b0 00725b70 00726be0 0065ee66 00961e80 0096e540 00c49100(?) 00918150. All SR agents idle.
- 03:20 UTC (23rd): B_FASTCOMPARE_1 shipped. Later: 00cb8960 stand-in LowerBound 00cb9840 / _M_insert_overflow 00cbc850 (own code calls them).
- 03:25 UTC (23rd): A lands from ~02:40 real UTC. Two tool patches (lmap_goto, number_symbol) come together; then builders merge FullDecomp before the next build. 12 vendor names taken by LK2: no kit.
- 03:35 UTC (23rd): B_DSHOW_2 60 rows (+00caf820 012172c0), builds. Next DSHOW kit (~20 rows): 00a3b510, 00cb0bc0 + 7 binders, 00caf820 -> CCmdQueue::Run, local lock classes 00caff70 00caf680 00cadd00 00cadc10 00caabe0 00caab30 00ca6a30 00caf890.
- 03:45 UTC (23rd): sr/kit_overlap.py = rows in more than one open kit; run before every review. TREE_BOUNDS_1 gate PASS but 00cba190 00cba1f0 overlap FASTCOMPARE_1 -> out, 24 rows, rebuild; the two go to B7 with 00cb8960 (B_SCRIPT_SLOTS_1).
- 03:52 UTC (23rd): 00c33590 00c1c700 released to A (GEN6); offered the other 4 rows of CODA_OUTPUTCONFIG (00c3ea60 00c3ea80 00c59960 00c599c0) too: do not build until A answers.
- 03:56 UTC (23rd): all six CODA_OUTPUTCONFIG rows are A (GEN6): B_SH_SAL_SYSMIXERCTRL without them.
- 04:10 UTC (23rd): B_CTIMER_1 (b6, 22 rows claimed; more definers may exist, CLASSIFY.part2 lines 264/521). VECCLEAR_3: 00460ea7 00461009 asked from A (GEN5). DELDTOR_4 13 rows (00d9f6c0 -> CTIMER). TREE_BOUNDS_1 24 rows rebuilding.
- 04:15 UTC (23rd): B_SCRIPTMAP_1 (b7) 00cb8960 00cba190 00cba1f0 + CEntityScriptBindingBase.h, after FASTCOMPARE_1. B_CALLTARGETS_1 last pre-check.
- 04:25 UTC (23rd): 00460ea7 00461009 released by A + claimed: B_VECCLEAR_3 31 rows. A lands from 02:10-02:40 real UTC.
- 04:32 UTC (23rd): B_SCRIPTMAP_1 11 rows (+00cbdef0 00cbdfd0 00cbe010 00cbdf70 00cbdff0 00cbe030 00cbd5d0 00cb8930). B_CALLTARGETS_1 22 rows (00c5c130 out: asm note without asm in the thin row).
- 04:45 UTC (23rd): owner ruling in A session (2026-12-23): class tables allowed per row where retail surely did it so (ctor/dtor proven in exe, all slots proven); NE4 gate patch first, build nothing before A names the commit. TODO: list our rows. sr/draft_literals.py compares literals draft vs landed.
- 04:52 UTC (23rd): class table numbers: only A rows 00c1fea0 00c1fef0 (text scan); nothing to do for B.
- 04:58 UTC (23rd): SR29 follow-up: ten private names of A + 23 unread + 43 uncompared pairs, same sheet WRONG_BODY.
- 05:12 UTC (23rd): B_TREE_BOUNDS_1 shipped (24 rows): must land BEFORE B_CHARLESS_1; CHARLESS takes its 3 PK_DEBT lines out. B_CTIMER_1 24 rows, sources done.
- 05:25 UTC (23rd): B_DELDTOR_4 shipped (13 rows). CTIMER_1 27 rows. CALLTARGETS_1 24 rows (+004dce88 007f50b0). Later family ~CLevelScriptBase<T> copies (149 entries raw, same behaviour). T3_PORT_QUEUE debt lines at 009e6530: A removes at booking of CHARLESS_1 (asked).
- 05:35 UTC (23rd): B_SH_LISTBASE_2 = 24 rows; out 005fbd90 00936c70 00936910 (builder: gained unreferenced ~list copy at a retired binding). B6 writes a respell_batch patch + tests, then a small kit. Builder patches pending: B4 second patch (kit flags, funclet self, offsets), B6 this one.
- 05:42 UTC (23rd): B_OWN_3 23 rows (+00744fb0, CThingNoiseFilters.h; released 0041c150 0041c700 CGraphicFrame.h CTCCreatureOpinionOfHero.h).
- Open: names of 0041c150 0041c700 (~CGraphicFrame / ReleaseData, only PDB order; 12+ landed copies).
- 05:50 UTC (23rd): B_DSHOW_2 gate stopped at 3d: +00cab770 00cac300 claimed (local struct PIN_INFO -> _PinInfo), 62 rows. BUILD NOTE for all: run kit/orphan_check.py before the gate, the pre-check leaves 3d out.
- 06:00 UTC (23rd): B6 retired_copy patch read + tests pass: allowed for the small kit 005fbd90 00936c70 00936910 (name B_LISTDTOR_3). To A after that gate.
- 06:15 UTC (23rd): B_DSHOW_2 66 rows. B_OWN_3 25 rows (+0041c150 0041c700 thin on 0041b550). Wrong types for a kit: 00619620 (ECategory), 0048d5c0 (kc2 has it), 00c49100, 00c1f5a0/00c1f5f0 (~CFirst x3). Funclet names in the census can be wrong (first equal bytes).
- 06:45 UTC (23rd): B_CALLTARGETS_2 (kc2) 19 rows, +00619620 00619890 00619470 (ECategory).
- 02:30 UTC real time (23rd): B_CALLTARGETS_1 + B_VECCLEAR_3 shipped (8 kits wait at A). B_IPTR_1 17 rows + 5 headers claimed (B7); COpinionDeedReactionDef.h shared with VECCLEAR_3. B_DSHOW_2 rebuilds.
- 02:20 UTC (23rd), A: landing runs, order LINKREPAIR_2 (in gate) FASTCOMPARE_1 REVERB_2 REFPAIRS_1 TREE_BOUNDS_1 DELDTOR_4 CALLTARGETS_1 VECCLEAR_3. LK2 open list ~05:30 UTC. Later: 00918230 009182d0 00927c00 take the shared ~CAIStateGroup_Gaze class when touched (with 00918f30 00918f70 00918f90).
- 02:35 UTC (23rd): B_OWN_3 now 18 rows; REPEATEDMESH part out (00b31fe0 00b32f70 00b991d0 00b9ab30 00bf9bc0 00bf9cc0 00bfaba0 + 4 headers, match): homes 0041be50 005bb9e4 0041c4a0 (CEnginePrimitiveHandle ctor/dtor) are strong; needs pick-any homes -> kit B_REPMESH_1. B7 has a strong-home pre-check.
- 02:45 UTC (23rd): B_REPMESH_1 moves from B7 to B6 as B_PRIMHOMES_1: homes 0041be50 005bb9e4 0041c4a0 + B_LOCALDETAIL_DTOR (7) + REPEATEDMESH (7, B7 drafts) in one kit, after B_SH_LISTBASE_2.
- 02:40 UTC real (23rd): LANDED LINKREPAIR_2 FASTCOMPARE_1 REVERB_2. B_CTIMER_1 shipped. B7 order: OWN_3 gate, REVERB_3A, STRONG_31B, MOVIE_1, IPTR_1; CHARLESS_1 after TREE_BOUNDS_1.
- 02:45 UTC real (23rd): B_SH_LISTBASE_2 28 rows (+0121a6ac). After IPTR_1: B_FILLN_1 (29 rows) and B_MORPHSORT_1 (SORT_MORPHENTRY 9 rows + CTCHeroMorph.h; both need VECCLEAR_3 landed for 00479875 / the header). 0046324a stays with VECCLEAR_3.
- 02:52 UTC real (23rd): B_PRIMHOMES_1 18 rows (+005bb32e): 005bb9e4/005bb32e = __default_constructed(_aux)<CEnginePrimitiveHandle>, not ctors. B_SH_LISTBASE_2 26 rows; LATER kit: 0090b7d0 0090aa40 + 0090b160 (~list<LSocket*>). Container restart 02:36, all resumed.
- 02:58 UTC real (23rd): B_MORPHSORT_1 10 rows (+0081d620). B_OWN_3 in gate since 02:50, REVERB_3A builds.
- 03:05 UTC real (23rd): B_OWN_3 shipped (7 wait). B_FILLN_1 30 rows (+00656a40 0049d380, 0085e570 open: register order). Later: 00485a46 private pair name (binds 004853bd).
- 03:05 UTC real (23rd): A sent B_OWN_3 back: rebuild 14 rows as B_OWN_3_2 (without 0041c150 0041c700 00471c79 00471c9a); B_OWN_4 = those four + 0041ac20 009fe780 009ff220 00a69f70 00b2d330 00682810 00684610 (claimed).
- 03:15 UTC real (23rd): B_DSHOW_2 67 rows (+00a3b510). outdiff check: 12 prepared kits clean; SCRIPT_SLOTS_1 (00e57a80) and STLHOMES_1 (0043027a 004da6c8 00655a2e) have differing copies. B_CHARLESS_1 waits for A: 32 unreferenced differing copies of operator<.
- 03:10 UTC real (23rd): A ACCEPTED the unreferenced copies for new row 0042a990 (B_CHARLESS_1), 4 conditions (sizes+identical to HEAD, catalog positions, sheet of the 33 rows COPIES_TO_CURE.tsv, later kit cures a copy it refers to). NEW pick-any rows are not under the scope limit.
- 03:15 UTC (23rd): new sheet CHARLESS_COPIES (33 rows to cure later; 7 cheap, 26 need the string header port).
