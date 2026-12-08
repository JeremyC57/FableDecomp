# B12A run-7 landing, 2026-12-08 (Account B): 0x00500540 CWorldMap::LoadRegion

RELOCATION_MATCH + test PASS (a mutant fails), strict headers; 16 grades. One warning, RELOC_NAME on 0x006BB2F0: the landed row there is
named CXMVPlaybackInfo::CXMVPlaybackInfo (a local model), but it is `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z` (7-byte body
`mov byte ptr [ecx+18h],0 ; ret 4`; Ego_r game_time_manager.obj order IsDay 0x006F6A60 -> SetAsUsingVillageTime 0x006F6A90 matches retail
0x006BB2C0 -> 0x006BB2F0; FableWin's LoadRegion calls it at 0x01C86E5F, retail at 0x00500876). Queued in NAME_FIXES_QUEUE (acctB_b12a7).

What matched (FableWin forms): `level_files.back()` on each of the four fill statements; the `while (load_type == WAIT_FOR_LOAD &&
PLevelLoader->IsBusy())` wait loop; IS_THING_ALIVE at all five sites (with the repo opt-in FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT;
this fixed the frame-slot order); ~CLevelFiles left implicit (new FABLE_RETAIL_CLEVELFILES_IMPLICIT); the same-TU forms FABLE_RETAIL_CARRAY,
CCOUNTEDPOINTER_RELEASEDATA and RESET_NOINLINE.
Pick-any: 22 EQ / 0 NEQ (pickany_vs_retail) and every code copy EQ in the pk table form; the two data COMDATs (CIntelligentPointer<CThing>
vtable, "bitset") equal retail. The leaf-called _M_insert_overflow<CLevelFiles> 0x0051A430 and push_back<CLevelFiles> 0x0051AE60 equal retail
through FABLE_STLP_OUTOFLINE_UNINIT_FILL_N (as the same-TU 0x00501150), FABLE_STLP_OUTOFLINE_UNINIT_COPY and the shared
FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27 (__forceinline _Construct; leaf unchanged with or without it): line 2 is
`// Inline-budget:` (owner 2026-11-08 rule; five landed rows already use the opt-in).
Headers (add-only, pin_asserts 0): engine/CEnvironment.h SETREGIONTHEME_INLINE, engine/CLevelLoader.h CLEVELFILES_IMPLICIT,
engine/CGameTimeManager.h SETASUSINGVILLAGETIME, engine/CTCDParticleEmitter.h ATTACHTOCAMERA (evidence in HEADERS_00500540.md).
Note: the landed owner 0x0050F980 defines ~CLevelFiles explicitly on a local model; this row's implicit COMDAT has the same name and equals retail.
