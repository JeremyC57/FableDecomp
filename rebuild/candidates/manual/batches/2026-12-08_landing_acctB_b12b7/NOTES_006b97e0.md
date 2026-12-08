# 0x006B97E0 -- MATCHED, PICK-ANY CLEARED (B12B run 6): leaf RELOCATION_MATCH, every leaf-referenced copy EQ, vland strict PASS (41 grades)
Run 6 (4 grades: g1-g4; ATTEMPTS.log):
- _M_insert_overflow 0x006BAA90 (ours 258 v 240): + FABLE_STLP_OUTOFLINE_UNINIT_COPY + FABLE_STLP_OUTOFLINE_UNINIT_FILL_N +
  FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL (existing defines; visible noinline __fastcall helper bodies = the landed owner's shape).
  Leaf-neutral (g3 RELOCATION_MATCH); copies overflow 240 EQ, __uninitialized_copy 0x006B8DA0 / __uninitialized_fill_n 0x006B8DE0 /
  __destroy_aux 0x004AD9E0 EQ (pk/pk2.py).
- GetDef 0x006B9D90 (ours 116 v 108): the residue was not a null test (retail tests before the AddRef too) but the source handle's pointee
  read once into esi (Assign) and the temporary's release re-testing it; retail re-reads [esp+8] after the Release and after the AddRef =
  existing FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD (landed recipe of GetDef<CConfigOptionsDefaultsDef> 0x00410890, identical bytes).
  Alone (g1/g2) it makes GetDef cheaper and VC7.1 then expands loop 1's site too (DIFFER 1486). With FableWin's own for-scope form on ALL
  FOUR loops (g4) the per-site split returns: loop-1 GetDef called, loop-2 expanded, allied lower called, enemy lower expanded = RELOCATION_MATCH.
  The old Inferred line (scope on 3 of 4 loops) is gone: the source now follows FableWin's loop form exactly.
- Pick-any (pickany_g4.txt + pk/pk2.py on exp/g4.obj): GetDef 108 EQ, _M_insert_overflow 240 EQ, helpers EQ, DeleteData EQ, LowerBound EQ.
  Remaining NEQ are NOT leaf-referenced, same four as run 5 (debt on landed owners): _Rb_global _M_increment 0x004292C0 / _M_decrement
  0x004294E2, ??MCCharString 0x009E6530, less<CCharString>::operator() 0x0042AAB3.
- vt PASS; addmatch payload.json / oracle.tsv rewritten; vland strict: RELOCATION_MATCH PASS, 1 WARN RELOC_NAME DeleteData -> 0x006BAA70
  (landed label wrong; NAME_FIXES.tsv line, already queued by the coordinator).
- Checks after the match: exp/g4.obj defines the same code symbols as final.obj (no new or lost COMDAT); the four hdr/ overlays have no
  removed lines against today's repo headers. The old `// Inferred:` line (for-scope on 3 of 4 loops) is replaced by a `// Loop form:`
  line: the source now uses FableWin's for macro on all four loops exactly as FableWin shows it, so the form is sourced, not inferred
  (EXTRA_RULES 2026-11-12 covers unsourced wording only). Coordinator to confirm.
- Header opt-ins: none new (hdr/ unchanged from run 4; the three helper defines and REREAD are existing repo defines).

# 0x006B97E0 -- MATCHED (leaf RELOCATION_MATCH, vland strict PASS) -- PICK-ANY HOLD on _M_insert_overflow 0x006BAA90 (B12B run 5, 37 grades total)
What made it match (symptom -> source form):
- retail mov byte [ecx+0xd],al -> FABLE_RETAIL_CVECTORMAP_CTOR (Dirty(false)).
- enemy-loop expanded lower_bound with inline CCharString compare + call 0x00429950 -> visible bounds (STLP_TREE_BOUNDS_BODY_PASS22) +
  CCHARSTRING_LESS_INLINE + CBASICSTRING_LESS_BODY (exact define set of the landed 0x004B9D00 row).
- allied lower_bound called / enemy expanded AND loop-1 GetDef called / loop-2 expanded -> if(false){} else for (FableWin for-scope
  form) on loop 2 and both relation loops, loop 1 plain (c15; line-2 Inferred note: FableWin shows the form on all four loops).
- 3 SIB swaps movzx [edx+edi] (index first) -> CCRC_ORIGINAL_TYPED_LOOP_PASS27 + CCHARSTRING_GETASCHARARRAY_NULLRETURN (c22).
Source: 006b97e0.cpp (= v/c22.cpp + comments); test 006b97e0_test.cpp (vt PASS); payload.json / oracle.tsv; vland.log: RELOCATION_MATCH
PASS, one WARN RELOC_NAME DeleteData -> 0x006BAA70 labelled _global::DeleteObject_006baa70: the LANDED label is wrong (NAME_FIXES.tsv line,
Ego_r faction_manager.obj S_GPROC32 + FableWin 0x024456B0 both name ?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z).
Pick-any (pickany.txt, final.obj): 21 EQ, 5 NEQ. Leaf-referenced NEQ: ?_M_insert_overflow@?$vector@U?$pair@KV?$CCountedPointer@VCFaction..
(our 258 bytes v retail 240: the TU's STLport body calls the uninit/destroy helpers cdecl; retail fastcall, landed owner models them with
noinline fastcall locals + auto_inline pragmas). Tried: STLP_VECTOR_OVERFLOW_DECL_ONLY (f1), UNINIT_FALSE_FASTCALL_DECL (+DESTROY_AUX_NOINLINE_FASTCALL)
(f2/f3): each moves the LEAF to 1470 and the copy stays NEQ. Coordinator: hold or land with the copy as debt (owner row landed).
Non-leaf NEQ (bound at HEAD by landed owners -> debt): _Rb_global _M_increment 0x004292C0 / _M_decrement 0x004294E2, ??MCCharString 0x009E6530,
less<CCharString>::operator() 0x0042AAB3.

# RUN 4 (B12B, 2026-12-08) -- open, best DIFFER(1372v1438) hunks=64 (v/r5.cpp), 3 grades (count_grades)

- Rebase: the run-3 draft no longer compiled. v/r3.cpp rewrites the prelude onto today's shared headers and existing opt-ins
  (CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE, CWORLD_PEEKDEFINITIONMANAGER, CVECTORMAP_INSERT*, STLP_MAP, STLP_DISTANCE_INPUT_NOINLINE, ...)
  plus 4 add-only overlays (hdr/README.md). The body is the run-3 FableWin form (SUCCESS_ASSERT GetDef statements, ASSERT Find!=end dead arm).
- Grades (ATTEMPTS.log): r3 DIFFER(1162v1438) h95, CCharString::GetCRC called out of line; r4 DIFFER(1399v1438) h88 = + CCHARSTRING_GETCRC_INLINE + CCRC_CALC_BODY;
  r5 DIFFER(1372v1438) h64 = + CCHARSTRING_GETCRC_INLINE + CCRC_BANK_STATEMENTS_PASS27 -> best).
