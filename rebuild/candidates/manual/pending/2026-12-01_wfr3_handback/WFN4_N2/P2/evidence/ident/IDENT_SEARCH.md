# WN4B identity search: 0x00C16580 (pool item IDENT-BAKED)

Retail reads (tools/xref.py, a dword reader over the retail image; addresses only, no bytes kept):

- 0x00C16580 (the row) is called from 0x00C093C6 and 0x00C097F3 (both in the CSoundSystem destructor / teardown code, owner
  0x00C094A0 CSoundSystem::CSoundSystem). It is not in any vftable slot: a NON-virtual destructor.
- vftable 0x012B2AB0 is stored by 0x00C1658A (inside 0x00C16580) and 0x00C165C3 (inside ctor 0x00C165A0). Its dwords:
  0x012B2AB0 = 0x00C16310, 0x012B2AB4 = 0x00C164B0, then 0x012B2AB8 = 0x00C16730 starts the NEXT table (0x012B2AB8 / ..BC / ..C0 =
  0x00C16730 0x00C16700 0x00C16720: the landed CDefaultAllocator_00c166f0 malloc/free allocator, LHA::CAllocator-derived), and 0x012B2AC4
  is string data. So 0x012B2AB0 has TWO slots; the five-slot reading of F-B1P2-6 ran into 0x012B2AB8.
- base vftable 0x012B2AA8 (two MSVCR71 _purecall slots 0x00BFEA08) is stored only by 0x00C16614 (base ctor 0x00C16610).
- the dword before 0x012B2AB0 (0x012B2AAC) is a _purecall slot of the base table, not a COL pointer: no RTTI locator.
- ctor 0x00C165A0 is called once, from 0x00C096AD (CSoundSystem::CSoundSystem); its catalog / self names are the placeholders
  CVtable012b2ab0 / ??0CVtable012b2ab0@@QAE@PAX@Z.
- slot 0 0x00C16310 and slot 1 0x00C164B0 are landed under propagated stand-ins (`Script_LoadOakValeRevisited`,
  `Character_HandleDeathEvent`; selves ?LoadScript@CScriptLoader_00c16310@@... / ?HandleDeath@CTCMapwhoHost_00c164b0@@...): module labels
  propagated across byte-identical bodies (label_trust caution), not evidence of the class.
- the landed self of 0x00C16580 is ?ClearAllChildPrimitives@CEnginePrimitiveRenderer@@QAEXXZ (another propagated label).

Name sources checked: FSE manifest refs/fse_api_manifest.json (0 hits on 0x00C16580 / 0x00C165A0 / 0x012B2AB0 / both slots);
ghidra_out labels (only propagated or descriptive placeholders: CEnginePrimitiveRenderer::ClearAllChildPrimitives, CIsVariableFalse::Clone,
CVtable_012b2ab0 / CVtable012b2ab0); no RTTI locator, so no PDB class can be tied by vftable; the PDB name sets are not address-keyed and
no class there was tied to this two-slot interface; EgoCore is not on this lane (not checked); retail strings near the code (the next
string, PKCAutoDeleteArray.h, is used by 0x00C16A4A / 0x00C16B44, not by this class). No candidate name with any basis: a made-up class name would trade one placeholder for
another (RN-B1P2-2), so the row is held and the naming question is RULINGS_NEEDED RN-WN4B-1.

# 0x00C22A00 (IDENT-BAKED) and 0x00F2D300 (F-WN3A-5): see VERDICTS.tsv (route F-WN4B-6 / F-WN4B-4).
- 0x012FB778 (the CFeatDef vftable) is referenced only by 0x00F2D280 (in copy ctor 0x00F2D270 ??0CFeatDef@@QAE@ABV0@@Z) and 0x00F344CD
  (in default ctor 0x00F344C0) (work/xref_12fb778.txt).
