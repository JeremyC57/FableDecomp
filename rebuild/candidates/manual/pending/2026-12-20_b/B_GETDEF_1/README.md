# B_GETDEF_1: 8 rows, GetDef<CThingCreatureDef>(long), GetDef<CRegionScriptDef>(name) and a navigator constructor get their real names and one shared body

Account B link-first kit (B6), strong copies, wave 2. Built at 13bd6bbc87. Gated at 2e6aad5035. Needs B_STRONG_HDR_1 and B_STRONG_2 (both landed). No header edit.

**Problem.** 0x00513160 and 0x00CDE280 carry placeholder names, so no caller meets them in the link. Four callers of 0x00513160 bind its real name, but each brings its own stand-in body, two of them strong. 0x00EC2240 has a strong
copy of 0x00CDE280 under the placeholder name.

**Fix.**

| Row | Edit |
|---|---|
| 0x00513160 | explicit instantiation of the shared header body of CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) for CThingCreatureDef |
| 0x00CDE280 | the same for GetDef<T>(const CCharString&, CDefPointer<const T>*) and CRegionScriptDef |
| 0x006CC6B0 0x00836260 0x00894500 0x0089F4A0 | row-local manager and stand-in body removed; the shared headers emit the home's copy |
| 0x006CD890 | CGroundNavigatorExternalInterface::CGroundNavigatorExternalInterface takes CThingCreatureBase&; 0x006CC6B0, its only landed caller, passes *creature |
| 0x00EC2240 | row-local manager, def pointer and strong copy removed; binds the new name of 0x00CDE280 |

**Names.** The constructor takes a reference in Ego_r.pdb and FableWin.pdb. GetDef<CThingCreatureDef>(long) is in FableWin.pdb and landed callers bind it. GetDef<CRegionScriptDef>(name) is in Ego_r.pdb and FableWin.pdb; 0x00EC2240 reads the three population limits RandomBanditMax, RandomVillagerMax and
RandomGuardMax of that class.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv). The callers' copies of 0x00513160 are identical to the home. logs/HOMECMP.txt lists every other pick-any copy
of a landed home in these rows.

**Left.**
- 0x006CD890 keeps its row-local classes. On engine/CGroundNavigatorExternalInterface.h it matches too, but its object then holds the full vtable, and gate step 6 refuses that: five slot rows still have
  stand-in selves (0x006CD970 0x006CDA00 0x006CDA50 0x006CDAE0 0x006CE650). They belong in one later kit, with 0x006CD7B0.
- 0x00836260 keeps its strong copy of CThing::GetTCDriver<CTCDParticleEmitter> (0x004ACB50), as at HEAD.

**Moves.** EXPECTED_MOVES.tsv (3).

## Landing
- Queue subject: `land: 8 rows give GetDef<CThingCreatureDef>(long), GetDef<CRegionScriptDef>(name) and CGroundNavigatorExternalInterface's constructor their real names, 3 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_GETDEF_1): two homes become explicit instantiations of the shared templates; the navigator constructor takes a reference; five callers drop their row-local managers and stand-in bodies. Leaves unchanged, no header edit. Built at 13bd6bbc87.`
