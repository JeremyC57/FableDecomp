# DEF3: run gps_pass22 (13 rows onto GPreviousSelected's PDB form) + b2 (2 CWorld rows) (2026-12-06, Account A)

**Headers.** DEF2's add-only opt-ins CTCInventoryQuests.h `_CLOSEINVENTORY` and CCategory.h `_ASSIGN_DECL` (unchanged at HEAD since DEF3's base
e7ac4d786b). With CTCInventoryTrade.h `_SHOWWARNINGIFNEEDED` the three were regraded together: 215 landed includers PASS (MATCH 42,
RELOCATION_MATCH 173); CTCInventoryTrade.h was then reverted with the showwarning run (below), back to HEAD.

**gps_pass22** (land_check pre / land / HAND / tracker / pk / rename / witness, `checks/`): 0x0048573D, 0x0057770A, 0x005778CA, 0x00587847,
0x00589D30, 0x0059C8AE, 0x0059E2C7, 0x0059F304, 0x005FCE60, 0x00621720, 0x00621C80, 0x0121A6AC, 0x01228E44 now reference 0x013B8A98 as the protected
`?GPreviousSelected@CList@NUISystem@@1V...` (engine/NUISystem_CList.h `FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT`; outside the class through the
inline accessor `GetPreviousSelected`), RN-DEF2-1. This includes DEF2's held previousselected port (0x00621C80 / 0x00621720: CloseInventory /
CloseInventoryPC respelt QAE -> UAE, both PDBs) and the round-six 0x0059C8AE that the coordinator had landed with the non-PDB 2V form. Four rows
(0x00587847, 0x00589D30, 0x0059E2C7, 0x0059F304) lose a leaf-referenced NEQ LowerBound copy their HEAD objects had. Table: DEF2's four lines (delete
the CQuestCard / BaseCloseInventory / __destroy_aux stand-ins, add `??4CCategory@NInventory@@QAEAAV01@ABV01@@Z` 006255b0); HAND rewitnesses
`?g_frontEndNodeList@@3UCNodeList@@A` to 0x0047E07F (its last emitter). land 13 / 0 held, multi-target 22 -> 22; tracker exactly the 2 expected
moves (0x00621C80 / 0x00621720 agree_unverified -> agree_pdb), agree_pdb 33,378; rename OK; witness 1 of 13 rows with a missing pair, control
15/15.

**RN-DEF3-4 (coordinator), pk:** NF532-4 stopped 0x00621720 / 0x00621C80: each object gains pick-any copies of `_List_base<CList*>::clear`
(0x004855A3), `vector<CComponent*>::erase` (0x00485AA7) and `vector<CComponent*>::clear` (0x00485D25) that read NEQ (leafref n, reach n).
Accepted on the RN-DEF6-1 ground: recompiled, each COMDAT is byte-identical, relocations included, to the copy the landed 0x005FCE60 object
already carries (sha1 6e2c0543dea0 / f3b0132252b2 / a09115c0ef5c, 44 / 56 / 40 bytes), so no copy new to the link is added.

**Held: run showwarning (0x0059DABB) and b1 (0x0062B3F0, BEST AFTER it).** Landed, then backed out before commit (source, self_symbols line,
table line, header opt-in restored to HEAD): pk NF532-4, a gained pick-any `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` at 0x004118C0 that reads
NEQ, and unlike the case above it is a new copy: 12 bytes calling `bitset::test` (the /Os form) where the landed model row 0x005ACEDA's copy is
56 bytes, inlined. Needs a form with no new HasTC copy. (DEF3's LowerBound fix, `FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26` +
engine/CVectorMap.h, does answer RN-DEF2-3.)

**b2 (`../2026-12-06_landing_def3_b2`):** 0x0062A9C0 CWorld::EAControlledCreatureLearnExpression and 0x0062A920 EAControlledCreatureTalk,
RELOCATION_MATCH strict, tests passing; every external a PDB spelling and the `// Leaf:` / self of its landed row (the LearnExpression ctor of
BEH4's ctorref, the Talk ctor 0x0062E020 via BEH5's new header). New binding 0x00843470; no address gains a second spelling.

## Rulings on DEF3's questions
1. **RN-DEF3-1: hold.** A leaf-referenced NEQ copy holds a respell even when HEAD's object has it (RN-W2B-1; u3 precedent): 0x0053A0A1,
   0x0053B321, 0x00549440 wait for a form with EQ copies (or the declaration-only STLport opt-ins DEF3 requested).
2. **RN-DEF3-2: yes**, `?g_UIList@@3UCGlobalList@@A` (0x0047D78B) joins the 0x013B8A98 census (queue line updated).
3. **RN-DEF3-3: yes.** A spelling-only change on a row that grades HEADER_POLICY both before and after is "not worse" (BEH2 namefix2 run
   precedent): 0x0041E6D3, 0x00555CF0, 0x005E41E0, 0x00625A20 may come back as a run.
