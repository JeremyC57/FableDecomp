# SR10: rows with no listed caller, FindMostRecentMessage, LHString, game classes

28 rows, all PROVEN in PROPOSALS.tsv. ROUTES.tsv: 94 (address, caller) lines = the 27 listed pairs + 64 further binders + 3 hidden binders.
70 recipes in `recipes/`, all match; 67 are OK in RECHECK.tsv (no new differing pick-any copy). `recipes/headers.patch` only adds
lines (guarded opt-ins, 18 headers). Kit groups: an UPPER CASE key must land together; other rows can land one by one.

## Counts (lines of ROUTES.tsv)
- TRIED_OK 82: OPTIN 65, OWNER 17. TRIED_DIFF 4. UNTRIED 8 (3 of them hidden binders that need no edit).
- Selves that change: 004b74e0, 004b7550, 00566ea0, 005672d0 (AAE), 005c1121, 005c135e.
- Hidden binders of 004ab490 (004b26b0, 0063e950, 00944e80): not reached, only a row-local ~CThingList; no edit for this address.

## Recipes that generalise
1. A declared-only callee often changes the caller: the compiler no longer knows that a local does not escape. Give the shared body
   (visible, noinline) when the home is pick-any; use an Option S unit when it is strong.
2. GetSubDef<T>: visible body + _<T>_SIZE_BODY + CDefPointer _CDEFCLASSBASE_RELEASE_SIZE_BODY (replaces _RELEASE_SELFDELETING_POINTEE).
3. map<CCharString,long> / map<unsigned __int64,T>: fable_map.h with STLP_TREE_MFIND_DECL (or _NOINLINE) + STLP_TREE_CONSTFIND.
4. vector<unsigned long> growth: OVERFLOW_OUTOFLINE + CTHREADEDFILE_ULONG_OVERFLOW_PASS30 + QUICK_MENU_PAIR_ALLOCATE_PASS27.
5. FindMostRecentMessage: FINDRECENT_DECL + _OUTOFLINE, predicates declared, filter constructor bound to its strong home.
6. push_back of CIntelligentPointer<T>: shared CIntelligentPointer.h + PUSHBACK_OUTOFLINE.
7. Size-mode homes in a /O2 row: a specialisation bracketed by optimize("s") (new ones: CAnimFilterNoGroup, CDefPointer<CCreatureDef>, map find).

## Option S units (evidence in ROUTES.tsv)
- LHSTRING, owner 00563480: every row matches alone; the combined unit is not compiled yet. This is the first thing to try.
- PARTICLESYSTEM, owner 00af5430: compiled, all bodies match. ~CDecal 00af7c10 must become a pick-any header body in the kit.
- SHAPEMANAGER, owner 007624e0 (007624e0, 00761200, 00761f40, 00762e10) and CAMERATOOLS, owner 00877840 (008771a0, 00877840,
  00877c40): compiled, every function of both units matches and no pick-any copy differs.

## Not solved
- 0092c5a0: matches, but GetTC<CTCCreatureModeManager> 005cc447 and PeekTC<const CTCEntityEvents> 005d86e5 copies differ (size homes).
- 0090ca60: 287 v 287, 8 variants, `this` and the event swap esi / edi.
- 005bf77d: 324 v 334, needs real bodies of CTCInventoryBase::GetAllItems and GetAllItemsInCategory in one unit; PENDING claim.
- 006e93c0: 137 v 139, 9 variants, node+18h is folded; next try the shared CCombatManager.h set of landed 006e94d0.
- Not tried: 005c1489, 008d04e0 (PENDING claim), 00568440, 0055ecb0 alone.

## Weak points
- Many push_back rows and the 0064a1ae row keep other row-local models; only the binding is proven there.
- NShape::CShape::GetPoints is an inferred name (in no PDB set). 00778b30 has no real name yet.
- Nothing here passed a gate, a behaviour test or the unit checks.

## Rulings needed
- Owner rows of the four units above, and the pick-any ~CDecal.
- Whether opt-ins named after other rows (item 4) may be reused as they are or need a neutral alias.
- Whether 0042bef2 is map::find const (used here, its binder has it) or the tree's find template (the bytes are the same).
