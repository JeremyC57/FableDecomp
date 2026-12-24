# C_SPAWNEDHDR_1: 131 script rows get retail's `~CSpawnedFuncBase` (first of four kits)

Account C kit (builder CB3). 131 landed rows, one `#define` more in 130 of them, one new switch in `engine/CSpawnedFuncBase.h`, off by default, and one line in a test. The source of 0x00CDD440 does not change: it consists of an `#include` of the source of 0x00CDD380 and gets the switch from there; its object changes like the others, so it is a row of the kit. No compiler flag and no name changes.
Built with `respell_batch.py prep / build` (`--model`, `--headers`) at 58e8013f33, gated at 7a6fd3d1a1.

## 1. What changes, and why

Script rows that start a function in a thread of its own (`CSpawnedFunc<T>`, `CActiveEntityScript<T>` and the like) hold a copy of the base class's destructor `??1CSpawnedFuncBase@@UAE@XZ` (home 0x00CDD4C0) in their object. That destructor is the compiler's own.
Its member `PPredicate` is a `CCountedPointer<const NScript::CPredicateBase>`. Retail calls the pointer's destructor out of line at 0x00CDD4F0; in these rows VC7.1 wrote its body into the copy.

| | Fable.exe 0x00CDD4C0 | The copy before | Now |
|---|---|---|---|
| Length | 35 bytes | 76 bytes | 35 bytes |
| Release of the predicate | calls 0x00CDD4F0 | written out in place | calls 0x00CDD4F0 |

The copy is used: the deleting destructors of the spawned function classes in the same object call it. Fable.exe has no such 76-byte form anywhere (`used_copies/USED_COPIES.tsv`, result "not in retail").

**The switch.** `FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY` declares `CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer()` before the class, without a body, so the compiler has to call it. It stands inside the header's existing branch
`FABLE_RETAIL_SUSPENDABLE_PROCESS`. Each row sets it on the line after its `#define FABLE_RETAIL_SUSPENDABLE_PROCESS`. Account A chose the form with a switch (log, 2026-12-23), because gate step 4b stops at every other row whose text changes.

**Effect, measured on the objects before and after** (every section except debug data; `logs/SPAWNED_COPIES.tsv` has one line per row, made by `logs/hdrcmp.py`):
- The copy of `??1CSpawnedFuncBase@@UAE@XZ` equals Fable.exe at 0x00CDD4C0 in all 131 rows; before, in none.
- The copy of `??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ` leaves all 131 objects; they call the landed function 0x00CDD4F0.
- The row's own function: no difference in any row. No other section changes.

**The test of 0x00D3A4A0** gets one more `/alternatename` line: its object now refers to 0x00CDD4F0, and the test, which links that object alone, has to give the name a target. The test never runs that destructor, so the target is its trap, as for the other functions that must not run.

**Comments.** Eleven rows also get a `// Leaf:` comment with the full name of their function. 0x00D255E0, 0x00D63DC0, 0x00D66CA0 and 0x00D87CB0 had a bare `// Leaf: Main` or `// Leaf: DoMission`; 0x00D00AF0, 0x00D3AD60, 0x00D61D20, 0x00D66620,
0x00D6BE20, 0x00D6C4A0 and 0x00D835D0 had none. The names are the ones these functions are landed under; only a comment changes.

## 2. Evidence

- **Out-of-line call**: read from Fable.exe at 0x00CDD4C0; the landed row 0x00CDD4C0 has it.
- **Name**: `??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ` stands in FableWin.pdb; it is landed at 0x00CDD4F0.
- **All other users of the header**: with the switch off, every row that sees the header preprocesses to the same text: 1,219 rows compared (127 of them reach it through the source of another row), 0 differ (`lane_merge/equiv_check.py`).
- **Gate steps run before the gate**, with the kit applied at 7973fd6550: pre-check (steps 0 to 3b and 8) PASS; step 4: 132 of 132 proven; 4c: 6,258 references, 0 wrong; 4d: 0 rows differ; step 5: 0 findings; 6b: rc 0, 0 clashes; selection-change: 0 changed. Local class models: 0 new.
- **Class tables**: gate step 6: 115 OK, 16 BETTER (more slots right than before; what is still wrong was wrong before).
- **Behaviour tests**: `logs/kit_tests.log`: KIT_TESTS C_SPAWNEDHDR_1 131 rows, 0 not PASS.

## 3. Counts by list entry

