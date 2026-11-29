# HP9 header health: item 1 measurement and item 4 ranking

## Item 1: gen_port over the whole local-model pool at today's HEAD (HP8's 41 headers in)
| Population | rows | OK | landed already | HEADER_ALONE_FAILS | ROW_CLANG_FAIL | FIELD_NO_EXACT_MAP | other holds |
|---|---:|---:|---:|---:|---:|---:|---:|
| HP7 GEN_PORT_ALL (HP6's 258 minus the 6 CScriptThing selves) | 252 | 16 | 45 | 21 | 40 | 36 | 94 |
| HP7 GEN_PORT_DECLS, declarations regenerated (work/inc_decl) | 104 | 1 | 28 | 17 | 11 | 25 | 22 |
| HP7 baseline for the 252 | 252 | 38 | 0 | 69 | 22 | 30 | 93 |

Per gate, the 16 + 1 generator-OK rows (evidence/GATES_ITEM1.tsv, CENSUS_COMPILED.tsv, LINK_ITEM1.txt, tracker/hp9a, hp9b):
| Gate | in | pass | failures |
|---|---:|---:|---|
| routed by known hold (not compiled) | 17 | 13 | 0x00A63140 name conflict, 0x0042D9D0 CDefString pick-any, 0x009F1750 163-row census, 0x00AC41D0 STL chain |
| vland HEAD / new non-strict | 13 | 12 | 0x00669390 DIFFER(49v58) |
| strict no worse | 12 | 12 | (4 HEADER_POLICY both sides: debt) |
| leaf raw-equal, bodies, UND, vtbl, callee pairs | 12 | 12 | - |
| def_delta | 12 | 9 | 0x005EE146 / 0x005EE24B / 0x00AAF800 STLport copies |
| pk (STL rows) | 3 | 1 | 0x00AAF800 NEQ leaf-referenced copy; 0x005EE146 link dup (below) |
| compiled old-spelling census (38 rows + 2 planted table witnesses that flag) | 9 | 9 | - |
| definer link (unit objects + 16 namer rows, planted copy +1) | 11 | 10 | 0x005EE146 NEWDUP v 0x005F6BD6 |
| tracker dry run, 0 new splits | 9 | 8 | 0x0045C8C3 NEW_SPLIT at 0x0045C8D3 (stand-in callee) |
| **ready** | | **8** | 0x005EE24B waits on ruling RQ3 |

## Item 4: the headers that still fail alone, ranked by rows blocked (evidence/HAF_RANK.md)
29 headers, 40 pool rows. CTCStealth.h and CTCTavernGameCardBase.h are fixed in this hand-back (their 2 rows are gen_port OK and
pass the object gates); CScriptThing.h's 2 are the declaration-only probe of the selves. Top of the rest:
CScriptGameResourceObjectScriptedThingBase.h 4 (DEBT 8), CThingManager.h 3, CTCCreatureGroupBoastingCrowd.h 2 (4), CTCTurncoat.h 2 (4),
CTCInventoryTrade.h 2, CTCHeroSpecialMovement.h 2, CScriptedMapBrush.h 2, CPlayerGui.h 1 (9), then 19 headers with 1 row each.
They need includer-supplied models (HP8 HEALTH.md), not contract macros; none was fixed here (see RQ1).

## RHP8-2 control (evidence/RHP8_2_CONTROL.tsv; tools/rhp82.py)
39 contract-default headers, 43 (header, configured prerequisite) pairs: the prerequisite included first without the block's macros,
then the header (with the block's gate defined). 40 stop with an error (the mismatch is caught), 2 have no prerequisite that tests a
block macro, 1 compiled: C3DAnimFileSequenceChunk.h after engine/CArray.h. Its BUILDER_INTERSECTION block now reads
`#if defined(FABLE_RETAIL_BUILDER_INTERSECTION_PASS29) && !defined(FABLE_ENGINE_CARRAY_H)`.
Most of the 39 headers have no `#error` of their own; the "error fires" is a compile error from the disagreeing model, not an `#error`.
