# GETSUBDEF_CSPECIALEFFECTSDEF: wrong binders of 00669580
REPLACED by sheets EFFECTSDEF_1 (lands first) and EFFECTSDEF_2: do not build from this sheet.
Nothing was compiled for this sheet; the lists come from sr/locations.py and the landed objects.
## Name
- 00669580 CDefClassBase::GetSubDef<CSpecialEffectsDef>: Ego_r.pdb and FableWin.pdb hold the exact spelling; the body builds its key from the literal "CSpecialEffectsDef". The home is right and pick-any. NOT edited.
## State
82 landed rows bind it right. 32 bind a stand-in, and 0080fad0 also defines one (rows.tsv has each with its present spelling):
- form A, 13 rows: ??$GetSubDef@VCSpecialEffectsDef@@@CDefClassBase@@QAE_NAAV?$CDefPointer@VCSpecialEffectsDef@@@@@Z (not const, reference argument)
- form B, 16 rows: ?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCSpecialEffectsDef@@@@@Z (plain member)
- form C, 3 rows and 0080fad0: ?GetSubDef@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSpecialEffectsDef@@@@@Z (plain const member)
## Edit per row
Remove the row's own GetSubDef declaration or body, use the shared template through FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY and FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME, make the def pointer CDefPointer<const CSpecialEffectsDef>. Worked examples: SR8/recipes/008c1f70.cpp and 0079acc0.cpp, and the recipes named in rows.tsv.
- 008b74d0, 008ec260 and 008ec320 only refer to it: they need no body, only the declaration.
- The const pointer changes the type of locals in forms A and B; a row that stores them in a member needs the shared class header for that member.
## Decisions
- Rows are independent: any subset can land. A stand-in line of reloc_bindings.tsv goes only when its last row is edited (tables.tsv).
- 008cb940 (summoner), 008c1f70 (GETSUBDEF_CENTITYSOUNDDEF) and 008d9e30 (scorpion) are edited in those kits; leave them out here.
- Every edited row emits a pick-any copy of 00669580. 14 landed copies were compared with retail from their objects: all EQUAL; 67 have no object at hand.

(former status: OPEN)

NOTE from main, 2026-12-22 06:32: B7 found that any row moved to the shared CSpecialEffectsDef.h turns its copy of GetEffectFromString (00669D30) pick-any while 20 other landed rows define it strongly (list and measurement: /opt/fable_lane/p9_b7/LEFT_STRONG_33.md). Way out: an add-only opt-in in engine/CSpecialEffectsDef.h that only declares the function, used by every row this group edits; 008DDD70 belongs here too.

STATUS: REPLACED (by EFFECTSDEF_1 and EFFECTSDEF_2; every row of this sheet is in one of them)
