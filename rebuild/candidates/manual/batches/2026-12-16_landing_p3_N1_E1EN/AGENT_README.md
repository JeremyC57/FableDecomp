# Plan 3 kit N1_E1EN: five engine deleting destructors become thin rows of their parent units, and 0x00BC7B20 takes its real name ~CEnginePrimitiveManagerText

Staged and gated; nothing is landed. PLAN3 E1 (K02 / N1_E1A route), built in N1 round 11, gated in N1 round 12 (item 1). This is the
follow-on half of the N1_E1P0 pair (EXTRA_RULES "Parents-first for a parent with debt copies"): N1_E1P0 (ac0ba34c9d) ported the two
parents that carry debt copies, 0x00BC6B50 and 0x00BE1E20; this kit lands their thin rows and the three debt-free parents with theirs.

Gated on origin tip 78211dfe1d, which includes N4_TOOLS3 patch 01 (620c90ea47) and N1_E1P0 (`logs/GATED_AT.txt`, `logs/land_check.log`).
The last line is `KIT_N1_E1EN_GATES_PASS`.

**Tracker moves: 6** (EXPECTED_MOVES.tsv == tracker, step 8). EXPECTED_MOVES comes from a tracker dry run (land_check steps 0-3 then
naming_status on the applied tree, `logs/TRACKER_DRY.txt`), which added the 0x00BC7B20 move that round 11's draft lacked.

| tracker moves | count |
|---|---:|
| per kit (N1_E1EN) | 6 (5 rtti_identified -> agree_pdb, 1 split_fixable -> agree_pdb) |

| address | from | to |
|---|---|---|
| 0x00BBD660 | rtti_identified | agree_pdb |
| 0x00BC5E10 | rtti_identified | agree_pdb |
| 0x00BC7B00 | rtti_identified | agree_pdb |
| 0x00BC7B20 | split_fixable | agree_pdb |
| 0x00BE25D0 | rtti_identified | agree_pdb |
| 0x00BEA760 | rtti_identified | agree_pdb |

