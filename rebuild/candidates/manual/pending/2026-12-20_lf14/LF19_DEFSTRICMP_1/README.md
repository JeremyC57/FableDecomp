# LF19_DEFSTRICMP_1: 0x006AEB10, the _stricmp def-string compare, becomes CDefString::EqualsCaseInsensitive (FableWin) and leaves ??8CDefString to 0x004B7980; its only caller IsHeroPerformingExpression binds it by that name (group-1 collision cleared, the made-up namespace spelling retired)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF19_DEFSTRICMP_1.tsv`, `logs/edits.patch`). Built at 2be409608c. Gated at 2be409608c: `KIT_LF19_DEFSTRICMP_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x006AEB10 `?EqualsCaseInsensitive@CDefString@@QBE_NABVCCharString@@@Z` (was `??8CDefString@@QBE_NABVCCharString@@@Z`); 0x008953A0 `?IsHeroPerformingExpression@CGameScriptInterface@@UBE_NABVCCharString@@@Z` (self unchanged): its call to 0x006AEB10 binds `?EqualsCaseInsensitive@CDefString@@QBE_NABVCCharString@@@Z` (was the made-up, unresolved `??8CDefString@N_006aeb10@@QBE_NABVCCharString@@@Z`).

**Headers.** engine/CDefString.h: guarded, default-off opt-in FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE declaring `bool EqualsCaseInsensitive(const CCharString&) const;` (FableWin 0x021F4A90; declaration only, add-only, no layout change). Both rows opt in; 0x006AEB10 defines the member on the shared class (a member definition reads the private TablePos), 0x008953A0 calls it.

**Basis (main ruling): one PDB plus body and import evidence.** EqualsCaseInsensitive is in FableWin only (one PDB, used as proven, no descriptive line; owner 2026-11-30). The three points of the evidence line: _stricmp here versus inline strcmp at 0x004B7980; FableWin's own ??8 is a different function from its _stricmp EqualsCaseInsensitive; Ego_r's IsHeroPerformingExpression expands the same _stricmp call at the one call site this body has.
**0x004B7980 keeps ??8CDefString@@QBE_NABVCCharString@@@Z** (reloc_bindings target 0x004B7980) and its 12 callers' bindings stay; the kit does not touch it.
**Made-up spelling retired.** 0x008953A0 declared the compare on a namespace-local model (namespace N_006aeb10) to avoid the shared ??8 spelling; the retype drops the namespace and calls EqualsCaseInsensitive. A census grep (current-sha entries) finds ??8CDefString@N_006aeb10@@QBE_NABVCCharString@@@Z in no object but 0x008953A0's, so after the kit nothing references it.
**Shared headers (main's option (b) after ship.sh stopped the first form).** Both rows now use the shared models: 0x006AEB10 includes engine/CDefString.h + fable_string.h (CCharString::GetAsCharArray, ?NullChar@CCharString@@1DB = 0x0129AAF4) + fable_definition_table.h (GDefStringTable, GetStringAsCharArray via FABLE_RETAIL_CDEFSTRINGTABLE_ASCHARARRAY); 0x008953A0 drops its row-local CCharString (and its CBasicString / CCharStringData helpers) and its CDefString and includes fable_string.h + engine/CDefString.h. Both re-probe RELOCATION_MATCH with the same instruction bytes and callee relocations as HEAD (plus the new binding); the only new pick-any copies are unreached no-home or EQ (GetAsCharArray EQ at 0x00403A10, GetLength EQ at 0x00403A00). Three local models leave, none added.
**Rows.** Both probes grade RELOCATION_MATCH. The opt-in is add-only and default-off, so the header's other includers preprocess unchanged (gate 4b).
**Exact binders.** No row binds 0x006AEB10's exact HEAD spelling except through 0x004B7980's binding (that spelling stays on 0x004B7980); the one call into 0x006AEB10 is 0x008953A0's, retyped in the kit. Nothing LEFT.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** the CDefString.h opt-in above.

**Link items cleared (2).** group 1 collision cleared: ??8CDefString@@QBE_NABVCCharString@@@Z (0x006AEB10 leaves it to 0x004B7980 for its own FableWin spelling); unresolved binding resolved: 0x008953A0's call now binds 0x006AEB10 (was the made-up ??8CDefString@N_006aeb10@@QBE_NABVCCharString@@@Z).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 006aeb10 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 0x006AEB10, the _stricmp def-string compare, becomes CDefString::EqualsCaseInsensitive (FableWin) and leaves ??8CDefString to 0x004B7980; its only caller IsHeroPerformingExpression binds it by that name (group-1 collision cleared, the made-up namespace spelling retired), 2 rows, 1 tracker moves (LF3 kit LF19_DEFSTRICMP_1)`
- Body: `The case-insensitive def-string compare stops sharing the equality operator's name: it is CDefString::EqualsCaseInsensitive, as FableWin names it, and the hero-expression script check calls it by that name. Built at 2be409608c: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
