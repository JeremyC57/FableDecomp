# E4_VARS_1: 46 rows use the original names of ten global variables

Built at 889b2061d0 with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** These rows read a global variable under a made-up name (`g_pPlayerGui`, `g_LastAllocatorUsage_013d28d4`, ...), often with a made-up type. The PDBs name the variable, and other landed rows use that name already. A linker sees two or more variables where Fable.exe has one.

**Change.** Each row reads the variable by its PDB name, through the shared class where one exists. For each line the address in Fable.exe was read: it is the address in the table.

| | |
|---|---|
| rows | 46 |
| names corrected | 60 places, 10 addresses |
| rows that change their own name | 1 (0x00A643B0) |

## Per variable: is the old name gone?
| address | name | after this kit |
|---|---|---|
| 0x013D28D4 | `CMemoryAllocatorBase::CurrentAlignment` | one name everywhere |
| 0x013D28D8 | `CMemoryAllocatorBase::CurrentAlignmentShift` | one name everywhere |
| 0x01436E48 | `NEngineInternal::GPEngineEnvironment` | one name everywhere |
| 0x013BCA28 | `CSystemRegistry::GAME_REG_KEY` (Ego_d.pdb, one PDB) | one name everywhere |
| 0x013979E8 | `CPackedUIntArray::BitMasks` | one name everywhere |
| 0x013B89FC | `CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass` | one name everywhere |
| 0x0043A2A0 (function) | `CPlayerGui::AddScriptScreenText` | one name everywhere |
| 0x01436EAC | `NEngineInternal::GPSurfaceCompositionManager` | one row still has another name: 0x00B26360 (claimed by C, R2_PLAIN) |
| 0x013B8790 | `CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | five rows still have another name, all held by C: 0x004175E5 and 0x00891AD0 (R2_PLAIN), 0x0089B110 (SIG kits), 0x00636E90 (C_CAMTAB_1), 0x00891FA0 (plan R3_HDR_3) |
| 0x0129AAF4 | `CCharString::NullChar` | still several names; only 0x00401FE0 is done here, the others follow in a later kit |

**Shared headers.** Each new text stands behind its own new switch; without the switch nothing changes.
- `CMemoryAllocatorVariableSize.h`: declares `ConsolidateAdjacentFreeAreas(CMemoryArea*)`.
- `CEngineEnvironment.h`: the inline `SetEnvironmentalEffectsAlwaysUpdate` and `PeekInterpolatedWindSkewHistory`, and a forced expansion of `GetClampedScaledNextWindVector` (0x00B52B30 has it expanded at 0x00B52D39).
- `CPackedUIntArray.h`: declares `PackArray`.
- `CPlayerGui.h`: declares `AddScriptScreenText`.

**0x00A643B0 gets its own name.** It was `CMemoryAllocatorBaseMethods::PublishAlignment`, a made-up name. FableWin.pdb (one PDB) has `CMemoryAllocatorBase::SetCurrentAlignment()`, and the body stores the alignment and its shift into the two statics above. The function takes its place in the shared header. Home change: 0x00A643B0 becomes the pick-any home of this one name (HOME_CHANGE.tsv, MAY list 2026-12-26). All 14 landed and kit objects that hold a copy hold the same bytes. Reason: FableWin.pdb writes it directly after its first user, the constructor; Fable.exe has it before `GFCheckBlackHeight`, the first function written in the file. So it stood in the header. It is expanded in 16 functions of the file.

**0x0089D600.** The byte it stores at +0xF8 of the player GUI is `CSubtitleRenderer::CutsceneSkippable` (+0x18 +0xE0), so the row calls the inline `SetCutsceneAsSkippable`, as FableWin.pdb names it.

**0x00892810.** Its call goes to 0x0043A2A0. The row passed the position, colour and font name as numbers; the PDBs' `AddScriptScreenText(const CWideString&, const C2DVector&, const CRGBColour&, const CCharString&)` takes just these references.

## Per line
| row | name in the code at HEAD | now | Fable.exe |
|---|---|---|---|
| 0x00892810 | `void CGameUI_Retail::ShowOnScreenMessage(CWideString const &, long, long, long)` | `void CPlayerGui::AddScriptScreenText(CWideString const &, C2DVector const &, CRGBColour const &, CCharString const &)` | 0x0043A2A0 |
| 0x00401FE0 | `"" (a literal of its own)` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00A62C90 | `unsigned long *PackedBitMasks` | `unsigned long *CPackedUIntArray::BitMasks` | 0x013979E8 |
| 0x0047DB73 | `GlobalGui *g_pGlobalGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x0048F1F4 | `CPlayerGui *g_pGameUI` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x0048F230 | `CGameUI *g_pGameUI` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x004A0220 | `CPlayerGui *g_pPlayerGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x005EADC0 | `CSubtitleOwner *g_pSubtitleOwner` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x005EAF30 | `CSubtitleOwner *g_pSubtitleOwner` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00645CE9 | `CGameUI *g_pGameUI` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00645F2E | `CGameUI *g_pGameUI` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00646010 | `CPlayerGui *g_pGameUI` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00646A46 | `CGameUI *g_pGameUI` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x0064F6DC | `PlayerGuiAlphaView *GlobalPlayerGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x0077D3E0 | `CSingletonTarget *g_singleton_13b8790` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x008918C0 | `CGameUI_Retail *g_pGameUI_013b8790` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00891940 | `CPlayerGui *g_pPlayerGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00891A00 | `CPlayerGui *g_pPlayerGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00891C30 | `GameObj *g_gameObj` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00892050 | `CHud *g_hud` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x008922C0 | `Inner *g_cutscene` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00892810 | `CGameUI_Retail *g_pGameUI_013b8790` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x008929D0 | `CPlayerGui *g_pPlayerGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00892A80 | `CPlayerGui *g_pPlayerGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x0089D600 | `CPlayerGuiCalls_Retail *g_pPlayerGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x0089EEC0 | `CPlayerGui *g_pPlayerGui` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x008A8440 | `HeroPerceptionManager *g_HeroPerceptionManager` | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x013B8790 |
| 0x00892D80 | `CQuestManager_Retail *g_pQuestManager` | `CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass` | 0x013B89FC |
| 0x00401FE0 | `CWideString g_RegistryKeyLocation` | `CWideString const CSystemRegistry::GAME_REG_KEY` | 0x013BCA28 |
| 0x00A643B0 | `unsigned long g_CurrentAlignment` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A64560 | `long g_LastAllocatorUsage_013d28d4` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A64DB0 | `unsigned long g_AllocatorAlignment` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A651B0 | `unsigned long g_LastAllocatorUsage_013d28d4` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A651E0 | `unsigned long g_LastAllocatorUsage_013d28d4` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A65210 | `unsigned long g_LastAllocatorUsage_013d28d4` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A65260 | `unsigned long g_CurrentAlignment` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A652D0 | `unsigned long g_LastAllocatorUsage_013d28d4` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A65330 | `unsigned long g_LastAllocatorUsage_013d28d4` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A65410 | `unsigned long g_CurrentAlignment` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A65590 | `unsigned long g_CurrentAlignment` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A65830 | `unsigned long g_CurrentAlignment` | `unsigned long CMemoryAllocatorBase::CurrentAlignment` | 0x013D28D4 |
| 0x00A643B0 | `unsigned long g_CurrentAlignmentShift` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A64560 | `long g_LastAllocatorChunkCounter_013d28d8` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A64DB0 | `unsigned long g_AllocatorAlignmentShift` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A651B0 | `unsigned long g_LastAllocatorChunkCounter_013d28d8` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A651E0 | `unsigned long g_LastAllocatorChunkCounter_013d28d8` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A65210 | `unsigned long g_LastAllocatorChunkCounter_013d28d8` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A65260 | `unsigned long g_CurrentAlignmentShift` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A652D0 | `unsigned long g_LastAllocatorChunkCounter_013d28d8` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A65330 | `unsigned long g_LastAllocatorChunkCounter_013d28d8` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A65410 | `unsigned long g_CurrentAlignmentShift` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A65590 | `unsigned long g_CurrentAlignmentShift` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00A65830 | `unsigned long g_CurrentAlignmentShift` | `unsigned long CMemoryAllocatorBase::CurrentAlignmentShift` | 0x013D28D8 |
| 0x00B23B90 | `CEnvHost *g_envHost_b23b90` | `CEngineEnvironment *NEngineInternal::GPEngineEnvironment` | 0x01436E48 |
| 0x00B52B30 | `SEngineGlobals_01436e48 *g_pEngineGlobals_01436e48` | `CEngineEnvironment *NEngineInternal::GPEngineEnvironment` | 0x01436E48 |
| 0x00B990B0 | `SEngineSystem_01436e48 *g_pEngineSystem_01436e48` | `CEngineEnvironment *NEngineInternal::GPEngineEnvironment` | 0x01436E48 |
| 0x00B239C0 | `CEngineSurfaceCompositionManager *g_pSurfaceComposition_01436eac` | `CEngineSurfaceCompositionManager *NEngineInternal::GPSurfaceCompositionManager` | 0x01436EAC |
| 0x00B23CE0 | `CEngineSurfaceCompositionManager *g_pEngineSurfaceCompositionManager` | `CEngineSurfaceCompositionManager *NEngineInternal::GPSurfaceCompositionManager` | 0x01436EAC |
| 0x00B3B4F0 | `CEngineSurfaceCompositionManager *g_pSurfaceComposition_01436eac` | `CEngineSurfaceCompositionManager *NEngineInternal::GPSurfaceCompositionManager` | 0x01436EAC |
| 0x00B3B7F0 | `CEngineSurfaceCompositionManager *g_pSurfaceComposition_01436eac` | `CEngineSurfaceCompositionManager *NEngineInternal::GPSurfaceCompositionManager` | 0x01436EAC |

**Left out.** Rows of the same list with other variables follow in later kits. 0x0064F6DC keeps its made-up own class name `DrawQuestNative` (it is `NPlayerGui::CDrawQuestInfo`); that is another change.

**Tests.** The tests of 0x0047DB73 and 0x0077D3E0 link the row, so they define the variable under its new name. The other tests carry their own copy of the body with their own variable names; those are unchanged.

**Checks.** On base 889b2061d0: strict 46 of 46, pre-check passed, kit tests 46 of 46, moves 9 of 9 as predicted (the ninth, 0x01223DC0, is the initialiser of `GAME_REG_KEY`: it follows the new name), call targets 338 references with 0 bad, objects outside the kit with an orphaned name 0, strong-definition clashes 0, owner link gained 0, pick-any gate passed. Of the 1,400 rows that include a changed header, only the six kit rows that use a new switch change. No object of the kit holds a class table. Not checked here: the full gate; it runs at landing.

## Landing
- Queue subject: `land: 46 rows use the original names of ten global variables (E4_VARS_1)`
- Body: `The rows read these globals by the names of the PDBs, through the shared classes. 0x00A643B0 is CMemoryAllocatorBase::SetCurrentAlignment. No function byte changes.`
