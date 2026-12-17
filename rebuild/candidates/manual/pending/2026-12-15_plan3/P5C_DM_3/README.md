# P5C_DM_3: five CDefinitionManager records take their PDB spellings (two GetDef<T> self rows, GetDefClassIndexFromGlobalIndex, and the binders of GetDefGlobalIndexFromName / GetPDefClassInfo), 8 rows, 5 tracker moves

Third CDefinitionManager unit kit (agent C, PLAN5 round 9, brief item 1: the rest of the CDefinitionManager unit).

**Self rows (3).**
- 0x007C3A60 and 0x006B2660 move off their `GetDef_<addr>` stand-ins onto the member template `CDefinitionManager::GetDef<T>` (Ego_r.pdb /
  FableWin.pdb; the spelling the landed binders 0x007C30E0 / 0x006B1D30 already take), as P5C_DM_1: same body, explicit instantiation,
  leafeq. ORACLE_EDITS.tsv renames their catalog names to `CDefinitionManager::GetDef<CSpecialAbilitiesDrainLifeDef>` /
  `CDefinitionManager::GetDef<CSoundThemeDef>`, so they do not land as catalog_standin (the two FINDINGS.tsv lines are the tracker check
  run without those edits).
- 0x009ACCA0 moves from a `__fastcall` free stand-in over a row-local model onto the header's const member
  `?GetDefClassIndexFromGlobalIndex@CDefinitionManager@@QBEJJ@Z` (engine/CDefinitionManager.h, GETDEFCLASSINDEX, the spelling its five
  landed binders take). The leaf is byte- and relocation-identical (`mov eax,[ecx+0A4h] ; ... ; ret 4`).

**Binder rows (5).** Each leaf is byte-identical; only the relocation to the respelt callee changes.
- 0x007C3040 CTCDrainLife::SetAICast drops its CDefinitionManager_Calls stand-in for engine/CDefPointer.h + CGameDefinitionManager.h
  (declaration only; the TU emits no GetDef copy).
- 0x006B1900 CAtmosProcess::MixAtmos drops its row-local CDefPointer / CDefinitionManager models and the noinline GetDef_006b2660
  stand-in body for the engine headers with the by-name body (GETDEF_NAME_BODY + GETDEF_NAME_ORIGINAL_PASS26 + SETDYNAMICCAST_REREAD).
  Its GetDef<CSoundThemeDef> copy is comdat_cmp IDENTICAL to the respelt home, and its two new pick-any copies that are landed selves
  (??1 / Release of CDefPointer<const CSoundThemeDef>, 0x0050F790 / 0x0050BF70) are IDENTICAL to theirs.
- 0x006E11F0 CTCDParticleEmitter::Create binds `?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z` (0x009AD410)
  through a new add-only header opt-in `FABLE_RETAIL_CDEFINITIONMANAGER_GETDEFGLOBALINDEXFROMNAME` in the fallback class of
  engine/CDefinitionManager.h (declaration only, plus a `class CCharString;` under the same guard); the row passes its
  X_006e11f0::CCharString temporary as the global CCharString (reference reinterpretation, as its other casts).
- 0x009B0AC0 CDefinitionManager::AddDefClass binds `?GetPDefClassInfo@CDefinitionManager@@IBEPBVCDefClassInfo@1@ABVCCharString@@@Z`
  (0x009AD2E0): a protected const declaration returning the nested CDefinitionManager::CDefClassInfo (declared only); the row reads
  the record through its local ::CDefClassInfo layout.

- 0x006B1D30 CAtmosProcess::SetAtmosSoundsAsMuted (no rename; added by hand: FILES / OWNERS / LEAFEQ leaf = leaf / rows.txt /
  HDR_AS_HEAD) adds `FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26` + `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD`, as the
  P5C_DM_2 by-name callers: its GetDef<CSoundThemeDef> by-name copy (the inlined MixAtmos) is then IDENTICAL to the respelt home
  0x006B2660 (the gate's strong-definition step stopped on it without). Leaf byte- and relocation-identical; its by-name-and-index copy
  of 0x006B25E0 is unchanged (it differs from its home at HEAD already).

**Left (T3_ADD.tsv).** 0x009ADAE0 (binder 0x009AE150: its template CDefPointer<CDefClassBase> destructor copy would clash with the
landed self 0x0048550C) and 0x005C0C99 (binder 0x005C024A needs a port onto the engine headers).

- Queue subject: `land: P5C_DM_3, five CDefinitionManager records take their PDB spellings (GetDef<CSpecialAbilitiesDrainLifeDef>, GetDef<CSoundThemeDef>, GetDefClassIndexFromGlobalIndex, and the binders of GetDefGlobalIndexFromName / GetPDefClassInfo), 8 rows, 5 tracker moves`
- Body: `PLAN5 lane C round 9, unit class:CDefinitionManager. Self rows 0x007C3A60 / 0x006B2660 respelt onto ??$GetDef@V<T>@@@CDefinitionManager@@QBE_N... (Ego_r / FableWin, leafeq, catalog names via ORACLE_EDITS) and 0x009ACCA0 onto ?GetDefClassIndexFromGlobalIndex@CDefinitionManager@@QBEJJ@Z (header const member, leaf identical). Binders 0x007C3040 and 0x006B1900 ported onto engine/CDefPointer.h + CGameDefinitionManager.h (0x006B1900's GetDef copy IDENTICAL to its home); 0x006E11F0 binds GetDefGlobalIndexFromName through a new add-only header opt-in; 0x009B0AC0 binds the protected const GetPDefClassInfo; 0x006B1D30 adds the by-name opt-ins so its GetDef<CSoundThemeDef> copy equals the home. Every leaf byte-identical. 2 T3 lines (0x009ADAE0, 0x005C0C99).`
