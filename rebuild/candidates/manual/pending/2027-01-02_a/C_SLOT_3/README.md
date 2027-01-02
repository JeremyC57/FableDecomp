# C_SLOT_3: 35 functions in class tables get their real names, four classes lose a destructor without an address

39 rows. 30 deleting destructors and five ordinary functions were landed as free functions with made-up names, although the class tables lead to them by another name. The builder proves all 39 on c554d04ba8.

## What was wrong

- The class table of each of these classes calls slot 0 by the name of the compiler, ``??_G<Class>``. The row at that address had a name like `CTCBob_scalar_deleting_destructor`. Two names for one address, and the name in the table had no row.
- All addresses were right and all bodies equal, so nothing behaved wrongly.
- 0x00AA9650, 0x00AAE090, 0x00AAE2A0 and 0x00ABFB90 declared `virtual ~Class()` for classes that have no destructor in Fable.exe. The deleting destructor in their object called a name without an address, and a plain link could not have found it. Now it calls ~CChunkedFileSuperChunk 0x00AA8490, as in Fable.exe.

## The 30 deleting destructors

- Each row keeps its address and its own name in the object. The file becomes a thin row: it includes the unit whose object has the class table, and VC7.1 writes the function beside the table.
- They change from strong to pick-any. Deleting destructors need no entry for that.
- In 26 classes Fable.exe calls the destructor of the base directly and stores no class table of the class before it. So these classes have no destructor of their own in their source.
- In the other four it calls a destructor function of the class itself: CTCTrapBase, CTCAIScratchpad, CTCFireheartMinigame and CCodeSectionManager. Those functions have rows of their own, which this kit does not touch.

| Address | Class | Unit | Destructors that Fable.exe calls in it |
|---|---|---|---|
| 0x004D87FC | CTCMoneyReceiver | 0x004D49DD | base 0x00686830 |
| 0x006C4430 | CTCFadeOutAndIn | 0x006C3C30 | member 0x004406D0, base 0x00686830 |
| 0x00778860 | CTCTimeAppearanceFade | 0x007785E0 | base 0x00686830 |
| 0x00787A40 | CTCBob | 0x00787750 | base 0x00686830 |
| 0x007894B7 | CTCTrapBase | 0x0078918D | its own, 0x007891F8 |
| 0x007894D3 | CTCMeleeTrap | 0x00787DBC | base 0x007891F8 |
| 0x007ADA80 | CTCAIScratchpad | 0x007ABB80 | its own, 0x007ADAA0 |
| 0x007AF870 | CTCRockTrollShield | 0x007AEE10 | base 0x00686830 |
| 0x007BAD00 | CTCTavern | 0x007BABC0 | base 0x00686830 |
| 0x007C9EB0 | CTCCreatureGeneratorCreator | 0x007C9720 | member 0x00A01C10, base 0x00686830 |
| 0x007DF2E0 | CTCWallMount | 0x007DE4A0 | member 0x00A01C10, base 0x00686830 |
| 0x007E1180 | CTCAICreatureWillPowerIndicator | 0x007E0E30 | member 0x00A01C10, base 0x00686830 |
| 0x007E1C30 | CTCInfoDisplay | 0x007E1AC0 | member 0x0099EAE0, member 0x0099EAE0, base 0x00686830 |
| 0x007E25C0 | CTCDiggingSpot | 0x007E2500 | base 0x00686830 |
| 0x007E2710 | CTCElectrocuteOnTouch | 0x007E25E0 | base 0x00686830 |
| 0x007E37A0 | CTCAtmosPlayer | 0x007E35A0 | base 0x00686830 |
| 0x007E7EB0 | CTCFireheartMinigame | 0x007E7640 | its own, 0x007E7ED0 |
| 0x007E8350 | NTCMessages::CMessageOnSetThingOwner | 0x007E8310 | base 0x0099A2E0 |
| 0x008BDFC0 | CCreatureAction_CastWillRaiseDeadSpell | 0x008BE790 | base 0x0062E900 |
| 0x00923B90 | CCreatureAction_AddFoodToTable | 0x00922F50 | base 0x00693EF0 |
| 0x0094B380 | CCreatureAction_PutDownTankard | 0x00947BE0 | base 0x00693EF0 |
| 0x0096D4B0 | CCreatureAction_StopEatingAtTable | 0x0096C820 | base 0x00693EF0 |
| 0x009F1540 | CCodeSectionManager | 0x009F0320 | its own, 0x009F1560 |
| 0x00AAB110 | C3DMeshFileHelpersChunk | 0x00AA9650 | base 0x00AA8490 |
| 0x00AAEE70 | C3DAnimFileHelpersChunk | 0x00AAE090 | base 0x00AA8490 |
| 0x00AAEEB0 | C3DAnimFileMovementVectorChunk | 0x00AAE2A0 | base 0x00AA8490 |
| 0x00AAEED0 | C3DAnimFileTimingEventChunk | 0x00AAE170 | member 0x0099EAE0, base 0x00AA75C0 |
| 0x00AB0A10 | C3DAnimFileObjectChunk | 0x00AB0020 | member 0x0099EAE0, base 0x00AA8490 |
| 0x00AC1900 | C3DMeshFileMaterialListChunk | 0x00ABFB90 | base 0x00AA8490 |
| 0x00BBA240 | CEngineInternalPrimitiveParticleDecalGroup | 0x00BB8690 | base 0x00BBA140 |

