# Notes for the builders (main)
- SR1 ROUTES.tsv / README.md still list three rulings as pending: all three are settled, see SHARED.md. Do not run SR1/tools/mkprop.py (it would undo PROVEN on 00593800 / 0059382b).
- 0057a3a2 (marriage group): the copy in 00580928 equals retail, but comdat_cmp against the home was NOT run. The kit must show IDENTICAL before the home becomes pick-any (rule 3).
- SR12: 007a16f0 and 004fe630 are not solved: not for a kit. TARGETSORT keeps one differing copy (007f9660) that landed 008098b0 already emits: say so in the README.
- (released, see the OWNER line below) copy constructors 00592d97, 009f69b0, 00f28ba0.
- SR3 R1: 0061a8a0 strong to pick-any: allowed (rule 3 form (b): guarded header body + address helper; copies must be comdat_cmp IDENTICAL).
- SR3 R2: 006eff60 implicit CProng copy constructor: same open question as SR2's three; on hold for A.
- SR3 R3: 005c2086 ??0CCategory@@ -> ??0CCategory@NInventory@@: a constructor class rename; asked A (class-rename trial). On hold.
- SR3 R4: CreateActiveEntityScript stays PROTECTED (every landed CEntityScriptBinding<T> override is MAE). Do not make it public. For caller 00cb8960 use a guarded add-only `friend` opt-in instead: access and mangling stay as they are. Untried: regrade.
- SR3 0052c300 group: re-port 0052bca0 in the same kit (its table line binds ??4?$CArray@E@@ to 005295b0, whose self is vector<unsigned char>::operator=).
- SR3 / SR4 / SR1 header patches use different path prefixes: apply by header, not blindly; main merges them.
- cl.exe can hang under wine on a hit `#error`: run a preprocessor pass (/EP) on a new source first.
- SR8 ruling 1, 007363a0 (Option S unit, owner 007355f0): acceptable. Its two differing copies are the ones the landed owner already emits. List both in the README. First kits of the Option S form get a review by main.
- SR8 ruling 2, nine GetDef<T> homes: allowed. Explicit instantiation of a shared-header template stays outside rule 3 (EXTRA_RULES line 1187; landed precedents 006a3060, 0079bd80).
- SR8 nine new headers: classes are in the PDB name sets. CTCSmokeGenerator.h and the three without a size assert need the size / member check against struct_layouts before they ship.
- Before each kit run hidden_binders.py and grep HIDDEN.tsv for the kit's homes: rows that use a wrong spelling outside their graded function are not in bind.tsv (004ae8a0 was found this way).
- SR11, 0056be00: acceptable. Its three differing copies (004855a3, 00485aa7, 00485d25) are the ones landed 00621720 already emits (compiled and compared by main). Say so in the README.
- SR11, libpk names 00c17740 `PKCAutoDelete<CBankData>::GetChecked` and 00c32160 `PKCTRArray::FindValueIndex`: accepted as DESCRIPTIVE; both classes are already landed spellings. Each needs its descriptive_names.tsv line.
- GetEvent 008d48f0 / 008d49b0: pilot kit B_GETEVENT_1 (B7); the other four GetEvent rows wait until it has landed.
- SR11, recipes/homes/ (8 pick-any homes): graded by main, all RELOCATION_MATCH with no NEQ copy.
- SR11 listed pending unlanded kits that hold its callers (00502170: P2_BF_1, CX1_PDBSELF_2; 0056be00: P4A_R11B2, LF6_CPCALL_2; 00c322e0 / 00c32470 / 00c32cd0: CX_D8_PKCTROperations_1; 008d1130: P4A_E3A). Ask A which still count before claiming.
- Header patches use absolute paths (/opt/fable_lane/sr/SRn/x/...): apply with `patch -p6` (SR11) or by header; `git apply --check` fails on the path only.
- RIGHT_COPIES.tsv (right_copies.py, 1 s): landed objects that define a copy of a home under its RIGHT name; bind.tsv and HIDDEN.tsv do not show them. Most are ordinary pick-any copies. Before a kit changes a home's body, strength or name,
  list its rows there and show with comdat_cmp that they equal the new home; a strong copy in another row is a duplicate definition and joins the kit. SR11 found two unequal ones: 0095b820 (of 008e3eb0, recipe ready), 0096c2e0 (of 0056d050, untried).
- SR11 final: 006e94d0 is NOT closed (it holds a strong GetRing); kit RING needs claims 006e93c0, 006e89b0, 006f2c00, 006f2de0. Its headers.patch applies with -p1.
- OPTION S UNITS, ALL LANES: owner rule "Parents first" (EXTRA_RULES ~1100): a home becomes a thin row only after a declaration kit has cleared the parent's own strong duplicate copies, and that kit has LANDED. For each unit first grade the owner row alone and list its strong
  duplicates; none = say so in the README and go on. The first three Option S kits get a look by A before queueing.