- Residue (r5 v retail):
  1. Frame 0x38 v 0x3c (retail has one more 4-byte slot).
  2. Call order matches retail except the ENEMY loop's set erase: retail = _M_upper_bound 0x004B9D50 | CBasicString<char>::operator<
     0x00429950 (out of line) | erase 0x004B9C10; ours = _M_upper_bound | _M_lower_bound | erase. The ALLIED loop matches
     (upper, lower, erase, insert_unique). So retail's equal_range in the enemy loop has its lower-bound walk expanded with an out-of-line
     operator<, while the allied copy calls _M_lower_bound. That points at the inline budget (second inline of SetAs...), not the header form.
  3. The remaining hunks were not analysed.
- Next levers (advisor order): (a) the fw.txt for-scope pattern (`xor; je; jmp` -> `if (false) {} else for`); (b) the size of the assert dead arms
  (they count against the inline budget); (c) a visible lower_bound body only for the enemy-loop instance (check whether stlport/fable_map.h
  has a visible _M_lower_bound opt-in that leaves _M_upper_bound out of line); /d2inl only after plain C++.
- NAME_FIXES: 0x006B9D90 is bound as the CGameDefinitionManager/reference spelling, but FableWin gives
  ??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z (line added).

# 0x006B97E0 CFactionManager::CFactionManager(const CWorld&) -- open (B12B run 3), 0 grades this run (draft SRC_FAILs on today's headers)