- `name_risk/research/used_copies/USED_COPIES.tsv`, home 0x00CDD4C0: **130** of 519 used copies that Fable.exe does not have. The list leaves out 0x00CDD440, whose copy was wrong in the same way and is right now. C_SPAWNEDHDR_2, _3 and _4 take the rest (130, 130, 129).

## 4. Not checked, and left out

- The other copies of these objects that differ from their landed function are not part of this kit (section below).
- The order of functions in a linked image was not looked at.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 42 copies. They come from classes and templates in the rows that this kit does not touch; what they do differently was not run. 21 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 21.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?SuspendableProcess@?$CSpawnedFunc2@VCHeroBoastsScript@NScript@@JVCCharString@@@@UAEXXZ` | 0x00CE1C70 | 2: 0x00CE1AF0 0x00CE6BE0 | 0x00CE1AF0 0x00CE6BE0 |
| `??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAE@XZ` | 0x00CDBFB0 | 1: 0x00CE7670 | none |
| `??1?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE@XZ` | 0x00CDBFB0 | 1: 0x00CE7670 | 0x00CE7670 |
| `??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ` | 0x00CD27B4 | 1: 0x00CE7670 | none |
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 5: 0x00CE7670 0x00D17F20 0x00D18DF0 0x00D1B200 0x00D30030 | none |
| `??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z` | 0x008ABD10 | 2: 0x00CE7670 0x00D1B200 | none |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 5: 0x00CE7670 0x00D17F20 0x00D18DF0 0x00D1B200 0x00D30030 | 0x00CE7670 0x00D17F20 0x00D18DF0 0x00D1B200 0x00D30030 |
| `?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@Z` | 0x00CD344A | 2: 0x00CE7670 0x00D1B200 | 0x00CE7670 0x00D1B200 |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 2: 0x00CE7670 0x00D1B200 | none |
| `?SuspendableProcess@?$CSpawnedFunc2@VCQ_BanditCampBossBattleScript@NScript@@MVCCharString@@@@UAEXXZ` | 0x00D0EBA0 | 1: 0x00D0EDB0 | 0x00D0EDB0 |
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 1: 0x00D16460 | 0x00D16460 |
| `?SuspendableProcess@?$CSpawnedFunc1@VCQ_BountyHuntScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00D16780 | 1: 0x00D172E0 | 0x00D172E0 |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 4: 0x00D17F20 0x00D18DF0 0x00D1B200 0x00D3A4A0 | none |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 3: 0x00D17F20 0x00D18DF0 0x00D1B200 | 0x00D17F20 0x00D18DF0 0x00D1B200 |
| `??0?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@ABVCCharString@@ABVCScriptGameResourceObjectScriptedThingBase@@@Z` | 0x00CD27C7 | 1: 0x00D1B200 | none |
| `??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z` | 0x00CD3D2E | 1: 0x00D1B200 | 0x00D1B200 |
| `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` | 0x0042AAB3 | 2: 0x00D1B200 0x00D3A4A0 | none |
| `?insert@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@2@@Z` | 0x00CD3CAE | 1: 0x00D1B200 | none |
| `?SuspendableProcess@?$CSpawnedFunc1@VCQ_EndGameFocalSitesScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00D2D530 | 1: 0x00D2D6D0 | 0x00D2D6D0 |
| `??4CScriptThing@@QAEAAV0@ABV0@@Z` | 0x008AB980 | 2: 0x00D30030 0x00D35090 | none |
| `??A?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAEAAVCCharString@@ABV2@@Z` | 0x009AC700 | 1: 0x00D3A4A0 | 0x00D3A4A0 |
| `?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ` | 0x00CD23B9 | 1: 0x00D3A4A0 | 0x00D3A4A0 |
| `?IsAlive@CScriptThing@@UBE_NXZ` | 0x004AB130 | 1: 0x00D76030 | 0x00D76030 |

## Landing
- Queue subject: `land: 131 script rows make retail's own ~CSpawnedFuncBase (C_SPAWNEDHDR_1)`
- Body: `Retail's ~CSpawnedFuncBase calls the destructor of its predicate pointer; the copies in our script rows had it written out, a form Fable.exe does not have. A switch in engine/CSpawnedFuncBase.h, off by default, declares that destructor without a body. 131 rows set it; their copies equal Fable.exe at 0x00CDD4C0, no own function changes, and every row without the switch sees the same text as before. First of four kits for 520 rows.`
