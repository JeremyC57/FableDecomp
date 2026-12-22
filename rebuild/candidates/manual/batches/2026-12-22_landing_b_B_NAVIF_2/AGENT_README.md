# B_NAVIF_2: the CGroundNavigatorExternalInterface constructor binds real names; two members become include rows of its file

Account B link-first kit (B6), strong copies, wave 2. Built at 6e84e0edd8. Gated at 682b86fd49. Needs B_GETDEF_1 and B_NAVIF_1 (both landed). One header edit, a declaration-only opt-in that is off by default.

**Problem.** The constructor 0x006CD890 used row-local models of the creature, its component map, the navigation component and the agent list, so it reached GetSubDef and the static list under names nothing defines. Its deleting destructor 0x006CE710 was a free function under a stand-in name.

**Fix.**

| Row | Change |
|---|---|
| 0x006CD890 constructor | on the shared headers; binds `CDefClassBase::GetSubDef<CCreatureNavigationDef>` (0x006CD2F0) and `CNavigatorExternalInterface::AgentLists` (0x013D2834) by their own names; the self is unchanged |
| 0x006CE710 deleting destructor, slot 23 | include row of 0x006CD890: the compiler emits it with the vtable |
| 0x006CD7B0 GetPNavigatorObstacles, slot 13 | include row of 0x006CD890, which expands this inline member and emits its copy; the self is unchanged |

**Names.** 0x006CE710 is `??_GCGroundNavigatorExternalInterface@@UAEPAXI@Z` (Ego_r.pdb); the RTTI vtable 0x0125EC9C has it in slot 23. It calls the destructor 0x006CDD50 by its landed name.

**Home changes.** Both go from strong to pick-any, bytes unchanged:
- 0x006CE710. Other definers: landed 0x006CE670 (copy constructor) and 0x006CDD50 (destructor) emit the same pick-any copy; comdat_cmp IDENTICAL, both. No strong definer.
- 0x006CD7B0. No landed object outside the kit defines it (gate step 6b).

**Vtables (VT_ACCEPT.tsv).** Before: vtgate2 read both tables of 0x006CD890 BAD, with 2 slots emitted of 25. After: the class's own table 0x0125EC9C reads OK in all 25 slots. Slot 23 of the base table 0x01241D74 is the only BAD slot line: the file's copy of `??_GCNavigatorExternalInterface@@UAEPAXI@Z` is 31 bytes at /O2, and the home 0x004DF532 is the 29-byte copy of a size-optimised file. The copy is identical to the one in 0x006CD890's object at HEAD. 0x004DF532 is not edited. One T3 line names the copy, and PK_DEBT.tsv books it for the two include rows. The include rows 0x006CE710 and 0x006CD7B0 compile the same file and show the same two tables, so VT_ACCEPT.tsv has the same line for each. Account A allowed the line for 0x006CD890; the lines for these two were allowed by A on 2026-12-22.

**Header opt-in (new, declaration only).** CGroundNavigatorExternalInterface.h FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_DTOR, used by 0x006CD890.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x004DD3AD 0x004DF8E9 0x0057ADB8 0x005AD305 0x005B1EFC 0x005D93B0 0x0065F604 0x00665F90 0x0066B040 0x0066BC10 0x00698A30 0x006A2540 0x006CD890 0x006E0BE0 0x0071C2D0 0x0071C360 0x0071D3B0 0x0071D7C0 0x0071D940 0x0071DA70 0x00722590 0x00722740 0x00730A00 0x007355F0 0x00750050 0x00750540 0x0077A180 0x007BD2A7 0x007BDD77 0x007BE7EA 0x007C04A0 0x007E1EB0 0x007E4E30 0x007E5680 0x007ED870 0x007EDBE0 0x007EDD60 0x007EF600 0x007F4D50 0x00847BE0 0x008643A0 0x008B8D30 0x008C0EA0 0x008C0FB0 0x008C4170 0x008C87A0 0x008DA2E0 0x008EC320 0x009195D0 0x0092C070 0x0097EF60.

**Left.** 0x006CE670 and 0x006CDD50 reach AgentLists by a stand-in type.

**Moves.** EXPECTED_MOVES.tsv (3).

## Landing
- Queue subject: `land: the CGroundNavigatorExternalInterface constructor binds real names, and its deleting destructor and GetPNavigatorObstacles become include rows of its file, 3 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_NAVIF_2): 006cd890 moves to the shared headers; 006ce710 and 006cd7b0 are include rows of it (strong to pick-any). Leaves unchanged; one new declaration-only header opt-in, off by default. VT_ACCEPT for the base table's slot 23. Built at 6e84e0edd8.`