Name: ??0CFactionManager@@QAE@ABVCWorld@@@Z -- FableWin.pdb (0x02442B40) and the recorded draft's Leaf; the catalog / manifest label
`CWorld_InitFactions` (forge-autoname) is a made-up name. One PDB set (FableWin) -> used as proven; NAME_FIXES.tsv line written.

## FableWin map (new; FableWin 0x02442B40..0x02443972, fw.txt; strings decoded)
- Each GetDef is wrapped in a SUCCESS_ASSERT: debug text "Failed success assert on " + "definition_manager.GetDef(global_index,
  &pfaction_def)" (both loops). In release the call stays (statement form, as the draft has it).
- Second loop: ASSERT(Factions.Find(name.GetCRC())!=Factions.end()) (FableWin 0x024431E7..0x02443342) before the faction lookup;
  release form = the FABLE_RETAIL_ASSERT dead arm (fable_assert.h) -> v/a1.cpp. Dead-arm IL counts against the caller-size inline
  budget (fable_assert.h notes), which is exactly the residue family here (retail: first-loop GetDef out of line, Insert expanded).
- Allied / enemy loops: `else` arms with debug error messages "There is no faction called \"" + name + "\", and the \"" + ... +
  "\" faction claims it's allied with it." / "... an enemy of it." -> release: dead arms after the `if (it != end)` tests.
## State
- v/b0.cpp (recorded draft) and v/a1.cpp no longer compile: CGameDefinitionManager.h static assert (line 115) under the draft's
  defines, CBasicString<char>::operator< / Compare specialisations and CDefinitionManager::GetDef template re-definitions clash with
  today's fable_string.h / CDefinitionManager.h. Needs a header-faithful rewrite (shared headers, existing opt-ins) before any grade.

PICK-ANY (pk/pk.py, every emitted copy with a retail address): ALSO leaf-referenced NEQ ??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV..
0x006B9D90 (116 bytes; the run-4 overlay GETDEF_GLOBAL_INLINE body null-tests the def pointer before the AddRef and keeps the out arg in edi;
retail stores and `inc [eax+4]` with no test). DeleteData 0x006BAA70 EQ, LowerBound 0x006B8A80 EQ. Row is HELD under the 2026-11-20 rule
(new differing copies of functions with landed owners) until both copies match. Next experiments: (a) GetDef overlay body spelled so the
copy matches 0x006B9D90 (assignment without the null test), regrade the leaf; (b) _M_insert_overflow with the helpers VISIBLE, noinline and
__fastcall (the landed owner's shape; fable_containers.h ~575-590 noinline fastcall __uninitialized_copy branch, fill_n twin ~640-660,
DESTROY_AUX_NOINLINE_FASTCALL) -- f1/f2/f3 all made something decl-only and all moved the leaf to 1470 (one failure mode).
Coordinator: same-TU sibling 0x006B9610 LoadGameState is landed on CCRC_PASS22_BODY, this row needs CCRC_ORIGINAL_TYPED_LOOP_PASS27 +
GETASCHARARRAY_NULLRETURN (one TU has one Calc body); 0x0129A168 is bound as both g_CRCTable and CRC32TAB.

# RUN 5 (B12B, 2026-12-08)
- c1 = r5 + FABLE_RETAIL_CVECTORMAP_CTOR (retail `mov byte [ecx+0xd],al`, the Dirty byte): kept in every later variant.
- c2 = + STLP_TREE_BOUNDS_BODY_PASS22 (visible bounds): all 4 bounds expanded, ??MCCharString called out of line. c3 = + CCHARSTRING_LESS_INLINE:
  no bound expanded. c6 = + CBASICSTRING_LESS_BODY (the landed 0x004B9D00 row's exact define set): DIFFER(1518v1438) h38 = STRUCTURAL BEST:
  upper called in both relation loops (= retail), lower expanded in BOTH (retail: enemy loop only), GetDef split loop1 call / loop2 expanded intact.
- Measured negatives (no change from c6 unless noted): for-scope `if(false){} else for` on all 4 loops (c4/c5: loop-2 GetDef becomes a call,
  1324) -- FableWin shows the macro on all four loops but retail's splits contradict it at /O2 here; for-scope on allied only (c7) / both relation
  loops (c8); ASSERT as bare if(0) arm (c9); no assert (c10); FableWin error else-arms as dead ASSERT(false) (c11). Both sites are at f>=25,
  so loop-shape / dead-arm nudges move the heuristic score by < 1 unit (advisor).
