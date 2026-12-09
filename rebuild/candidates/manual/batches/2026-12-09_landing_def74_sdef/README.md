# Landing def74_sdef (2026-12-09, account A, agent DEF74)

One row, self unchanged: 0x00EE2A80 `?DoConversation@CV_TravellingHeroesScript@NScript@@QAEXJ@Z`. Its row-local `CScriptDef* pGlobalScriptDef`
(0x0143E90C) becomes the two-PDB `?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A`; the row-local CScriptDef derives from
CDefPointeeBase through engine/CDefPointer.h (existing macro FABLE_RETAIL_DEF_CLASS_BASE, no header change).
- Table: 1 delete (`?pGlobalScriptDef@@3PAVCScriptDef@@A`, this row its only binder; evidence/CENSUS_only_binder.txt).
- Tracker: 0143e90c split_fixable -> agree_pdb. Queue lines 3273 8893 10421 10533 12251 12351 13179 close; lines 2404, 6379, 6560 name the
  old pointer spelling as correct and are superseded by the PDB type.
- Inherited from HEAD, unchanged: relsym 1 problem (g_EmptyCharString), vtgate2 / vtmi BAD, 13 missing ??_7CScriptThing slot pairs, 2 pk NEQ.
- Debt: the row keeps its own CCharString model (not a full port onto engine/CScriptDef.h).
