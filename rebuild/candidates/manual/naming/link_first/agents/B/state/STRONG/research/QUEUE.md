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
| B_PRIMHANDLE_1 | PRIMITIVEHANDLE_DTOR: the ten rows with a differing copy (header opt-in claimed; thin rows 00645292 0064546f 00643cda re-checked); 0041c4a0 stays strong | 10 | free | |
| B_PRIMHANDLE_2 | PRIMITIVEHANDLE_LOCAL: 23 rows whose destructor copy never releases the primitive (wrong code; header.patch of PRIMHANDLE_1 first) + 00839940 (double Delete) | 24 | free, after B_PRIMHANDLE_1; before the naming-only kits | |
| B_TREE_BOUNDS_2 | TREE_BOUNDS_3 (6) + ERASEKEY_SCAN (6): wrong code in linked copies, urgent | 12 | B6, after B_DELDTOR_1 | |
| B_ERASEKEY_GUARD (edits fable_map.h: after B_TREE_ERASE_3 has landed) | #error in the shared tree header for ERASE_KEY without _POSTINC / _DECL_ONLY / _UNUSED; the seven harmless rows (00990430 005bab9d 009d5bf0 0098eff0 0098eb20 00639250 00734320) take _UNUSED with one comment line; SAMEOBJ.tsv; one GOTCHAS line; README: every ERASE_KEY row and test compiles, a row without the way out stops (A, 17:28) | 7 | B6, after B_TREE_BOUNDS_2 has LANDED | |
| B_OWN_3 | OWNNAMES_PLAIN, GUILDSEAL_QUEUE, FILTER_SHOTFIRED, ROUGHAREA_BIND3, LIBPK_RETURNEVENT, REPEATEDMESH, VORBIS_PACKCOMMENT | ~27 | free | |
| B_SOUNDPARAMS_1 | SOUNDPARAMS_GET (12 getters / setters; the 8 callers optional) | 12 | free | |
| B_SALREVERB_1 | SALREVERB (10 rows, header opt-ins claimed; 00c6ac50 in written form) | 11 | B4 | |
| B_REVERB_1 | REVERB_DSPMODULE (with 00c77650 00c77590 00c77470; claimed) | 29 | free | |
| B_DELDTOR_1 | nine rows with a table verdict OK or HEAD: 00415d10 00419300 004174f1 0044c3ee 0067c2f0 0067c330 0067c350 0067f570 00678760 | 9 | B6 | |
| B_DELDTOR_3 | the 18 held rows + 00be65a0 00be8dc0 00be63f0 00be8db0 00be5ca0; after GEN5 has landed the 14 HIT_1 slots and 00bdf6d0; no VT_ACCEPT line before the owner decides on VT_QUESTION.md | 23 | B6, waits | |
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