No address gains a spelling. The three addresses round 11 asked to read: 0x00BC7B20 goes from 2 spellings to 1 (it drops
`??1CEnginePrimitiveManager2DSprites@@UAE@XZ`, 0x00BB1900's name); 0x00BB1900 stays agree_pdb with 1 spelling; 0x0099A300 stays
split_fixable, 57 -> 53 spellings (the four `?Dtor@...` / `_dtor` stand-in lines deleted below).

**Result: 9 picked (6 thin rows / respells, 3 debt-free parents), 9 passed, 0 failed, 0 unopened.**

## The finding (two PDB sources)
Both PDBs' type records (`$S/w23/agentBEH/pdbq/{Ego_r,FableWin}_types.txt`) mark ~CEnginePrimitiveManagerParticleGroup,
~CEnginePrimitiveChangerManager, ~CEngineWaterSettings, ~CEnginePrimitive2DViewportManager, ~CEnginePrimitiveManagerText,
~CEnginePrimitiveManager and ~CEnginePrimitiveRenderUtil `public virtual compiler-generated`. Retail's deleting destructors call
~CBaseClassNonCopyable 0x0099A300 directly. The exception is Text's 0x00BC7B00, which calls the implicit ~CEnginePrimitiveManagerText
0x00BC7B20, and that destructor tail-jumps to 0x0099A300. With the destructors implicit, each parent unit (the constructor that stores the
vftable) emits a `??_G` that grades EQ at the RTTI address, so the E1 row becomes an Option S thin row of that unit.

## Rows
| address | kind | old self -> new self | proof |
|---|---|---|---|
| 0x00BBBF40 `??0CEnginePrimitiveManagerParticleGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` | parent, in place | unchanged | Adds the existing opt-ins FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS (engine/CEnginePrimitiveManager.h) and FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR. LEAFEQ PASS (43 B). |
| 0x00BBD660 | thin row of 0x00BBBF40 | `?ScalarDeletingDestructor@CEnginePrimitiveManagerParticleGroup@@QAEPAXI@Z` -> `??_GCEnginePrimitiveManagerParticleGroup@@UAEPAXI@Z` | LEAFEQ PASS (30 B, map 2) |
| 0x00BC5570 `??0CEnginePrimitiveChangerManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` | parent, in place | unchanged | Local CEnginePrimitiveManager now derives from the shared engine/CEnginePrimitiveRenderUtil.h (opt-in FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR); the two out-of-line dtor declarations are gone. LEAFEQ PASS (62 B). HDR_AS_HEAD (the HEAD text already carries its SHARED_HEADER_AVAILABLE warnings; 1e gained 0). |
| 0x00BC5E10 | thin row of 0x00BC5570 | `?ScalarDeletingDestructor@CEnginePrimitiveChangerManager@@QAEPAXI@Z` -> `??_GCEnginePrimitiveChangerManager@@UAEPAXI@Z` | LEAFEQ PASS (30 B, map 2) |
| 0x00BE25D0 | thin row of 0x00BE1E20 (N1_E1P0's parent, unchanged here) | `?CEnginePrimitive2DViewportManager_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitive2DViewportManager@@HI@Z` -> `??_GCEnginePrimitive2DViewportManager@@UAEPAXI@Z` | LEAFEQ PASS (30 B, map 2) |
| 0x00BE9920 `??0CEngineWaterSettings@@QAE@XZ` | parent, in place | unchanged | Adds the existing guard FABLE_RETAIL_PASS22_RESOURCE_ORIGINAL_SPECIAL_MEMBERS (engine/CEngineWaterSettings.h). LEAFEQ PASS (1886 B). |
| 0x00BEA760 | thin row of 0x00BE9920 | `?ScalarDeletingDestructor@CEngineWaterSettings@@QAEPAXI@Z` -> `??_GCEngineWaterSettings@@UAEPAXI@Z` | LEAFEQ PASS (30 B, map 2) |
| 0x00BC7B00 | thin row of 0x00BC6B50 (N1_E1P0's parent, unchanged here) | `?CEnginePrimitiveManagerText_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveManagerText@@HI@Z` -> `??_GCEnginePrimitiveManagerText@@UAEPAXI@Z` | LEAFEQ PASS (30 B, map 2) |
| 0x00BC7B20 | thin row of 0x00BC6B50 | `??1CEnginePrimitiveManager2DSprites@@UAE@XZ` -> `??1CEnginePrimitiveManagerText@@UAE@XZ` | LEAFEQ PASS (130 B, map 1) |

Names: every new self is the exact spelling in Ego_r and FableWin (two PDB name sets). The `??_G` rows' Ego_d spelling is the `??_E`
vftable-slot alias (egod_carved_names.tsv), the landed precedent for the `??_G` / `??_E` split. 0x00BC7B20 is the implicit
~CEnginePrimitiveManagerText: retail Text vftable 0x012A68B0 slot 0 is 0x00BC7B00, which calls 0x00BC7B20; both PDBs place the
`scalar deleting destructor` in Engine_Primitive_Manager_Text.obj with 0x00BC6B50's constructor. The catalog Module moves
CEnginePrimitiveManager2DSprites -> CEnginePrimitiveManagerText (CATALOG_EDITS.tsv). The source file keeps its old name (never renamed).
`??1CEnginePrimitiveManager2DSprites@@UAE@XZ` stays the self of 0x00BB1900 (RESIDUAL_OK.tsv).

- **Includers:** none of the 9 files is included by any landed source or test (case-insensitive grep). include_gate: 3 includer lines,
  the thin rows 0x00BBD660 / 0x00BC5E10 / 0x00BEA760 including their edited parents, all carried (`logs/INCLUDE_GATE.txt`).
- **Pending overlap:** no other pending kit's FILES.tsv names any of the 9 files. No shared header is staged.
- **Tests:** unchanged.

## Tables
- reloc_bindings (TABLE_CHANGES.tsv): 5 deletes of the stand-in dtor spellings (four at 0x0099A300, one at 0x00BC7B20), 5 adds of the
  `??_G` names witnessed by their parents' vftable stores. Step 3b: 0 residual binders. Multi-target 44 -> 44.
- self_symbols: 6 lines replaced (in-place rows). **Step 3c: 1,027 -> 1,026** (0x00BC7B20 no longer shares 0x00BB1900's name).
- auto-re-candidates (ORACLE_EDITS.tsv) and the manifest (MANIFEST_RELABEL.tsv): the 6 names.

## Strikes for the coordinator (the two N1_E1P0 temporary bookings; a kit cannot delete a booking)
- `??1CEnginePrimitiveManagerText@@UAE@XZ	addr:00bc7b20` (rebuild/oracles/nohome_copies.tsv): 0x00BC7B20 is now a row with this self.
- `??_GCEnginePrimitive2DViewportManager@@UAEPAXI@Z	addr:00be25d0`: 0x00BE25D0 is now a row with this self.

## Definer census of the 6 new selves (step 6b hand check; `logs/DEFINER_CENSUS.txt`)
`orphan_check.py --symbols` (patch 01) on the applied tree, rows of the kit skipped. The only outside definers are the two N1_E1P0
parents, which these thin rows include:
- 0x00BC6B50 defines `??1CEnginePrimitiveManagerText@@UAE@XZ` and `??_GCEnginePrimitiveManagerText@@UAEPAXI@Z`;
- 0x00BE1E20 defines `??_GCEnginePrimitive2DViewportManager@@UAEPAXI@Z`.
Each copy is comdat_cmp **IDENTICAL** to the thin rows' copies (catalog flags). So there are **no DIFFERENT outside copies** of a new self.
The other three selves have no landed definer outside the kit. The gate's own 6b new-self check read 43 candidates, 0 defining.

## Gates (`logs/land_check.log`)
- 1: include_gate 3 lines (kit thin rows of kit parents), 0 not carried. 1e: 0 gained warnings, 0 notes. 2: relabel 6.
- 3: 10 table lines (5 delete, 5 add), misses 0; 3c 1,027 -> 1,026; 3n no bookings; 3d 10 symbols leave the tables, 0 landed objects
  define or reference any of them (172 candidates, warm cache).
- 4: 10 / 10 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf). 4b: no header staged.
- 5: pk_all EQ 20, NOADDR 66, **NEQ 0**; no-home pick-any copies: 0 stopping, 51 listed (unbooked, unreached; `logs/NOHOME_gained.txt`).
- 6: vtgate2 9 objects; 4 OK (00BBBF40 and 00BC5570 owner verdicts unchanged from HEAD, 00BE9920, 00BEA760); 5 exactly as recorded in
  VT_ACCEPT.tsv / `logs/vt_*.expected` (each the parent unit's own HEAD verdict; slot 0 OK, `??_G` bytes EQ).
- 6b: 0 clashes; 4 HEAD debt (the N1_E1P0 parents' `??0C2DAlphaMaskInfo`, `?Reset@C2DAlphaMaskInfo`, `??4CPixelShader` copies, carried
  through the thin rows; `logs/STRONGDEF.txt`); 0 selection changes.
- 7d: LEAFEQ PASS 9 / 9. 7b owner link: **LNK2005 0; LNK1169 0** (kept apart; both logs rc=0); gained 0.
- 8: moves 6 == expected 6; no address gains a spelling.
- **N1_TOOLS3 lines:** NEQ 0 (NEQ_AMBIG included); debt copies changed 0; reached no-home copies stopping 0; booked shapes 0;
  3d removed symbols 10, uncleared 0.
- **Multi-target:** 44 -> 44. **Rows at or above 0x00840000:** 9 / 9.

## T3
- **Fixed (reword, coordinator):** line `N1_E1A	0x00BBD660 0x00BC5E10 0x00BE25D0 0x00BEA760 0x00433D19 0x00449420 0x00BC7B00	thin-row
  callee self first: identity` loses 0x00BBD660 0x00BC5E10 0x00BE25D0 0x00BEA760 0x00BC7B00 and keeps 0x00433D19 0x00449420 (behind
  0x009B02E0 and 0x00446BE0). In its text, 0x00BC7B20 leaves the callee list "(0x0099A300 0x009B02E0 0x00446BE0 0x00BC7B20 ...)".
  Grep of every row address: no other T3 line names them.
- **Added:** none (T3_ADD.tsv header only).

## Landing block
Queue subject: `land: five engine deleting destructors become thin rows of their parent units and 0x00BC7B20 takes its real name ~CEnginePrimitiveManagerText (PLAN3 kit N1_E1EN)`

Body:
> Both PDBs' type records mark the engine primitive-manager, changer, particle-group, water-settings, 2D-viewport and text destructors
> compiler-generated. With N1_E1P0 landed, the parent units 0x00BBBF40, 0x00BC5570, 0x00BE9920, 0x00BE1E20 and 0x00BC6B50 emit the retail
> deleting destructors, so 0x00BBD660, 0x00BC5E10, 0x00BEA760, 0x00BE25D0 and 0x00BC7B00 become Option S thin rows under their PDB
> `??_G` names, and 0x00BC7B20, the implicit ~CEnginePrimitiveManagerText Text's deleting destructor calls, drops 0x00BB1900's
> ~CEnginePrimitiveManager2DSprites name. Every leaf is LEAFEQ-unchanged; NEQ 0, LNK2005 0. Tracker: 6 moves to agree_pdb.
> Coordinator strikes: the two N1_E1P0 temporary nohome bookings (0x00BC7B20, 0x00BE25D0).
