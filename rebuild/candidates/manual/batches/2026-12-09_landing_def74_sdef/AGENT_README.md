# run sdef (agent DEF74, 2026-12-09): 0x0143E90C pGlobalScriptDef: the last pointer-typed binder (0x00EE2A80) onto the PDB CDefPointer<const CScriptDef> spelling

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 1 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at af5aa756af.
Rows (1; rowchk + bchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no B claim / B batch, T3 and claims as listed in evidence/ROWCHK.txt): 00ee2a80.

| row | self (old = new) | change |
|---|---|---|
| 0x00EE2A80 | `?DoConversation@CV_TravellingHeroesScript@NScript@@QAEXJ@Z` | data respell (queue lines 2404 3273 6560 8893 10421 10533 12351 13179): the row-local `CScriptDef* pGlobalScriptDef` at 0x0143E90C becomes the PDB `CDefPointer<const CScriptDef> pGlobalScriptDef` (?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A |

## What
0x0143E90C: the last binder of the pointer-typed `?pGlobalScriptDef@@3PAVCScriptDef@@A` takes the PDB type `CDefPointer<const CScriptDef>` (the spelling of engine/fable_script_def_global.h and of 67 other landed declarations).
The row keeps its row-local `CScriptDef` (five vector start pointers at +0x92c..+0x95c) but that class now derives from `CDefPointeeBase` (engine/CDefPointer.h under FABLE_RETAIL_DEF_CLASS_BASE), because CDefPointer's operator-> casts from the pointee base; the pad shrinks by sizeof(CDefPointeeBase) = 0x1c, offsets unchanged.

## Evidence / inference
- Name: evidence/PDB_names.txt (S_PUB32 in Ego_r.pdb and FableWin.pdb; in the Ego_d carved set). Already bound by 0x00CBEEB0.
- Inferred: nothing about the name. The row-local CScriptDef is still a partial model (not engine/CScriptDef.h): see below.

## Not done / inherited
- Not ported onto engine/CScriptDef.h / engine/fable_script_def_global.h: the row carries its own CCharString model, which the shared CScriptDef.h (fable_string.h + STLport vectors) would collide with. Strict warnings are HEAD's (SHARED_HEADER_AVAILABLE x3, CScriptDef among them). Debt D-DEF74-1.
- Queue lines 2404, 6379 and 6560 name the OLD pointer spelling as correct; after this run the tracker shows them `open` (their `correct_symbol` is bound by nobody). They are superseded by lines 3273 / 8893 / 10421 / 10533 / 12251 / 12351 / 13179 (both PDBs spell CDefPointer): coordinator, please annotate them.
- Gained pick-any copies without a retail address: `??C?$CDefPointer@$$CBVCScriptDef@@@@QBEPBVCScriptDef@@XZ` and `?Get@?$CDefPointer@$$CBVCScriptDef@@@@QBEPBVCScriptDef@@XZ` (the header's out-of-line-capable inlines; the leaf itself is unchanged).
- relsym 1 problem (`?g_EmptyCharString@@3VCCharString@@A`), vtgate2 / vtmi BAD, the 13 missing ??_7CScriptThing slot pairs of the witness stage (derive/SLOT_TABLE_CHANGES_1.tsv) and the two pk NEQ (004ab130, 004ab170) are HEAD's: this run touches no CScriptThing or CCharString line.
- The 2026-11-21 claim line of agent NF215 naming this row is still `claimed` (stale; no NF215 work dir is live).

## Table (TABLE_CHANGES, 1 lines: 1 deletes, 0 adds)
- delete `?pGlobalScriptDef@@3PAVCScriptDef@@A` -> 0143e90c (witness 00ee2a80)
- Census before the deletes: evidence/CENSUS_only_binder.txt (grep of each old identifier over rebuild/src + rebuild/include, worktree and main, code positions): every code user is a row of this run unless the fragment above says otherwise.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 2404 | c641 | 0143e90c | ?pGlobalScriptDef@@3PAVCScriptDef@@A | partial -> open
- 3273 | cg10 | 0143e90c | ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A | partial -> closed
- 6560 | land0711e | 0143e90c | ?pGlobalScriptDef@@3PAVCScriptDef@@A | partial -> open
- 8893 | land1011cr | 0143e90c | ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A | partial -> closed
- 10421 | land1116fu | 0143e90c | ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A | partial -> closed
- 10533 | land1117fu | 0143e90c | ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A | partial -> closed
- 12251 | land1120nf194 | 0143e90c | ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A | partial -> closed
- 12351 | land1121p25 | 0143e90c | ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A | partial -> closed
- 13179 | land1122p28 | 0143e90c | ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 1, new 1, after 1 of 1 rows. Strict: head 0, new 0; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 1 objects, 1 problems, 0 vftables unbound at the retail address`; new `relsym: 1 objects, 1 problems, 0 vftables unbound at the retail address`; after `relsym: 1 objects, 1 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 2 distinct NEQ: 004ab130 `?IsAlive@CScriptThing@@UBE_NXZ`, 004ab170 `??_GCScriptThing@@UAEPAXI@Z` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00ee2a80 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 1 same / 0 DIFF; vtgate2 / vtmi: see VTGATE2.txt.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 0}; missing pairs: 0.
- Tracker (main, fresh before): 0143e90c split_fixable -> agree_pdb.
