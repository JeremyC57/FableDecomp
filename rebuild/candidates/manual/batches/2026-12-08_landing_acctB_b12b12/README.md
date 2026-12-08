# B12B run-12 landing, 2026-12-08 (Account B): 0x00524290 CThingManager::SaveGameState

RELOCATION_MATCH + test PASS under strict headers, 7 grades. Flags `/d2inlT105` (a per-row inline flag, preference 1 of the owner's 2026-11-08 inline
controls; `// Flags:` and `// Inline-budget:` lines). All 168 includers of the two changed headers regrade PASS (5 MATCH, 163 RELOCATION_MATCH).

The old draft did not compile on current headers. It was rebased on the shared headers in the form the landed sibling 0x00524EC0 uses: the PASS30
transfer bodies, STLP_VECTOR_ASSIGN and CCLASSFACTORY. It then follows FableWin 0x01D37E80:
- the `binary` / `version` locals first, then the hero-state swap;
- the dead-arm release ASSERT(IS_THING_ALIVE(hero));
- each loop's iterator declared before its loop;
- GFIntToCharString(version) in the script branch.
`WritePresizedString("UNATTACHED")` through the implicit conversion (not an explicit CCharString temporary) fixed a this/binary register swap.
/d2inlT105 is the smallest threshold that expands both Transfer<long> and Transfer<UHUGE>; stock flags give 1505v1553.

Note for object mode: T105 reproduces retail only with ~CEntityRuntimePersistence declaration-only (with the byte-equal body visible, T105 inlines it
too). The sibling thing_manager rows use stock flags, so the object-grouping build has to reconcile one flag set per object.

Add-only opt-ins (HEADERS_00524290.md):
- engine/CQuestManager.h FABLE_RETAIL_CQUESTMANAGER_RESETPOSITIONOFALLQUESTCARDS (declaration, 0x004AFCA0; FableWin + Ego_r);
- engine/NThingManager_CEntityRuntimePersistence.h FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_DTOR_DECL (declaration of the dtor, 0x0052C4B0).
It also uses the existing STLP_RB_INCREMENT_SIZE_OWNER_PASS27.

Pick-any: one unreferenced NEQ copy, ??$Transfer@J against 0x00431102 (retail's copy there was built /Os). The landed sibling 0x00524EC0 has the same
header debt.

RELOC_NAME warning: 0x0052C4B0 is landed as CKeyedTablePair::~CKeyedTablePair. It is ??1CEntityRuntimePersistence@NThingManager@@QAE@XZ:
- FableWin calls it at the same exit;
- Ego_r names it in thing_manager.obj;
- reloc_bindings already binds it from 0x00523440.
Queued in NAME_FIXES_QUEUE as acctB_b12b12.
