# 006b97e0 header overlays (B12B run 4) -- add-only opt-ins, copied from the CURRENT repo headers
No A-area header is overlaid (engine/CWorld.h is only included). pin_asserts.py: 0 pinned in all four (no assert moved).
`diff rebuild/include/<h> hdr/<h>` shows no removed lines in any of the four.

1. engine/CDefinitionManager.h -- FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE (guarded off under MINIMAP_THEME_GRID_PASS31 and
   GETDEF_GLOBAL_BODY): plain `inline` template body of `bool CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) const`.
   Evidence: FableWin.pdb ??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z (0x01F3D3A0); retail
   expands the second-loop GetDef and calls the first-loop one out of line at 0x006B9D90 (inline-budget behaviour of a plain inline).
2. engine/CFaction.h -- FABLE_RETAIL_CFACTION_CTOR_NAME: declaration `CFaction(const CCharString& name); // 0x006BA3B0` (called by retail
   from this ctor; FableWin ??0CFaction@@QAE@ABVCCharString@@@Z).
   FABLE_RETAIL_CFACTION_SETRELATIONS_INLINE (off under CFACTION_SCRIPTRELATIONS): inline SetAsAlliedWithFaction / SetAsEnemyOfFaction
   (erase from the other set, insert into this one). Evidence: retail expands erase+insert_unique inline in the allied/enemy loops;
   FableWin names both members.
3. engine/CDefString.h -- FABLE_RETAIL_CDEFSTRING_GETCRC: `unsigned long GetCRC() const { return GDefStringTable.GetStringCRC(TablePos); }`
   (off under CDEFSTRING_TRANSFER+LOADBINARY_PASS29). Evidence: FableWin ?GetCRC@CDefString@@QBEKXZ; retail calls 0x009D4A20 with TablePos.
4. fable_definition_table.h -- FABLE_RETAIL_CDEFSTRINGTABLE_GETSTRINGCRC: declaration `unsigned long GetStringCRC(long) const; // 0x009D4A20`
   (off under LOADBINARY_PASS29).
