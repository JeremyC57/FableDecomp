# SR4: vector helpers, __destroy_aux, __copy, __find (37 homes)

Every trial compiles in this folder's private tree. Names: PROPOSALS.tsv (37 PROVEN, checker OK). Routes: ROUTES.tsv.
Sources: recipes/<caller>.cpp and recipes/home_<address>.cpp. Header changes: recipes/headers.patch (12 files, add-only, guarded; applies to wt_coord).
RECHECK.tsv is the uniform check over all recipes.

## Counts
- 42 assigned lines: 40 TRIED_OK, 2 UNTRIED (00436ac0 and 00440990 have caller `-`; the homes are right already).
- 4 extra lines: 004a6ab0, 00820e20, 0048d5c0 (outside the lanes, needs a claim) and 00747b80 (the caller behind 007485f0).
- 21 further name fixes: NAME_FIXES.tsv (most are callers' own made-up selves; respell them and their binders in the same kit).

## Recipes that generalise
1. Real T from its engine header + stlport/fable_containers.h + one explicit instantiation of the member. Then pick opt-ins by which helper is called.
2. Overflow with the first copy expanded and the second called: FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26. Both called: FABLE_STLP_OUTOFLINE_UNINIT_COPY.
3. `const` decides the instance: operator= and copy constructor use PBV sources; reserve, range insert and overflow use PAV.
4. Size-mode home (00454404) under a speed caller: declare it (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL). If the caller then loses the dead argument slot
   (reserve 230 v 226 bytes), use a per-type size-mode specialisation instead (engine/CAnimationEntry.h in the patch).
5. Only one element type out of line: a per-type noinline specialisation (engine/CLipSyncFrameData.h). The generic opt-in also stops nested destroys from expanding.
6. The DECL opt-in includes rebuild_abi.h inside namespace std: include rebuild_abi.h first or the build fails.
7. A NEQ copy the leaf never calls: declare it (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY, FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY) or use the existing *_SIZE_BODY opt-in.
8. __find over CCharString: add FABLE_RETAIL_CBASICSTRING_COMPARE_BODY, or both the copy and the caller's schedule differ.

## Not finished
- 00747b80 / 007485f0: Option S unit. One source grades for both addresses. It still carries the landed row's local models (CTCStealth, CWorld).
- 006b4900: also still carries local models of the environment theme classes. Both match; the header port is left.
- 008ab5d0: the home still takes a row-local CScriptThingRef. The caller's copy from the header equals it; the home's own port was not tried.
- 00440990: 19 GetSupportedTypes rows. The one-type row 00bc97c0 matches (recipes/lead_00bc97c0.cpp.txt) but emits a push_back copy unlike 00485ff3.
  The three-type row 00ba6ef0 differs in stack slots only (176 v 176; three spellings tried). Six classes have no engine header.
- 00436ac0: 6 callers under 5 made-up classes. Listed in ROUTES.tsv, not tried.

## Leads, not proven
- 0048cc60 looks like __find_if over CThingHolySite** with binder2nd of a const member function (Ego_r 0x00496310, FableWin 0x01AD7B70).
- 006f10f0 as the PAV instance rests on its only caller, the overflow 0x006F3F00.

## For main
- Claims: 004a6ab0, 00820e20, 0048d5c0; also 00488b20 and 004a0940 if the two for_each rows are respelt.
- 0052b300 and 007677e0 are in A_INFLIGHT and bind homes of this list.
- No new ruling is needed. The anonymous-namespace hash in recipes/004adcb0.cpp and 007485f0.cpp is the trial compiler's; NAME_FIXES.tsv has the PDB one.