## The five ordinary functions

They stay strong. Each is now the member of the shared class, with the name and access of Ego_r.pdb and FableWin.pdb:

- 0x004DE912 `CFishingDef::GetSizeofClass`, 0x004E3E69 `CReplaceableMeshDef::GetSizeofClass`
- 0x004E28B6 `CSkeletalMorphDef::Copy`
- 0x00B23990 `CEngine::Release`, 0x00B23D80 `CEngine::StartStaticMapUpdatePass`

## Other changes

- **engine/CTCFadeOutAndIn.h**: the friend line for the made-up function of 0x006C4430 is gone, with its switch FABLE_RETAIL_CTCFADEOUTANDIN_SDD_FRIEND. In rebuild/src, rebuild/include and rebuild/tests of the head only two files have that word: the header and the row of 0x006C4430. With the kit no file there has it.
- **Three unused copies that differ** come with the included units: two in 0x009F1540 (from 0x009F0320), one in 0x00BBA240 (the same one that 0x00BBA140 has). Nothing uses them, and each unit has them already. They are in PK_DEBT.tsv, and each row names them in a `// Pick-any:` line.

## Tests

- All 39 tests are new and run the row's own object. The old ones ran a copy of the function.
- A deleting destructor is called with eight flag values: each destructor must run once, in the order and at the offset of Fable.exe, then the free only for bit 0. The test also reads slot 0 of the class table.
- All pass with the kit's objects (logs/tests_run.txt). With the head's objects all 39 fail to link (logs/tests_head.txt): 35 because the real name is missing, the four chunk classes because of the destructor without an address.
- One instruction changed at a time (logs/changes.txt):

| Row | Changes | Rejected |
|---|---|---|
| 0x004D87FC | 4 | 4 |
| 0x004DE912 | 1 | 1 |
| 0x004E28B6 | 4 | 4 |
| 0x004E3E69 | 1 | 1 |
| 0x006C4430 | 6 | 6 |
| 0x00778860 | 4 | 4 |
| 0x00787A40 | 4 | 4 |
| 0x007894B7 | 4 | 4 |
| 0x007894D3 | 4 | 4 |
| 0x007ADA80 | 4 | 4 |
| 0x007AF870 | 4 | 4 |
| 0x007BAD00 | 4 | 4 |
| 0x007C9EB0 | 6 | 6 |
| 0x007DF2E0 | 6 | 6 |
| 0x007E1180 | 6 | 6 |
| 0x007E1C30 | 8 | 8 |
| 0x007E25C0 | 4 | 4 |
| 0x007E2710 | 4 | 4 |
| 0x007E37A0 | 4 | 4 |
| 0x007E7EB0 | 4 | 4 |
| 0x007E8350 | 4 | 4 |
| 0x008BDFC0 | 4 | 4 |
| 0x00923B90 | 4 | 4 |
| 0x0094B380 | 4 | 4 |
| 0x0096D4B0 | 4 | 4 |
| 0x009F1540 | 4 | 4 |
| 0x00AA9650 | 1 | 1 |
| 0x00AAB110 | 4 | 4 |
| 0x00AAE090 | 1 | 1 |
| 0x00AAE2A0 | 1 | 1 |
| 0x00AAEE70 | 4 | 4 |
| 0x00AAEEB0 | 4 | 4 |
| 0x00AAEED0 | 6 | 6 |
| 0x00AB0A10 | 6 | 6 |
| 0x00ABFB90 | 1 | 1 |
| 0x00AC1900 | 4 | 4 |
| 0x00B23990 | 3 | 3 |
| 0x00B23D80 | 0 | 0 |
| 0x00BBA240 | 4 | 4 |

149 changes, all rejected. 0x00B23D80 is a single `ret 10h`, so there is no instruction to change; its test checks that the call takes four values from the stack.

## Checks

```
build: 39 rows proven, 35 renames, 35 leafeq, 35 self respells, 35 table lines, 35 predicted moves (tracker check: matches (35 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 39 row objects, 29 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_SLOT_3: 39 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_SLOT_3: 82 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 39 / 39 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_SLOT_3 39 rows, 0 not PASS
PKGATE C_SLOT_3 PASS
KIT_C_SLOT_3_PRECHECK_PASS
```

- In the 39 new objects every used function with an address is equal to it (logs/copies.txt).
- Class tables in these objects: 46 tables, 1018 slots; each slot leads to the address that Fable.exe has in it.
- home_change.py --report: 39 rows measured, 9 unchanged; the 30 deleting destructors change from strong to pick-any. The output is in logs/home_report.log.
- Stage hash 5920985394afc75ed9b27d6f36d805183698a4a8 (79 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: 35 functions of class tables have their real names, and four chunk classes no destructor without an address`
- Body: `30 deleting destructors become thin rows of the units that store their class table; two GetSizeofClass, one Copy and two functions of CEngine become members of the shared classes.`