- SR10 ruling 1, unit owners: LHSTRING 00563480, PARTICLESYSTEM 00af5430, SHAPEMANAGER 007624e0, CAMERATOOLS 00877840: fine as proposed, under Parents first. LHSTRING is not compiled as a unit yet: compile it before planning a kit.
- SR10 ruling 2, ~CDecal 00af7c10 pick-any header body: allowed as rule 3 form (b), if every copy is comdat_cmp IDENTICAL.
- SR10 ruling 3, opt-ins named after another row: reuse them as they are, no alias (one opt-in, one meaning).
- SR10 ruling 4, 0042bef2: keep ?find@?$map@VCCharString@@J... (its binding line and binder 0041e6d3 already use it; one address, one name). D1 stands for tree finds. 0042bef2 is outside the list: claim it.
- SR10: 006e93c0 is solved by SR11/recipes/006e93c0.cpp (kit RING). 0092c5a0, 0090ca60, 005bf77d stay open. push_back rows that still use row-local models of a class with a header must move to the header first. 00af5770 / 00af58d0: same case as SR5 ruling 1.
- SR5 ruling 1, 0063e950 and 00af56e0: acceptable. Main compiled landed 0063fd40 and 00af5090: they already emit exactly those copies. Say so in the README.
- SR5 ruling 2, 009f03b0: try one declaration-only CCharString operator< opt-in first. If that does not match, the two unreferenced copies (0042aab3, 009e6530) are acceptable: landed 00490be0 emits both. Its landed object does not, so the README must list them as new.
- SR5 ruling 3, strong homes 00ac0e50, 00ac0ee0, 00af5090 to pick-any: allowed (rule 3), copies must be comdat_cmp IDENTICAL.
- 00af5090 / 00af5430 / 00af7c10 (SR5 PARTICLE, SR10 PARTICLESYSTEM) are the same source file family: one builder takes both.
- Messages to A: see the later line; only main sends them.
- SR6, libpk/PKCAutoDelete.h exists twice (SR6 and SR11 wrote different ones). Use SR11's (accessors defined after the class, no noinline attribute), add GetChecked / Release users of SR6 to it and regrade 00c2f070, 00c2f190, 00c2f2b0 on it. One builder takes all libpk kits. CThingFilter_HasFreeActionPoint.h is the same file in both: land once.
- char_traits (settled 2026-12-22, replaces SR6's note): retail's spelling is `class` (V). STLport 4.6.2 stlport/stl/char_traits.h lines 207/213/248 declare `class char_traits`; the PDBs' `struct` (U) is Dinkumware's. stlport/fable_string.h stays as it is. SR6's proposals for 0055ecb0 and 0083ebd0 must be built with V?$char_traits, not U. Only the imported msvcp names (`__imp_...`) are U. Hold 0083ee10 and the 0083ebd0 group until A agrees to the small U -> V kit.
- SR6, a register kept across a call means the callee was an ordinary function of the same TU: try an Option S unit, not a pick-any home. SR6 / SR10 both touch 0055ecb0, 005615c0: one builder.
- SR6 open: 008a89d0, 0092e950. TRIED_DIFF: 00599d5c, 005dd440, 005e3c60 (one differing copy each).
- SR7 ruling 1, 004b96f0 <-> 004b8940 swap: the bodies are the same code (main checked: both call 004b8050 and 00bfea14), so only callers and neighbours decide. HOLD; asked in the log. Caller 00944730 waits.
- SR7 ruling 2, 00567560 -> vector<char> fill constructor: outside the list, claim it with BYTEVECTOR_FILL.
- SR7 ruling 3, FableTextureLayerRecord: do NOT ship it (an invented record that stands in for pair<long, CTextureLayer>); leave copies 00720270 / 00720310 declared only and regrade.
- SR7 ruling 4, CTCHEROMORPH thin rows: Parents first applies (see above). Ruling 5, 00c37bd0: stays OPEN, no name found.
- SR9: five strong homes (0040efb0, 0040fe60, 00452335, 007e3820, 0069ce80) to pick-any by explicit instantiation of a shared-header template: allowed, outside rule 3. Build scalar_readers first; 006c9e40 (deed) goes with it or after it.
- SR9 camera unit (owner 0069ae80, five thin rows): Parents first applies.
- SR9: 0071da70 (tattoo) uses SR1's opt-in for 0071d7c0: one builder takes both.
- hidden_binders.py no longer counts a caller spelling that equals the proposal (bug found by SR9): 31 lines remain, was 125.
- 2026-12-22 OWNER: implicit copy constructors are allowed under the four conditions of the implicit-destructor decision (EXTRA_RULES, "Extended to copy constructors"). 00592d97, 009f69b0, 00f28ba0 and 006eff60 are released: compiler-generated in both PDBs (checked by A and by main). Cite the conditions per row.
- Messages to A are allowed again (owner, 2026-12-22), "kit ready" notices included. Only main sends them. Lasting questions also go in COORDINATION_LOG.md.
- MERGED HEADERS: /opt/fable_lane/sr/merge/x/rebuild/include holds all twelve lanes' header changes together (merge_headers.sh). Build kits from it, not from a lane's own patch. One opt-in per device: use FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY (not _HANDLE_SIZE_BODY),
  FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY (not _RELEASE_SIZE_BODY), FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY (not _SIZE_DTOR). MERGED_CHECK.tsv says which recipes were regraded on it and how.
- Gate step 6b lesson (B_STRONG_1): a caller moved to the shared headers can start emitting a pick-any copy of a destructor whose home row is strong. Before a gate, check each new pick-any symbol of the edited rows against self_symbols homes that are strong.
- New pre-check steps (A, 2026-12-22): kit_tests.py KIT -> logs/kit_tests.log, last line `0 not PASS`; step 3b residual binders.
- CLASS RENAMES (A, 2026-12-22; EXTRA_RULES, class-rename trial): a kit whose purpose is to replace an invented class by its real one across its rows may be built, but not sent, until the owner decides after the trial. Correcting single wrong labels on proven evidence is not affected. Say in the README when a strong-copy kit drops an invented class only as a side effect.
- SR10 push_back ruling, narrowed (2026-12-22, form of B_STRONG_1): a caller may keep a row-local class model it already has at HEAD, but may not gain a new or wider one. The README lists each one left, the header that should hold it and what that header lacks. Whole object against HEAD: only the respelt call and its container parts change.
- For a second header kit (ports left open): 00b2a010 (CEngineComponent.h lacks SetupEnableConsoleVariable 00b59760), 00b91140 (CEnginePrimitiveOcclusionInfo.h: private members, four members not declared), 00a27030 (CMeshDataBank.h does not fit; about ten local models).
- For a second header kit: GetThingCompareMultiplier 007f9e70 (Ego_r tc_targeting_spirit.obj, FableWin tc_targeting_player.obj: a header inline) needs a pick-any body in engine/CThingCompare_BestForTargeting2.h; then TARGETSORT (home 008098b0, owner 0080ad90) with binders 007f9f00 007f9ff0 007fa0e0 007fa160 007fa450 007faa20 0080a140.
- Parents-first kit after wave 1: SCOREBOARD (parent 00560d00) and GUILDSEAL (parent 004a3740).
- Copies in size-mode rows (B_LISTSWAP_1 stop, 2026-12-22): end-of-TU template instances take the mode at the end of the file, so a size-mode row can emit a copy that differs from its speed-mode home; if the row links before the home, a link keeps the wrong copy (gate 6b stops). Fix in this order: row-end `#pragma optimize("", on)` under R-NF409-2 with all its conditions; else a per-type header opt-in (second choice for CDefPointer rows, whose own copies the pragma would spoil); a body copied into the row is the last resort. Never book such a copy as debt unless the home links first.
- 007306c0 00730c00 00730dd0 007502d0 (B_STRONG_30) need no opt-in for ~CAnimFilterNoGroup: engine/CAnimFilterNoGroup.h included in size mode gives a ??_G copy comdat_cmp IDENTICAL to home 00429a45 (checked 2026-12-22). FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY stays in the header kit for 007f90b0 (wave 2).
- For a second header kit, left out of B_STRONG_HDR_1: 004fde80 and 005079c0 (a friend in CPersistContext.h), 00cb8960 (wider access of CEntityScriptBindingBase::CreateActiveEntityScript), 007a16f0 (it matches, but its recipe adds a differing ~CIntelligentPointer<CThing> copy that the landed row lacks).
- Alignment (R1c, 2026-12-22): a size-mode leaf whose section alignment goes 16 -> 1 passes leafeq.py only with --retail-addr, when the address fits the new alignment and not the old one, and gate step 7d also needs the grade equal to HEAD's. It reads that from reloc_audit.tsv first, which is stale for some rows (004e74f8 says DIFFER(30v27); HEAD's source grades RELOCATION_MATCH in the census cache). Reported to A; do not edit the audit table or the gate.
- Parents-first kit: SCOREBOARD parent 00560d00 holds strong copies of 0055e2c0 0055e180 0055e040 0055f090 0055f140 00560920 00560bb0 0055fb80 (home); GUILDSEAL parent 004a3740 of 0049d870 (inlined by retail) and 0049c9b0 (home); SetGuildSealRecallAngleXY 0049c9d0 is reported as not landed.
- (A, 2026-12-22, b6de2d019a) Step 7d now reads HEAD's grade from the census entry of the exact source first: the 004e74f8 stop is gone. Merge FullDecomp before gating.
- (A, 2026-12-22) Before hand-over, compare every new self of a kit with the copy each landed definer emits (comdat_cmp), above all where the definer's own code calls its copy: step 6b refuses a differing one and the pre-check does not test it. A's tool link_first/coordinator/selfscreen.py follows; until then run step 6b's two checks (orphan_check --symbols, strongdef_check) on their own before taking the gate lock.
- (A, 2026-12-22) 00777f80 as an explicit instantiation of stlport/fable_string.h: agreed.
- Left out of B_STRONG_2 (B5, 2026-12-22): 006186f0 00618790 (home 00515cc0) wait for A's 0052b300; 004b8050 and 007223d0 after B_LISTSWAP_1 has landed (it removes the `clear` copies of 004e0064 and 004e0080); 009b71b0 009b05f0 009b7ca0 009b83b0 stay open (landed 00ae3c30 calls a differing copy, 251 v 248 bytes; opt-in trials failed); 007fdb10 (home 006f2680) as one unit with 007fd580 after B_STRONG_30 has landed.
- For the second header kit: engine/CDefendingCombatantInfo.h needs a declaration of CCombatRing::DebugGetAllProngVectors (rows 006f3260, 006eb8a0), so that 006eb8a0 is respelt once, with its real class.
- CLASS RENAMES, hold lifted (owner decision 2026-12-22, recorded by A in EXTRA_RULES, 700497adf8): invented classes take their real names under the trial's rules (evidence, 1:1 rename, one shared model, the comparison rule for classes that gain virtuals, no blanket rename of a name unrelated classes share). B builds SR3:CATEGORY (005c2086 005c2929 005c2954, NInventory::CCategory) in wave 2, unless A says it has started it. The other renames are A's.
- Class tables (B_STRONG_30 stop, 2026-12-22): a row that moves to a shared class header with virtuals newly emits the vftable and the ??_G copies of the class AND of its bases. Compare all of them with their homes, not only the derived one, and run vtgate2 on the object. engine/CAnimFilterBase.h: size-mode home 0041cce4, existing switch FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27; engine/CAnimFilterNoGroup.h: size-mode home 00429a45.
- 00668a50 (CAnimSet::SetAsFinished) is a strong home; 0070d580 emits a pick-any copy with the same 42 bytes at HEAD, unchanged by B_STRONG_3. Candidate for strong -> pick-any later.
- Parents first covers strong copies of OTHER landed rows in the owner. A strong definition of the thin row's own function does not need a declaration kit (0070d580 / 0070d100; same form as TH1's landed kits).
- ORPHAN CHECK QUEUE (2026-12-22): run every command that starts orphan_check.py outside the gate (strongdef_check, orphan_check --symbols, a respell_batch build) as `flock $S/orphan.lock <command>`. Do not take gate.lock while holding it. The gate itself does not use it. Since 03:55 UTC there are two places: B4 and B5 use orphan.lock, B6 and B7 orphan2.lock. Merge FullDecomp 9aaff62618 or later first: the new-self check is about six times faster there.
- ??_G names (2026-12-22): the class of a scalar deleting destructor is decided by the vftable slot that points to it (RTTI of that table), not by the vftable it stores: an empty derived destructor stores the base's. 00834cd0 is ??_GCAnimFilterAnyGroup (0127261c slot 2, Ego_r 0053c3d0), not CAnimFilterBase's, which is 0041cce4. Corrected in B_STRONG_30.
- B_GETDEF_1 (B6, after B_STRONG_2 has landed): GetDef<CThingCreatureDef>(long), home 00513160 with 00836260 0089f4a0 006cc6b0 00894500 in one kit; 006cc6b0 and 00894500 call differing copies of their own. Taken out of B_STRONG_20.
- Noted, not assigned to B: GetDef<CUIMiscThingsDef>, home 0042b312, strong copies in 005c770c 005ee3b3 005fb630 005fb7e0 (0041d8e7 belongs to the group; tell A when B's list is done).
- B_CATEGORY_1 (B4, after B_STRONG_11, needs no header kit): 005c2086 005c2929 005c2954 005c2c65 005c2d32 005c024a.
- B_ANIMFILTER_1 (B7, right after B_STRONG_30, before 31 and 32): 127 landed rows emit a ??_GCAnimFilterBase that differs from home 0041cce4 (122 of 31 bytes, 2 of 30, 3 of 32); 11 emitters stand before the home in catalog order. They may stay in B_STRONG_30 only under LF14_FIRESPAWN_1 (EXTRA_RULES 1414), which makes this kit the next one. Plan first; a changed header default needs A's consent.
- For a header kit: std::char_traits<char>::copy, home 00564d50 (strong). stlport/fable_string.h gives a memmove body where retail has the zero test and memcpy; the copies in 008400b0 00840740 00841ee0 008f99a0 are DIFFERENT, 005693b0's is IDENTICAL. Keep the home strong until the header is right (a pick-any home would hide the wrong copies). Until then rows use FABLE_RETAIL_STLP_CHAR_TRAITS_COPY_OUTOFLINE.
- ?A0x hashes (anonymous namespaces, checked 2026-12-22): `// Leaf:` lines, READMEs and descriptive lines carry the PDB's hash; the kit tables (LEAFEQ, RENAME, SELF_SYMBOLS, TABLE_CHANGES) keep the compiled object's hash as respell_batch writes it, like 239 of 249 landed self_symbols and 699 of 740 reloc_bindings lines. Do not edit them by hand. If the builder reverts a row only because a callee name holds a ?A0x hash, give that pair as a HAND line. Such a kit is gated from two root paths (S2_SUBDEF-2).
- A differing copy that a landed row already had must stay byte for byte as it was or become EQ. land_check step 5 counts a CHANGED one as gained ('<row> debt copy changed') and stops, even when the README names it. Check with kit/debt_changed.py before the gate; the 6b pre-check does not cover it. (B_STRONG_20, 00560bb0: vector<char>::_M_fill_insert became EQ with FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22, the switch its home 004110d0 uses.) The 'no-home debt copy changed' lines are only listed when unreached.
- First thing to check on a differing copy (A's TH1, EXTRA_RULES 2026-12-22 'in force where the inline function is DEFINED'): VC7.1 compiles an inline function's out-of-line copy under the optimize setting at its DEFINITION. A local model or #include below `#pragma optimize("s", on)` gives a shorter copy than retail's; move the definition above the pragma. The row's own function must stay unchanged.
- Step 5 pre-check (B6): /opt/fable_lane/p9_b6/tools/step5.sh ENVFILE KDIR KITNAME, after the build, once the kit folder is final (objects in KDIR/out/_work/obj). No lock needed. It reproduced both stops of B_STRONG_20's failed gate run. It does not cover new rows, PK_DEBT.tsv and emitter: bookings; the gate stays the judge.
- strongdef_check books an owner's own copy as HEAD debt, but does not pass that debt on to a thin row when the owner is edited in the same kit (B_STRONG_3: 0070d100 v home 00668a50; 0066bd00, 0066bdf0 v home 0065f604). Way out: make the strong home pick-any in the SAME kit (rule 3, every landed copy compared), as for 006b93a0 in B_STRONG_2. Those two homes and five rows are B_STRONG_4 (B5); 0065f604 is no longer in B6's wave 2, its eight callers are.
- Owner decision 2026-12-22 (EXTRA_RULES, last section): linking and building the game comes first. Take rows open in link_first/LINK_BREAKING_OPEN.part*.tsv first; a row that only improves a name is taken only when a link-breaking row needs it in the same kit. The strong-copy list, B_STRONG_HDR_1, wave 2 and the CAnimFilterBase copies go on as planned.
- GetSubDef<CEntitySoundDef> (home 0065f604) is ONE kit, B_SOUNDDEF_1 (B6): home, eight callers, 00730a00 and 0077a180 (differing landed copies), and B5's 0066bc10 0066bd00 0066bdf0. It replaces the split written further up (B_STRONG_4 now holds only 00668a50, 0070d580, 0070d100). 0083ebd0 and 0083ee10 (group LHSTRING_U) belong to B4's B_LHNET_1, not to B5's wave 2. A second gate root made as a sparse clone needs rebuild/candidates/manual/UNMATCHED_ROWS.tsv (step 9).
- An EQ copy is not enough: before a switch adds a pick-any copy to a row, check that the copy's home is pick-any too. A strong home makes gate step 6b stop (B_STRONG_20: 00560bb0 with FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22 v strong home 00405bc0). That corrects the advice on this switch further up; the group is now B_VECFILL_1 (B6).
- Load (2026-12-22 05:10): 4 cores, load 27. One compile stream per agent; no second one while a full gate runs. /opt/fable_lane/sr/gate_prio.py raises the priority of the running full gate only. A throwaway commit is allowed only in a full clone of an agent's own (not in a wt_* worktree), with its push URL set to no_push, and never leaves it.

## 2026-12-22 05:35 rulings on SR13's groups (locations: sr/SR13/LOCATIONS.tsv, grades: RESULT.tsv)
- blend: 006cb170 and 00bef350 may be built without 006cade0, if the 6b pre-check is clean. 006cade0 waits: landed 00728830 and 00bef2b0 emit differing copies of its new self and must be re-ported in the same kit; 00beeda0 is still to be compared.
- FRONTEND (00599d5c): waits for 0040f2c0 -> pick-any (28 landed definers, not compared). Then one kit with home 005955ab, 00596cce, 00597006 and 00599e3f; rule 3 holds for both homes.
- THINGVEC: 006aee40 0080eb40 0080ebe0 008e60d0 take the CThing* name. 007f7810 and 00799fb0 stay out: retail calls 00436ac0 itself there, so an own element type would give one address a second name.
- PARTICLE: 0041be50 -> pick-any only if all 78 other landed definers are IDENTICAL. blurred: 006250b0 is re-ported in the same kit, or 0046ee98 stays strong and the unit waits.
- Ready to build: ENTSCRIPTINFO (8 rows), SECTIONFIND (4 rows, 6b pre-check first), MORPHS (B6). THINGSEARCH 00726be0 can go alone.

## 2026-12-22 05:57 rulings
- SCOREBOARD: 0055fb80 0055e040 0055e180 0055e2c0 0055f090 0055f140 00560920 00560bb0 become thin rows of the unedited 00560d00, after B_VECFILL_1, unless a PDB places one of them in another object. LHSTRING then uses 00560d00 as owner instead of 00563480, on the same condition.
- Homes without a self_symbols line (008c7bb0, 00833a10) are not seen by the screen or by gate step 6b: a kit whose recipes emit such a home's name takes the home in and gives it its line.
- A kit row whose alignment goes 16 -> 1 builds with the shared builder since 1eba439abf.

## 2026-12-22 06:05 rulings on SR13's, SR16's and SR17's sheets
- 00401400 (`??_I`, compiler helper) stays on HOLD until A says how such helpers are booked. 00c9ec20 (file-local ilog): no edit.
- 00451b07: take the destructor its callers' compiled objects reference (a `set` local or member gives ~set, a tree gives ~_Rb_tree); FableWin's ~set alone is not evidence about STLport. Same rule as sheet LISTDTOR.
- 005c04bf keeps ~CCountedPointer, its 3 ReleaseData binders are respelt. 00af0710 keeps its self; the second name goes to the alias table.
- HDR_RANGE: a new header opt-in for __copy only after main's OK, with the compare result.
- PUSHBACK_IPTR: no empty `class CBaseObject { };` for now (asked A). The FableTextureLayerRecord scaffolding does not ship.
- 005b1efc (GetSubDef<CTattooDef>) strong -> pick-any is made once, in the tattoo kit; CTCHEROMORPH follows.

## 2026-12-22 06:12 rulings on SR14's sheets
- List destructors: the body that clears the list and frees the head node is ~_List_base; the 5-byte jump is ~list (read from the 76 landed ones). 00936910 and 006153c0 follow this rule (sheet LISTDTOR); six more landed rows that break it are in LISTDTOR/others.tsv.
- ROUGHAREA_0063FD40: 0063e950 stays as it is. Copies that differ and are referenced are no debt lines, and a link-order entry is A's matter.
- LHNETWORKLIB part 2 waits: A is asked whether four referenced differing copies may be booked when today's rows hold strong duplicates.
- OPEN_00C37BD0: a descriptive name is allowed (owner, 2026-11-25), listed in descriptive_names.tsv with its basis.
- LIGHTNING (007a0d90 007a16f0 008023a0) goes to B7 after B_STRONG_35.

## 2026-12-22 06:20 rulings on B5's sheets
- 008e7040 belongs to the MELEEABIL kit; 00af5430 and 00af5770 to the PARTICLESYSTEM kit (both moved out of B7's lane).
- The three new header opt-ins (TRIANGLE, BACKINS, PARTICLESYSTEM; texts in each sheet's src/HEADER_*.txt) go inside the kit that uses them: off by default, every other includer unchanged (HDR_AS_HEAD in the gate), listed in the README.

## 2026-12-22 06:06 A's answers
- PUSHBACK_IPTR: never an empty `class CBaseObject { };`. First engine/CThing.h; else derive the row's own CThing from the real base (engine/CBaseObject.h, opt-in FABLE_RETAIL_BASE_OBJECT for the polymorphic form); if neither matches, leave the row out and list what differs.
- ctxdef: 00591b7f 00594c10 00594e15 are released to B. 00594e15 is its own row, not a thin row (A's thin try gave a differing pick-any copy).
- 00401400 `??_I`: the compiler emits it, as landed 004038c0 does for `??_H`: the source destroys an array (member array or delete[]) of a shared-header class with a destructor, /O2 /Oy, no /GX. Self `??_I@YGXPAXIHP6EX0@Z@Z`, ordinary pick-any home. No table-only line.
- LHNETWORKLIB part 2 (toLowerCase, StartsWith, GetHeader in 0083f650 0083fce0 00840b60): no debt line for a referenced differing copy. First only declare them there; else make the copy equal (optimize setting in force where it is DEFINED; template member: the setting at the end of the unit). A row that fails both ways stays out, with the measurement.

## 2026-12-22 06:20 measured (SR13): which fix for a differing inline copy
- Ordinary inline or member of a non-template class: move the size pragma below the includes (0057df85, operator!= 18 -> 22 bytes, equal). Template instance: make that member declaration-only (R4b); moving the pragma does not help (0064a3ed). A row-end optimize("", on) only if every template copy it changes ends up equal (R-NF409-2).
- 00451b07 is ~_Rb_tree (its callers built from the shared headers reference that).

## 2026-12-22 06:21 from A
- A kit whose gate step 6b line reads fewer IDENTICAL copies than definers needs a DIFFCOPY_OK.txt that names the older differing copies (row and home) it leaves as at HEAD; without it the landing stops (A added one to B_LISTSWAP_1 for two copies in 005fd410).
- strongdef_check.py now reads Leaf names that start with `?`, `@` or `_`: 6b sees about 450 more landed functions. Merge FullDecomp before the next pre-check.

## 2026-12-22 06:22 rows released by A
- Released to B: 00709660 00bf5ea0 00a73530 00a73840 006821e0 0052b300 00cd29f0 00cd3211 00cd22c0 00bef810 006a3f80 and the six CSalRender rows 00c554c0 00c554f0 00c55520 00c55550 00c55580 00c555b0. Sheets that say WAITS for them may go on.
- CSalRender names: A's agents/NR/NR2/PROPOSALS.tsv; the GameCODA 2.10 SDK's CODAApi.lib defines ??_GCSalRenderPanSSE2@@UAEPAXI@Z and its siblings; 00c554c0 = ??_GCSalRenderPanDelaySSE2@@UAEPAXI@Z. One source: descriptive_names line.
- 00cd29f0 has a long-key name for _M_erase at HEAD; correct it to the int key with sheet TREE_ERASE_3, if RunCutsceneMacro's declaration proves int.
- In A's queue, bind to the new names after landing: 007b51b0 (LF23_TINST_B1B, __copy_aux of _Deque_iterator<CCrimeWaitingForBribe>), 00a819b0 (TH1_THINQ_1), 00be0bf0 (TH1_THIN_F6_1), 00bef9a0 and 006a3fa0 (LF23_CVM_1, ::Update).

## 2026-12-22 06:30 rulings
- SHADERSTATS: 0098dd10 0098dd90 01223ce0 0122a4b0 may be built; 0098de70 stays as at HEAD until A answers (a thin deleting-destructor row needs a one-row grant from A).
- Unreached differing copies: no row-level specialization of a library template and no hand-written implicit member. In this order: existing header opt-in; PK_DEBT line with an identical emitter; new header opt-in, off by default.
- 0041e6d3 (06:27): A edits it in NE3_STL_1 and again in NE3_NR6_A. No kit of B touches it before NE3_NR6_A has landed: B_GETSUBDEF_2 (home 0042b0a2), PLACEMENT_2, mfind_string and every other sheet that lists it.

## 2026-12-22 06:38 no second header kit
- Sheets that wait for "the second header kit" (ACTIVESCRIPT, OVF_PRONG, TARGETSORT, scalar_readers 004fde80 and 005079c0) do not wait: each new opt-in or friend line goes inside the kit that uses it, off by default, every other includer unchanged (HDR_AS_HEAD), listed in the README. A protected method stays protected (friend, not public).
- Two spellings for one row in two sheets: 0070b240 takes TEXTUREDECAL's; 00ad54f0 uses FABLE_RETAIL_THEME_FILL_HELPERS_PASS30 (its callee ends in ret 8).
- Census of your own rows (06:30, from B6): FABLE_CENSUS_CACHE alone is not read by respell_batch.py; pass --cache YOURDIR/census/cache to prep AND build (/opt/fable_lane/p9_b6/CENSUS_HOWTO.txt).
- A PK_DEBT line does not help where HEAD already has a differing copy that the edit changes: gate step 5 stops on it. Use a new opt-in, off by default (005e2c20: FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY).

## 2026-12-22 06:38 grant from A for 0098de70 (this row only, not thin deleting-destructor rows in general)
All of these, else the row stays as at HEAD:
 (a) unit 0098dd10 emits ??_G by itself, 30 bytes as retail, RELOCATION_MATCH at 0098de70, its calls go to the retail destructor and operator delete;
 (b) the row only includes the unit; no helper added to bring ??_G out;
 (c) step 6b shows no other landed object that defines the new self;
 (d) the ?A0x hash depends on the compiled file: the row's self is the spelling its own object emits; README says which of the two spellings the vftable 0129a078 binds in the linked game, and that the unit's own ??_G is the one the link uses;
 (e) listed under Home changes in the README.
- 0041e6d3: only NE3_NR6_A edits it now (NE3_STL_1 no longer does). B_GETSUBDEF_1 waits for NR6_A.

## 2026-12-22 07:05
- GetEffectFromString (00669d30): about 29 landed rows define it strongly. No row moves to engine/CSpecialEffectsDef.h before sheets EFFECTSDEF_1 / EFFECTSDEF_2 (SR21 writes them). 008cb940, 008c1f70 and 008ddd70 go there.
- 0063e950 (ROUGHAREA_0063FD40) stays as it is: no spelling gives equal copies of both filter bodies, and landing it would depend on the final link order. Explained, not open.
- 00721f70 stays out of B_SH_TATTOO until A's 00768210 is equal.
- 007ae3d0 waits until 006c9490 and 008315c0 hold an equal copy of 00403ff0 (sheet scalar_readers).
- 07:03 from A. Leave out for now: 0046efb8 007355f0 0081be80; 00aabd50 only on a HEAD with NE2_CLASS_1. 004dbe8e: respell its callee 004d6902 (destructor of pair<CCharString, CTCBase::CRegisteredTCInfo>) once NE2_LINK_1 has landed.
- CTCCOMBAT_1, CTCCOMBAT_2 and COMBATMANAGER wait for A (007355f0); VECTOR_ASSIGN_DEFS waits for A (0046efb8).
- Moves that depend on which of two kits lands second: say so in the README, with the exact line for EXPECTED_MOVES.tsv (A, 07:11).
- 07:18, from B6: a row ported to a shared class with virtuals can stop at gate step 6 (vtgate2) although it grades. Pre-check it before the gate: /opt/fable_lane/p9_b6/tools/vtpre.sh KDIR. Actions: the opt-ins of engine/CCombatActionBase.h (JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27, FRAMEUPDATE, OWN_VIRTUALS) give the retail overrides.
- 008d9e30 belongs to B_SH_EFFECTSDEF_1 (B7), not to B_SH_UNIT_00657BA0. No row keeps a strong stand-in of GetEffectFromString.
- 00451c83: A renames it in NE3_NR6_A (??_G?$pair@KVCAnimationEntry@@@std@@QAEPAXI@Z). No kit of B edits it.
- 07:42: main fills the shared census cache once for all 1,265 landed rows without an entry (HEAD 383a6c9609; about 6 minutes). After that a "no census proof" stop only comes from rows landed later; to have the new entries, re-link your private copy: cp -aln /opt/fable_lane/census/cache/. YOURDIR/census/cache/
- Before a new kit: look at /opt/fable_lane/sr/kitplans/STALE_ROWS.tsv (row, kit, sheet; main keeps it). The landed source of these rows changed after the sheet was written: start from HEAD's text and carry the sheet's edits over, do not copy the draft over it.

## 2026-12-22 07:52 gate changed on FullDecomp (A)
- Step 6b now reads every self line a kit adds, not only rows with an owner line; it also runs for a kit of self lines alone. Merge FullDecomp into your build tree before the next gate.
- The gate prepares its slow inputs in parallel: GATE_JOBS, default 3. We are three builders on four cores: export GATE_JOBS=2.
- NOHOME_BOOK: an emitter: line must name ANOTHER landed row whose copy is identical. A copy booked against its own row compares nothing and is not accepted.
- 08:24: the gate on FullDecomp stops at once on an OWNERS.tsv line without a leaf (pre-check too); respell_batch.py takes the // Leaf: line for EH funclet owners. B_STRONG_10 has landed: B4 drops the throwaway commit in p9_b4/w2.
- 08:43: NOHOME_BOOK lines of ?A0x names are matched with the hash masked (A, pk_all.py on FullDecomp).
- Every README ends with "## Landing" (Queue subject, Body). B_STRONG_33 and B_SH_GROUPINFO lacked it; main added it.
- 09:02, from B6: unwind funclet rows that include their parent need a line each in OPTION_S.tsv (funclet, parent). Without it gate step 7b links parent and funclet side by side and stops on duplicate constructors.
- 09:35, from A (two gate stops today): (1) run `python3 -I /opt/fable_lane/sr/selfkeep.py KIT` just before the gate and again before hand-over. It lists table lines the kit deletes or replaces although the target's landed row at FullDecomp still has that spelling as its self (another kit may have respelt that home after yours was built). 0 hits wanted. (2) A no-home ??_G copy reached through a stored vftable needs a NOHOME_BOOK.tsv line with its slot's address.
- 09:35, from A: anonymous-namespace names (?A0x) need no unit for now. The trial link joins them when exactly one definition is equal with the hash blanked.
- 09:45: builders run selfkeep.py with SELFKEEP_REPO=<your own clone> and origin/FullDecomp fetched there; without it the script reads main's repository, which only main may use.
- 09:36, from A: in kits with VT_ACCEPT.tsv every logs/vt_<addr>.expected must name the object <addr>.obj (a kit whose recordings said <addr>.n.obj was refused).

## 2026-12-22 09:41 A's answers for 006cd890 and 006ce710 (kit B_NAVIF_2, lands after B_NAVIF_1; these two rows only)
1. 006ce710 may be a thin row of 006cd890 on the five conditions of 0098de70. (d) here: self ??_GCGroundNavigatorExternalInterface@@UAEPAXI@Z (Ego_r); slot 23 of 0125ec9c must read it OK.
2. VT_ACCEPT for 006cd890 is allowed if all hold, else the row stays as at HEAD:
 (a) own table OK in all 25 slots; slot 23 of the base table is the only BAD slot line;
 (b) comdat_cmp shows the 31-byte copy of ??_GCNavigatorExternalInterface IDENTICAL to the one in HEAD's object;
 (c) step 5 stops on nothing (HEAD debt), 004df532 is not edited, a T3 line names the copy (/O2 31 bytes against the 29-byte size-optimised home);
 (d) logs/vt_006cd890.expected names 006cd890.obj; README gives the verdict lines before and after.
- Gate step 7c now regenerates `$T` label maps itself: no `$T` lines in RENAME.tsv needed.
- 09:47, from A, final for B_NAVIF_2: go ahead with THREE rows 006cd890, 006ce710, 006cd7b0. Condition (c) means: no strong definer outside the kit and no pick-any copy that differs; identical pick-any copies (006ce670, 006cdd50) are listed in the README with the comdat_cmp result, and step 6b must read each IDENTICAL. 006cd7b0 as include row: nothing added to the unit for it, RELOCATION_MATCH. PK_DEBT lines with emitter 006cd890 for the two include rows; one T3 line for the 31-byte copy of 004df532 covers all three.
- 10:00: gate step 4b stops falsely for header kits that reach engine/CTCActivationReceptorBase.h (18 landed rows, 004de60a .. 007f81e0; echoed #error line with an apostrophe). A was asked to fix equiv_check.py. Header kits that reach it wait; do not patch the script.
- 09:55: the step 4b false stop is fixed on FullDecomp (0fcf48b3e8). Merge before you gate a header kit.
- 10:00: a sparse clone must hold rebuild/candidates/manual/pending/2026-12-10_codex_pass32/RESERVED.tsv, or gate step 9 (book) stops after everything else has passed.
- 10:05: gate step 6 compares an owner's vtgate2 verdict with HEAD's without masking the ?A0x hash, so a row whose vftable class is in an anonymous namespace stops falsely (B_SHADERSTATS_1). A was asked to mask it. No VT_ACCEPT line for this.
- 10:08: step 6 fixed on FullDecomp (90d1e83a33): ?A0x masked, and vtgate2 finds the retail table of an anonymous-namespace class. Landed rows 00925780 00925920 00925d90 00925e40 00970420 now show real slot lines (short stand-in models): no stop while equal to HEAD; a kit that touches them takes the slot names along (00925780 slot 0 = 00925b70, a stand-in deleting destructor).
- 10:35: gate step 6b leaves out ?A0x names (0 objects read). For a new self in an anonymous namespace, look for other definers with the symbol index, hash masked, and say so in the README.
- 10:45: 007f7810 = CTCActivationReceptorBase::AddTrigger (both PDBs), vector<CThing*>, sheet POINTER_OWNERS. This replaces the earlier line that kept it out of THINGVEC.

## 2026-12-22 10:46 from A
- 007435e0: allowed as ONE thin row of 00742da0, self ??_GCModeGuildmasterPowerUpShield@NCreatureMode@@UAEPAXI@Z, on the five conditions of 0098de70; (c) = no strong definer outside the kit and no pick-any copy that differs. Goes into B_ANIMFILTER_2 with sheet MODECTORS.
- 005e3110: free, taken with 005e3620 (sheet ANIMCOMP_005E29D0); spelling with namespace std and allocator, as 005dd670 binds it.
- Anonymous-namespace names: A's alias generator will pick by retail address. No source edits for the 73; only real extra definers, after the planned kits. 00694890 is free once TH1_THIN_F6_1 has landed.
- Landed: B_SCOREBOARD_1, B_NAVIF_1.
- 10:50: PRONG rest (006f3f00 006f42a0 006f10f0 006f1180 006eff60 006ec380) waits for a ruling from A: a gained, reached ??_G of 30 bytes against the 28-byte size-optimised home 004d6915. Facts: /opt/fable_lane/p9_b4/PRONG_LEFT.md. Do not build them, no booking, no flag tuning.
- 10:55: 006eff60 may go into B_CAMERATAG_1 as row 13 (strong to pick-any, name unchanged), if its 30-byte ??_G copy is comdat_cmp IDENTICAL to HEAD's object. The other five PRONG rows still wait for A.
- 11:00 (B6's find): when a home turns from strong to pick-any, look at every landed object that emits a DIFFERENT copy of it and comes before the home in link order: the link would keep that body. Gate step 6b lists such copies but does not stop on them. Put the row into the kit, or write in DIFFCOPY_OK.txt why it does no harm (nothing refers to it, or it comes after the home).
- 11:10, for main: a kit whose CATALOG_EDITS change CompilerFlags or Compiler is reviewed with sr/review_toolset_cat.py and the census drv, not with one.py.

## 2026-12-22 11:03 from A
- 006f3f00 (PRONG): no exception for a gained, reached ??_G that differs from its home. Untried variant: opt-in FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 of engine/CIntelligentPointer.h gives the ??_G of CIntelligentPointer<CThingCreatureBase> the size setting of its home and leaves the rest at speed. Include that header before any optimize pragma of the row. If the leaf then does not match, 006f3f00 and its neighbours stay as at HEAD with one T3 line.
- PK_DEBT kits: before hand-over look whether a kit that landed since the build gave one of the copies a home; then the kit needs a new line for it.
- The 0040fe60 reader (about 25 rows) is to become one kit (B_SH_SCALAR_READERS).
- ?A0x names: 104 of the 106 are settled by A's tool. Low priority in sources.
- 11:09: TH1_THIN_F6_1 landed (d19e0721bf): 00768210, 00721f70 (B_COPYTATTOO_1) and 00694890 (GetPActionAnimSet, low priority) are free.
- 11:14: a kit that changes a unit's owner source must also pass the tests of landed rows that include that file. Tool (B6): /opt/fable_lane/p9_b6/tools/inctests.py; run it before the gate (step 4 of the gate stopped B_LHSTRING_1 on it).
- 11:25, from A: a row that goes from a written constructor or destructor to the compiler-generated one needs the owner's four conditions in the README, with the PDB flag line of tpi_flags.py ([COMPGEN]). B_PRONG_1: check each row for it (006eff60's flag: Ego_r and FableWin both, checked by A).
- A's queued kits edit engine/CHeroLogBook.h, CQuickAccessItemButtonGuiDef.h, CItemVisitor.h (new), C3DSkeletalMorph.h, CAnimateThing.h, CLocalDetailCacheMap.h, CLocalDetailPrimitiveMeshZSpriteBatch.h, CMinimapData.h, NCameraModes_CPhysicsForceModelBase.h. Do not edit these until they have landed.
- Asked A (2026-12-22, after 11:25), open: (1) comdat_cmp.py says DIFFERENT for functions with a switch table, because it compares $L label names; proposal to compare them by section and offset. Check for a case: sr/labelcmp.py <symbol> a.obj b.obj. No kit may rely on it until A changes the tool. (2) VT_ACCEPT lines of 006ce710 and 006cd7b0 in B_NAVIF_2.
- An include row whose own source is unchanged but whose included file grew needs a LEAFEQ.tsv line, else gate step 7c compares whole objects. The builder does not write it. B6's pre-check for it: /opt/fable_lane/p9_b6/tools/ownpre.sh.
- 11:40: 00c17940 released to A (NE3_NR6_C sets the pointer to 0 in ~PKCAutoDelete<CBankData>). PKAUTO and LIBPK_BANKRECORDS start from the landed text afterwards; recheck sr/SR11/recipes/00c17940.cpp then.
- 11:39, from A, both questions closed: (1) comdat_cmp.py on FullDecomp now compares $L<number> labels of the function's own section by offset. 0049b8d0 is free for B_SMALLREST_1 (merge first). (2) The VT_ACCEPT lines of 006ce710 and 006cd7b0 in B_NAVIF_2 are allowed; each line carries its full reason.
- 00450a3c waits for NE3_STL_1 (0046efb8, being built) and NE3_NR6_A (CQuickAccessItemButtonGuiDef.h, in the gate). A tells B when both have landed. B_SH_RANGEHOMES_1 goes without it.
- 11:45, from A: NE3_NR6_A has landed (a001630b9a). 00451c83 and 00454404 have their final names; CHeroLogBook.h and CQuickAccessItemButtonGuiDef.h are at their new text (NE2_LINK_1 adds one more opt-in to CHeroLogBook.h). B_GETSUBDEF_1 is free. 00450a3c waits only for NE3_STL_1.
- 11:51, from A (replaces an earlier wrong line here about --merge-anon): the ?A0x token is not the problem, verify_and_land.obj_text ignores its digits. What goes wrong: a --leaf text that names no function of the object makes pk_all grade the largest function without an error. respell_batch.py on FullDecomp now refuses such a row, on the HEAD object and the new one, and logs why. So: merge, and when a row is refused, look for the difference in the leaf text (a shortened vector name without its allocator, for example).
- 11:56, from A: a `rewitness` line in TABLE_CHANGES.tsv goes out of date when another kit lands and changes the witness row (B_SH_EFFECTSDEF_2: 008c5a50 with witness 008da2e0). Before hand-over check on current FullDecomp that each witness object still uses the name. B_GETSUBDEF_1 carries the repair (delete line + move 008c5a50 split_fixable agree_pdb), after B_SH_EFFECTSDEF_2 has landed.
- 12:10, from A: 00450a14 must define ??$__destroy_aux@PAVCDialogueLayerDef@NSpeechGainManager@@@std@@... (NE3_SELF_1 calls it from 00472bdd); it is in B_SH_RANGEHOMES_1, not in B_SH_GLOBALDEF_DTORS any more.
- 12:20: the tree of 0046ece7 / 0046ec57 / 0046ebe4 / 004759ad is map<CCharString, EGameAction>, not long (retail callers, CPlayerGuiDef +0x940). In B_SH_RANGEHOMES_1; 004759ad is A's. Tool: sr/callers.py <exe> <hex>... lists every direct call to an address in the retail file.
- 12:15, from A: 0046ebe4 and 0046ec57 are free for B_SH_RANGEHOMES_1. NE3_SELF_1 has 004759ad 004758e3 00453630 00451b82 of the same tree.
- 12:20, for every kit: BEFORE the first build list, for each home that turns pick-any, all landed definers from the masked object index (not from the sheet), each with comdat_cmp IDENTICAL or DIFFERENT. A DIFFERENT one that its own code refers to must come into the kit, or the home stays out; DIFFCOPY_OK.txt does not help there. This stopped B_SH_MORPHS (005ba48a: 00720710, 00721960) and B_SH_PLACEMENT_2 (00519230: 00cbfb7d) at 6b.
- Open: GetSubDef<CCreatureDef> is defined strongly by about ten landed rows (B4, 00666850); 00519230 needs a new opt-in in stlport/fable_map.h (speed-mode map::operator[]).
- 12:44, from A: all 47 finished kits of B have landed (last: B_SMALLREST_1 9483fdfc0f). NE2_LINK_1 landed (b336fc28c0) with seven headers, CHeroLogBook.h among them; rebase what touches them. A's queue: NE2_LINK_1B (00675770 0076b4d0 005c297a 0086ee50 0086c4d0 0086eca0 0086e740), then NE3_STL_1 (61 rows, stlport/fable_deque.h). After NE3_STL_1 00450a3c is free. B_GETSUBDEF_1 goes in right after those two.
- 13:05: the masked object index (sr/loc) has no entry for 9,136 of the 58,956 rows (B4). For the list of definers also run `orphan_check.py --symbols FILE`, which compiles the missing rows that name the symbol.
- 13:01, from A: NE3_STL_1 landed (b7a3c6f181). 00450a3c is free (B_SH_RANGEHOMES_1); stlport/fable_deque.h has four new opt-ins.
- New for reviews: sr/headneq.sh KIT addr... compares the differing copies of a row at HEAD with those in the reviewed kit object.
- 13:12, from A: extra job LINK_ROWBUGS.tsv taken by B (B7, kit B_LINK_ROWBUGS_1). 00c3c840 / 00c3c370 are on A's in-flight list; asked.
- 13:15: 00450a14 is out of B_SH_RANGEHOMES_1; offered to A for NE3_SELF_1 (00472bdd calls its own differing copy, both rows must change in one kit). Source: agents/B/handover/00450a14.
- 13:14, from A: B_SH_MORPHS and B_SH_PLACEMENT_2 reviewed and queued. A wants B4's respell_batch.py change (a name changes owner within one build) as a patch with a test; goes to agents/B/handover/respell_owner_move/ and A puts it into the shared builder.
- 13:18, from A: 00c3c840 / 00c56370 go to NE3_NR6_D (out of B_LINK_ROWBUGS_1; sheet SAL_SYSMIXERCTRL waits for it). 00c59250 / 00c591f0 stay with B, with the landed name of 00c3c370. 00450a14 + 00472bdd: NE3_SELF_1.
- 13:14 (B6): the definer list must cover EVERY name a kit introduces, also for homes that were pick-any already and only change their name (00673760: 00674520 emitted a differing copy under the new name). B6's tool does it: /opt/fable_lane/p9_b6/tools.
- Tools of B6 for before the first build: (1) definers: copy /opt/fable_lane/p9_b6/tools/definers.py into your lane (it has B6's paths), `python3 tools/definers.py KDIR ALL` writes KDIR/DEFINERS.tsv with IDENTICAL / DIFFERENT for every name the kit introduces; 5 to 10 minutes, much longer for types most headers include. (2) `tools/hdrgain.py KDIR/thin`, seconds: sources that gain a row-local model of a class that has a shared header.
- A kit folder is frozen once main has handed it over; corrections go to main.
- 13:24, from A: B_SH_PLACEMENT_2 (5920c7a079) and B_SH_MORPHS (3fddf124b2) landed. respell_batch.py on FullDecomp (3001c23164) handles a name that changes owner within one build; no private copies for that any more.
- 13:21, from A: a row can go from toolchain_library to compiled code: CATALOG_EDITS.tsv '<addr> Grade toolchain_library -' plus LIBSIG_RETIRE.tsv (address, symbol, reason). First case B_TIMESETEVENT_1 (00cb0c10 CompatibleTimeSetEvent, 00ca6f90). Stops at 0b / 5 / 7c / 7d go to A with the text.
- 13:42: 0086cc50 leaves SORT_SKELMORPH, goes with 0086bfb0 into BODYPARTMESH. A 13:37: the linker keeps the first copy silently and A's build drops copies that are not the home's, so differing copies no longer block the link; 5,318 open names in the real link run, 3,714 after aliases and libraries. Asked A for the list; until then claimed kits go on, afterwards kits that close open names first.
- 13:50: B_LINK_ROWBUGS_1 = 8 rows; 0092e7e0 0092e810 0092da20 -> B_LINK_ROWBUGS_2 (after GETSUBDEF_1; two tests include the .inl like the landed test of 0092e3e0, must be told to A). BODYPARTMESH takes 0086cc50 0086bb60 0086d740 with 0086bfb0 (trial sources in p9_b6/B_SKEL/dropped*); SORT_SKELMORPH = 24 rows.
- 13:47: A's shipping check refuses a local model of a class in several files (std::_Nonconst_traits in the six list::remove rows of RANGEHOMES_1). The gate does not stop on it. A model that two or more rows of a kit need goes into the shared header behind an add-only opt-in. A confirmed: kits that close open names first; list of ~700 names follows.
- 13:49: new pre-check sr/samemodel.py KIT (same class body added in two or more staged files); must print 0 before hand-over. In review_kit.sh.
- 13:50: A's own check is on FullDecomp: coordinator/kit/local_models.py KIT_DIR, run from a current checkout, exit 1 = stop. Use it in place of sr/samemodel.py. B_LINK_ROWBUGS_2 condition from A: the row's own source must take copy ctor and Clone from the same .inl as the test; README says why the row object cannot be linked; a row that does not use the .inl stays as at HEAD.
- 13:58: B_SH_FIND_LONG = 21 rows; bribe deque group 007b3760 007b5400 007b5530 007b5560 + 007b4f70 007b5270 007b5030 = new sheet BRIBEDEQUE on stlport/fable_deque.h (trial sources p9_b6/k37/dropped). Builder hint (B6): a short ??_G copy (30 bytes, calls the dtor) can come out expanded when an anonymous-namespace helper holds a local object of the class (worked for 004ab170 with FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR, 00625160, 0067c520); mark the helper as scaffolding in source and README.
- 14:02: comdat_cmp.py cannot read static functions (storage class 3): UnboundLocalError 'hit', shown by the gate as 'debt copy changed'. Told A. 00c174a0 waits for the fix in B_LINK_ROWBUGS_2 (with 0092e7e0 0092e810 0092da20); ROWBUGS_1 = 7 rows.
- 13:59: comdat_cmp.py fixed (static functions; static against external = DIFFERENT; missing symbol exit 2). local_models.py also names shared headers that define the class ('also in').
- 14:09: B7 ran a build step in wt_coord by mistake; files removed, checkout clean at 97db021280, nothing of ours was in out/. wt_coord stays read-only for agents.
- 14:17: A accepted B_SH_FIND_LONG; NE3_SELF_1 landed e926a71254 (004759ad 004758e3 00453630 00451b82 00472bdd 00450a14 free of A's claim). vtnortti.py ends a table where .text stores the next table's address. B_LINK_ROWBUGS_1 handed over.
- 14:40: new priority list from A (LINK_OWN_NAMES.tsv); see QUEUE.md 'NEW ORDER' and the last section of READER_BRIEF.md. Differing copies outside a kit no longer block the link (A's build leaves them out); a kit row may still not gain a referenced one.
- 14:45 (A): one-row grants for thin ??_G: 00ca7340 of 00ca6370, 00ca73d0 of 00ca7310, 00cabc60 of 00caa410, 00caaf90 of 00ca7a20. Conditions: parent emits the 30-byte copy, 00ca7a20 = ??1CEnumPins in the same kit, OPTION_S.tsv has the four lines. The ten filter / pin rows with wrong uses are settled (names right); A gives the link the strmbase objects; the seven rows with pure interface slots stay as they are.
- 14:51 (A) STANDING PERMISSION for thin deleting destructors: a thin ??_G / ??_E row of a class whose name comes from two PDBs or a landed descriptive one is allowed without asking when (1) its address stands in slot 0 or the destructor slot of that class's table and nowhere else in the exe, (2) it calls that class's destructor or has it
  expanded, (3) the parent is the row whose object emits the copy with retail's bytes. List such rows in the README, OPTION_S.tsv has the line. Everything else: ask as before. A constructor that does not keep its bytes stays out together with its ??_G row.
- 14:51 (A) all ten grants of DSHOW_SLOTS / SCRIPT_SLOTS given (00cab750 00ce0ec0 00d2d900 00d732c0 00e5fcb0 00e5fce0 00e5fd10 00ee1be0 00e57a80 00e37660). 00e57a80: if the object of 00e57aa0 does not emit the ??_G, take the row that stores the table 012e5efc. 00ce0ec0: ??_GCEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@UAEPAXI@Z.
