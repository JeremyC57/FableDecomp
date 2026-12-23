# B_LISTNAMES_1: list, vector and animation event name functions take the names their callers bind

Account B link-first kit (B6). Built at 45567bd8e1. Gated at b252b54f6c. Four add-only header opt-ins.

**Problem.** Nine rows stood under propagated or made-up names (row-local lists and vectors, a render helper, an "event query", a free function for a deleting destructor). Their callers bind the real names or a stand-in of their own, so references to them had no landed definition.

**Fix.**

| Row | Now | Shown by |
|---|---|---|
| 0x00471B73 | `list<COpinionTransientOffset>::operator=` | COpinionDeedEffectsDef::operator= 0x00471A77 calls it for the member Effects and binds this name |
| 0x00471BE9, 0x00471C19 | `erase(first, last)` and the range `insert` of that list | both called by 0x00471B73 only; the second calls `_M_insert_dispatch` 0x00471C40 |
| 0x00656EF2 | `vector<pair<C3DVector, CCharString> >::push_back` | CDrawMiniMap::UpdateRegionExitNames 0x0064DD9A binds this name; the element has 16 bytes |
| 0x006588DC | `CTCVillage::IncreaseHeroEnemyOfGuardsUntil` | Ego_r.pdb and FableWin.pdb; was on a class CTCVillage_Retail |
| 0x006F9B20 | `NAnimationEvents::CManager::GetEventNames` | Ego_r.pdb and FableWin.pdb; calls the next two |
| 0x006F9240, 0x006F9AC0 | `GetEmbeddedEventNames`, `GetExtraEventNames` of that class | Ego_r.pdb and FableWin.pdb, both private |
| 0x00729A00 | deleting destructor of CTCCreatureExpression | slot 0 of the class table 0x012665CC |

- 0x00729360, the constructor of CTCCreatureExpression, keeps its name and stands on the shared class now. It is written out and stays strong.
- 0x00456DA4 (deleting destructor of COpinionDeedEffectsDef) keeps its name. Its object held a differing copy of 0x00471C19 (39 bytes, home 30), which the implicit list copy constructor uses. Two opt-ins at HEAD make the copy equal to the home.

**The thin row 0x00729A00.** The class name is in Ego_r.pdb and FableWin.pdb. The address stands in slot 0 of the class's own table and nowhere else. It destroys ExpressionStates (0x00729900) and the base (~CTCBase 0x00686830) and calls operator delete. Its parent 0x00729360 is the row whose object emits it beside the class table, with retail's bytes.

**Headers.** All off by default.
- stlport/fable_containers.h: `FABLE_RETAIL_STLP_LIST_ERASE_FORCEINLINE`, two lines in front of `list::erase(iterator)`. The place is inside the class, so it cannot stand below the last line. `#line 2409` further down is untouched; preprocessed with abort() as fixtureAbort(__LINE__), both calls keep their numbers (1165 and 2410) with and without the patch.
- engine/CTCCreatureExpression.h: `FABLE_RETAIL_CTCCREATUREEXPRESSION_CTOR_DECL` declares the constructor and the class's four own virtuals.
- engine/NAnimationEvents_CManager.h: `FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_EVENT_NAMES` declares the two private members.
- engine/C3DAnimationStats.h: `FABLE_RETAIL_C3DANIMATIONSTATS_GETALLEVENTNAMES` declares GetAllEventNames 0x00A4EF90. The size assert was pinned to its line already.

**Home changes.** Strong to pick-any. Homes: 0x00471B73, 0x00471BE9, 0x00471C19, 0x00656EF2, 0x00729A00. Four are template instances, 0x00729A00 is compiler-generated.

**Copies.** No landed object outside the kit holds a differing copy of a name the kit gives (OUTDIFF.txt).

**Test.** 0x00471B73, 0x00471BE9, 0x00471C19, 0x00656EF2, 0x006588DC, 0x006F9240, 0x006F9AC0, 0x006F9B20, 0x00729360 and 0x00729A00 have new tests that run the row's own function; the old ones checked a model of it. All eleven rows' tests pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH. For each reference the name was also compared with the name retail's target has after the kit: none differs.

**Debt.** None.

**Left.**
- 0x00A4EF90 has no line in self_symbols.tsv; 0x006F9820 binds it as GetTimingEventNames.
- 0x0064DD9A (UpdateRegionExitNames) still holds its own differing copies of template functions; a trial is kept for a later kit.
- 0x00787F29 (CTCMeleeTrap::InitialiseStrikeAnimation) holds a second strong definition of `CBasicString<char>::operator==` 0x004A93C0 that differs from the home, as at HEAD. Its cure is ready; it waits for 0x0064DD9A, whose code refers to another differing copy (33 bytes, home 34) that would then count.

**Moves.** EXPECTED_MOVES.tsv (13).

## Landing
- Queue subject: `land: 11 rows, list, vector and animation event name functions take the names their callers bind, 13 tracker moves`
- Body: `Link-first (account B, B6, kit B_LISTNAMES_1): three members of list<COpinionTransientOffset>, a vector push_back, three members of NAnimationEvents::CManager, CTCVillage::IncreaseHeroEnemyOfGuardsUntil and the deleting destructor of CTCCreatureExpression take their real names. Leaves unchanged; one add-only opt-in each in stlport/fable_containers.h, engine/CTCCreatureExpression.h, engine/NAnimationEvents_CManager.h and engine/C3DAnimationStats.h. Built at 45567bd8e1.`
