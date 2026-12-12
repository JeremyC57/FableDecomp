# k1 (in-place, 14 PDB respells), rebuilt 2026-12-12 after the container loss

**2026-12-12 fix pass 2: 0x00AEB990 dropped from k1** (coordinator: S1A post pk failed on it, tree reverted). Its respell gave the
same-TU FindVisible stand-in (103 B, strong) 0x00AEB2D0's real PDB name, so pk_all reads it as a gained, reachable NEQ copy of another
retail function (R524-1). Option (a), declaring FindVisible without the body, changes PreparePrimitives' bytes (register
allocation: objcmp DIFF from offset 0xb; $A/x/fv), so the row stays at HEAD (option b): its source, test and table lines unchanged.
Removed with it: its 4 TABLE_CHANGES lines (FindVisible / PreparePrimitives / StartFrame / RenderingEnabled), the 0139950c
DESCRIPTIVE delete, the 3 NAME_FIXES (00aeb550 StartFrame, 00aee560 PreparePrimitives, 00aeb2d0 FindVisible: respelling them would
break HEAD 00aeb990's references; deferred to a later 00aeb990 rework), its 2 DEBT lines. k1 regraded (fx/full.sh k1): 14 rows,
plain 14/14, strict 13/14 (009f70e0 HEADER_POLICY as at HEAD), tests 14/14 PASS, gained holds 0. The text below predates the drop
wherever it says 15 rows or mentions 00aeb990.


Every row was compiled from HEAD (orig/) and from rows/ with work/ccpair.sh, and work/objcmp.py compared the function:
all 15 are SAME (equal bytes, equal relocation offsets and kinds; only target spellings change). Evidence: $A/x/k1c, k1c2, k1v, k1w, k1x, k1y.
Graded 2026-12-12 against Fable.exe (fx/full.sh k1): plain 15/15, strict 13/15 (HEAD strict: 2/15). The two strict
HEADER_POLICY rows (009f70e0, 00aeb990) were HEADER_POLICY in HEAD too; their gates were run on the plain objects ($A/work/g_k1ns).

| row | change | source |
|---|---|---|
| 00744830 | IsPlayerLineOfSight@CTCPerceiveThing (was the shared made-up CTCPerceiveThing_IsPlayerExtendedLineOfSight) | Codex respell/00744830 verbatim |
| 00744870 | IsPlayerExtendedLineOfSight@CTCPerceiveThing | Codex respell/00744870 verbatim |
| 00939ed0 | calls IsPlayerLineOfSight; leaf UAE (virtual); typed intelligent-pointer vtable | Codex respell/00939ed0 verbatim |
| 00947810 | ??$?0VCThingBuilding@@ converting ctor (PDB) | Codex respell/00947810 verbatim |
| 00947840 | IsMealTime@CAIStateGroup_StayNearFoodHall (ABE); emitted pick-any (inline + address taken in an explicit instantiation, GOTCHAS nf88) | Codex respell/00947840 + C32X one-definition fix |
| 00947a30 | calls IsMealTime | Codex respell/00947a30 verbatim |
| 009f7050 | the five CVsyncCallbackTimer statics (Ego_r/FableWin), local `block` (Ego_d) | hand respell |
| 009f70e0 | the same statics; local class model kept (header list ctor not inlined under /Od: 168 B) | hand respell |
| 0049d000 | EEngineInterpolationSet last parameter; shared CEnginePrimitiveWeatherMask.h (+ ID ctor opt-in) | hand respell |
| 004ad700 | CThingSearchTools::GetAllLeafThings<CThingBuilding,vector,CThingFilter_None> via the header body; PeekTypeList@CThingSearchTools | hand respell |
| 006a4f60 | const, vector<C2DLineF>&; calls GetNavigationLineList@CPhysicsMeshObject (0x00A12D20); shared headers (CThingPhysical / CTCPhysicsBase / CPhysicsMeshObject, the 00875F00 define set) | hand respell |
| 00a73d70 | returns const CArray<C2DLineF>&; shared CPhysicsMesh.h (NAVIGATIONLINELEVELS + GET_NAVIGATION_LINES_PASS32) | hand respell |
| 00aeb990 | full Leaf; global CEnginePrimitivePrepareInfo (shared header); RenderingEnabled; FindVisible stand-in unchanged (sha1 6d9e2a56b832 = HEAD) | hand respell |
| 00cbeb1a | AtmosMusicType (Ego_d PUB32); shared CSymbolMap.h (ANIMATION_EVENTS_LOAD_PASS29 for LoadFromFile) | hand respell |
| 00cbfb7d | AtmosMusicType, GlobalCutsceneOverridingMusic (Ego_d PUB32); g_pScriptRunner left alone (GetPActiveProcess respell is +10 B) | hand respell |

Header ports (2026-12-12): 006a4f60, 00a73d70 and 00cbeb1a now use the shared headers (each objcmp SAME against HEAD's object,
renames only the intended ones: $A/x/hp/r2, q_f, p1). Not ported: 009f70e0 (the header's std::list ctor is not inlined: 168 B,
DIFF) and 00aeb990 (HEAD's same-TU FindVisible stand-in and local list model); both were HEADER_POLICY in HEAD strict as well.

One definition (deflink of all S1A objects): the respells give 00947840 and 00947a30 the same PDB name for IsMealTime. 00947a30's
TU inlines the body at one call site, so it emits the out-of-line copy pick-any (sel 2); the owner 00947840 emitted it
NODUPLICATES (sel 1), which a VC7.1 link rejects (LNK2005). The owner now defines it `inline` and takes its address as the template
argument of an explicit instantiation in an anonymous namespace (private member; GOTCHAS nf88 form), so both copies are pick-any
and byte-identical (sel 2, 83 B, sha1 cce0ab5a943d).

Gained copies: one hold, 00aeb990's FindVisible stand-in (strong, 103 B): HEAD's object defines the identical section under the
old spelling (sel 1, 103 B, sha1 6d9e2a56b832 in both), so the respell renames it without adding bytes. gained.py's waiver (equality with the definer's object) does not cover it, so it is a DEBT line (DEBT.tsv), pre-existing. Its new spelling is not the PDB one and not
the landed 0x00AEB2D0 self symbol, so it links beside both.

Tracker (TRACKER_SIM.tsv, with TABLE / CATALOG / DESCRIPTIVE changes): no new split. 00a01b50 stays split_fixable (one spelling
fewer); 00aeb550 and 00aee560 go split_unknown -> split_fixable: their landed self symbols are not the PDB spellings the
respelt caller now uses (NAME_FIXES.tsv; not compiled here).

Tests: every HEAD test of these rows is model-only (none links or includes the row), so the HEAD tests stay (DEBT.tsv: one
R-HOSTMODEL line per row, pre-existing).

Land files (fix pass 2026-12-12): RESULTS.tsv `address verdict old new reason` (15 ACCEPT), grade table in RESULTS.c32w.tsv;
relabel.tsv `address module name` (3 lines = CATALOG_CHANGES); SELF_SYMBOLS.tsv in self_symbols.tsv format (13 lines; 00939ed0,
009f70e0, 00cbeb1a, 00cbfb7d have no line in HEAD's self_symbols.tsv: adds); EXPECTED_MOVES.tsv (17 real moves after the drop). Test column
re-read from RESULTS.c32w.tsv: 15/15 PASS.
