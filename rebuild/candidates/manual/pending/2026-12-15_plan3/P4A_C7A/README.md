# PLAN4 kit P4A_C7A: the C7 PDB-hint pilot, nine two-source placements and one counted-apart layout prediction move onto their PDB spellings (10 tracker moves)

Staged and gated; nothing is landed. PLAN4 agent A, round 8: the first kit of the C7 PDB-hint family under ruling R11 (a name in both PDB name
sets proves the spelling, not the address; placement needs two sources, name-blind).

- Gated on origin tip 9450fae584 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_C7A_GATES_PASS` (run 3).

**Tracker moves: 10.** EXPECTED_MOVES.tsv equals the tracker at step 8 (dry run: `logs/TRACKER_DRY.txt`). No address gains a spelling.

| tracker moves | count |
|---|---:|
| split_unknown -> agree_pdb (R11 tier B + caller match) | 9 |
| split_unknown -> agree_descriptive (R11 tier B alone, the dry-run row) | 1 |
| per kit (P4A_C7A) | 10 |

| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| C7 two-source rows (R11 tier A, or tier B + VSLOT / CALLMATCH; `C7A_TWO_SOURCE.tsv`, 39 lines) | 39 | 9 | 0 | 30 |
| C7 tier B alone (the R11 one-row dry run, 0x009FD8D0) | 1 | 1 | 0 | 0 |
| C7 identity (R11 contradicts: the SetFogColour trio) | 3 | - | - | T3 line |

**Threshold** (closed over two-source rows opened, 40 %): 9 / 9 = 100 %. Every opened row closed in its one build round.

## R11 dry run (tier B alone with a descriptive_names line)
0x009FD8D0 `?Sizeof@CGraphicDataBank@@QBEKXZ` is R11 tier B with no independent check (Ego_r object order places it name-blind; FableWin is
silent, bracket counts 12/1; no vftable slot, no caller match). With a DESCRIPTIVE.tsv add line (basis `one-source:pdb-object-order`) the tracker
reads it **`split_unknown -> agree_descriptive`**, not agree_pdb: the one-source placement is counted apart, as R11 asks. The brief allowed the row
to land on that reading, so it is in the kit. Its two binders (0x009F8A20, 0x009F8380) bind the new spelling (table: one replace, one delete).

## Rows (22 owners in place: 10 respelt selves, 12 binders; no source renamed; no shared header changed)
Every placement is name-blind (`c7/table2b.py`: the bracket ordinal between the nearest agree_pdb neighbours gives the proc, then it is compared
with the hint) plus the R8 caller match (`c7/callmatch.py`: an agree_pdb caller of this address whose proc in the other PDB calls the hint at the
same call position). Every hint spelling is in both the Ego_r and FableWin name sets.

| row | new self | was | R11 | independent check | binders |
|---|---|---|---|---|---|
| 0x00B918B0 | `?MovePrimitivesTo@CEngineSceneGridCell@@AAEXAAV1@@Z` | `...@@QAEXPAV1@@Z` | B (Ego_r order; FableWin ambiguous) | CALLMATCH 0x00B91F00 MovePrimitivesUp, pos 0/1 | 0x00B91F00 (friend) |
| 0x00A5D7A0 | `?Uninitialise@CShaderResource@@AAEXXZ` | `?M@S@@QAEXXZ` (placeholder) | B | CALLMATCH 0x0098A7A0 CShaderRenderManager::Uninitialise, pos 0/1 | 0x0098A7A0 (friend) |
| 0x00A030D0 | `?InternalAllocate@CHandleBasedMemoryPool@@AAE_NPAJK@Z` | `...@@QAE_NAAJK@Z` | B | CALLMATCH 0x00A03180 Allocate, pos 2/3 | 0x00A03180 |
| 0x009F28D0 | `?InitDebugInfo@CMemoryAllocator@@IAEXPAX_NJ@Z` | `...@@QAEXPAXJJ@Z` | B | CALLMATCH 0x009F2A40 InternalAllocate, pos 0/1 | 0x009F2A40 |
| 0x00965210 | `?FindPStealableItemOutsideTargetPointRange@CAIStateGroup_RecoverStealableItem@@ABEPAVCThing@@ABVC3DVector@@M@Z` | `...@@QAEPAVCThingObject@@...` | B | CALLMATCH 0x00965320 IsRunnable, pos 1/2 | 0x00965320 |
| 0x008614B0 | `?IsCreatureValidForTask@CVillageTaskCarryCrate@@ABE_NABVCThing@@@Z` | `...@@QAE_NPAVCThing@@@Z` | B | CALLMATCH 0x00861530 IsCreatureMoreAppropriateForTask, pos 0/4 | 0x00861530, 0x00861670 |
| 0x009BED10 | `?GetCurrentWindowedSettings@CDisplayManager@@AAEXPAUHWND__@@AAVC2DExtentsI@@AAJ@Z` | `...@@QAEX...AAK@Z` (caller bound the made-up GetWindowDimensions) | B | CALLMATCH 0x009C1050 SetClientWindow, pos 0/2 | 0x009C1050 |
| 0x009D4AB0 | `?ReadTable@CDefStringTable@@QAEXAAVCDataInputStream@@@Z` | `...@@QAEXAAUCDataInputStreamReader@@@Z` | B | CALLMATCH 0x009D4C30 LoadTable, pos 2/4 | 0x009D4C30 |
| 0x00A66260 | `?Validate@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z` | `...@@QAEXPAUSFixedChunk_00a66260@@@Z` | B | CALLMATCH 0x00A663A0 Validate(), pos 0/1 | 0x00A663A0 |
| 0x009FD8D0 | `?Sizeof@CGraphicDataBank@@QBEKXZ` | `...@@QAEJXZ` | B alone | none (descriptive_names line, counted apart) | 0x009F8A20, 0x009F8380 |

Notes per row:
- **Models:** every row keeps its HEAD row-local model (all 22 listed in HDR_AS_HEAD.txt; the strict-header warning set of each staged text equals its
  HEAD text's, 0 gained). Members gain their PDB access (`private` A / `protected` I), constness and argument types; bodies are unchanged except:
  - 0x00A030D0: the handle by pointer (`*handle`), which the binder already passed;
  - 0x00965210: the search still fills a `CThingObject*`; it is returned as `CThing*` through a `reinterpret_cast` (engine/CThingObject.h:
    CThingObject : CThingGameObject : CThingPhysical : CThing, single inheritance at offset 0; the row's CThing model has no complete CThingObject);
  - 0x009D4AB0: the stream arrives as `CDataInputStream&` and is read through the row's `CDataInputStreamReader` view (`static_cast`);
  - 0x00A66260 / 0x00A663A0: the chunk struct becomes the nested `CMemoryAllocatorFixedSize::CMemoryAreaChunk` with the Ego_r.pdb member names it
    reads (PNextChunk +0x08, PFirstAllocatedArea +0x14; 24 bytes);
  - 0x00A5D7A0: the placeholder `struct S` goes; the row-local CShaderResource model gains Uninitialise and the +0x14 field it clears.
- **Friend lines** (owner decision "friend: allow, with proof"): two private callees are called from another class.
  - 0x00B918B0 `CEngineSceneGridCell::MovePrimitivesTo` is private in Ego_r.pdb (`AAE`); its caller CEngineSceneGrid::MovePrimitivesUp 0x00B91F00 is
    another class, so the binder's local CEngineSceneGridCell model declares `friend class CEngineSceneGrid;`.
  - 0x00A5D7A0 `CShaderResource::Uninitialise` is private in Ego_r.pdb (`AAE`, Ego_r 0x00BCF1F0; FableWin 0x032E9B50); its caller
    CShaderRenderManager::Uninitialise 0x0098A7A0 is another class, so both the row's and the binder's CShaderResource models declare
    `friend class CShaderRenderManager;`.
  The other private / protected callees are called from their own class (no friend).
- **Bare leaf lines completed:** 0x00A5D7A0, 0x0098A7A0, 0x00A030D0, 0x00A03180, 0x009F28D0, 0x00965210, 0x008614B0 (was truncated), 0x00861530,
  0x00861670, 0x009C1050, 0x009D4AB0, 0x009D4C30, 0x00A66260, 0x00B918B0.
- **Tests:** all standalone fixtures (no row source included, no row object linked); unchanged.
- **Includers:** none of the 22 sources is included by another source (include_gate: 0 not carried).
- **Pending overlap:** no pending kit's FILES / OWNERS names any of the 22 rows.
- **Verbatim TU copies (R5):** none ("owner TU (from the landed row" grep of every row address: 0).
- **descriptive_names:** no line on any of the 22 addresses or old spellings at the tip; the kit adds one (0x009FD8D0).
- **Kept out:** 0x008CCBD0 (tier B!, conflicting stack shape with 0x008CCC10, as the round-7 note said).

## Tables
- reloc_bindings: 10 replace, 1 delete (TABLE_CHANGES.tsv); multi-target 44 -> 44.
  - Each replace moves the witness binder's line onto the new self spelling.
  - The delete drops `?Sizeof@CGraphicDataBank@@QAEJXZ` 0x009FD8D0 (witness 0x009F8A20): 0x009F8A20 now binds the replaced line's spelling.
  - The made-up `?GetWindowDimensions@CDisplayManager@@...` leaves the table (it had no descriptive_names line).
- self_symbols: 9 respelt in place, 1 added (0x009BED10 had no line). Step 3c 1,021 -> 1,021, widened or new 0.
- descriptive_names: 1 add (0x009FD8D0, `one-source:pdb-object-order`).
- RESIDUAL_OK.tsv, 7 lines: the step-3b text scan finds the old `Class::member` text only in standalone behaviour tests (their own fixture models;
  0x00A65FF0's test defines the other overload, the virtual `Validate()`).

## Gates (`logs/land_check.log`, run 3)
- Runs 1 and 2 stopped on kit-file omissions, not on code: run 1 at step 3b (the old `Class::member` text in 7 standalone tests; RESIDUAL_OK.tsv
  added), run 2 at step 7d (the binders' LEAFEQ lines lacked the callee map; added). Run 3 is on the newer tip 9450fae584 (none of the 22 files
  changed between the tips).
- **1:** include_gate 22 paths, 0 includer lines, 0 not carried. **1e:** 0 gained warnings, 7 notes (`HDR_GATE.txt`: declarations added to the row-local
  models of CEngineSceneGridCell / CShaderResource / CMemoryAllocatorFixedSize, and the new nested class CMemoryAreaChunk). Step 2 flags bad 0.
- **3:** 10 replace + 1 delete, misses 0; multi-target 44 -> 44. **3c:** 1,021 -> 1,021, widened or new 0; 10 respelt selves, 0 descriptive lines on
  an old spelling. **3d:** 18 symbols leave the tables; 0 are still a live self, 0 landed objects define or reference any of them.
  **3b:** residual binders 0 (7 RESIDUAL_OK lines).
- **4:** 22 / 22 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf; HDR_AS_HEAD 22 rows). 4b: no header staged.
- **5:** pk_all EQ 16, NOADDR 60, **NEQ 0**; debt copies changed 0; 2 owner NEQ copies their HEAD objects also have, unchanged. No-home copies gained 0.
- **6:** vtgate2: 3 objects with a vftable, 3 OK, 0 VT_ACCEPT lines. The probe of 0x00965320 reads GATE2 BAD on its two stand-in CIntelligentPointer
  vftables (retail vftable not found) in both its HEAD and its new object: an unchanged verdict, which the in-place gate does not count.
- **6b:** strong-definition 0 clashes; 4 HEAD debt (pre-existing pick-any v strong pairs judged by the link: 0x00B918B0 / AddPrimitive 0x00B91870,
  0x00A03180 / ~CScopedCritical 0x00A03530 and BeginCritical 0x00A02140, 0x009D4C30 / ??0CAFile 0x00415C10). New-self check: 10 new selves,
  210 candidate objects read, 0 define a new self; outside copies listed 0. Selection changes 0.
- **7 / 7b:** in-place kit, owner link of 22 new objects: LNK2005 / LNK1169 0 (HEAD 0), gained 0. **7d:** LEAFEQ PASS 22 / 22.
- **8:** moves 10 == expected 10; 0 addresses gain a spelling. 8b: 1 T3 line added.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0, listed 0; outside copies listed 0; 3d uncleared 0.
- Multi-target 44 -> 44; step 3c 1,021 -> 1,021. LNK2005: 0 gained, 0 removed. LNK1169: 0 in both links.

## T3
- Added (T3_ADD.tsv, 1 line): `plan4_P4A_C7A 0x009886C0 identity`, the SetFogColour trio 0x00988320 / 0x00988600 / 0x009886C0. R11 tier A places
  `?SetFogColour@CShaderRenderManager@@QAEXABVCRGBFloatColour@@@Z` at 0x009886C0, but reloc_bindings binds that spelling at 0x00988320 and
  engine/CShaderRenderManager.h line 560 reads `void SetFogColour(const CRGBFloatColour&); // 0x00988320`. 0x00988600 is tier C. Identity list.
- Fixed: none. T3 lines that name a kit address: nf290 (0x009652C0, mentions binder 0x00965320), nf297 / nf301 (mention 0x009C1050). Each is about
  another address and is untouched.

## Landing block
Queue subject: `land: the C7 PDB-hint pilot moves nine two-source placements and one counted-apart layout prediction onto their PDB spellings (PLAN4 kit P4A_C7A)`

Body: 10 selves respelt in place, 12 binders follow, 10 tracker moves:
- 9 rows go split_unknown -> agree_pdb. Each is placed by Ego_r object order (name-blind) plus a FableWin caller match (ruling R11 tier B):
  0x00B918B0, 0x00A5D7A0, 0x00A030D0, 0x009F28D0, 0x00965210, 0x008614B0, 0x009BED10, 0x009D4AB0, 0x00A66260.
- 0x009FD8D0 `?Sizeof@CGraphicDataBank@@QBEKXZ` (tier B alone) lands with a descriptive_names line and reads agree_descriptive (counted apart).

Tables: 10 reloc_bindings replaces, 1 delete, 1 descriptive add. One T3 identity line (the SetFogColour trio). No source renamed, no shared header.
