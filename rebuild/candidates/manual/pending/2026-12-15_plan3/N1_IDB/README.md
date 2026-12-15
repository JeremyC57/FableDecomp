# Plan 3 kit N1_IDB: four classes that derive from CBaseClassNonCopyable call its destructor by its PDB name, through the shared header

Staged and gated; nothing landed. PLAN3 N1 round 3, item 1: the 0x0099A300 ruling (self `??1CBaseClassNonCopyable@@MAE@XZ` is right;
`??1CBaseClass@N_0099a300@@` is a placeholder). This kit takes the four rows whose binder spelling is that placeholder and whose class
calls the destructor directly as its RTTI direct base.
- 4 landed rows change (sources and tests). Each drops its local `namespace N_0099a300 { CBaseClass }` placeholder model and includes
  `engine/CBaseClassNonCopyable.h`. The class derives from CBaseClassNonCopyable, as its RTTI says. No model is added and no header changes.
- Proof: LEAFEQ 4 / 4. The graded COMDAT is byte-equal and relocation-equal under the one binder pair. objeq_rename cannot apply,
  because the class model changes: the out-of-line `CBaseClassNonCopyable()` ctor is now called by the scaffolding factory, and the
  vftable loses the placeholder's extra `v00` slot.
- No self changes. `reloc_bindings.tsv`: 2 deletes (no binder of either placeholder spelling is left anywhere in the census; the PDB
  spelling is already in the table).
- Tracker: 0 moves (EXPECTED_MOVES empty). 0x0099A300 still has about 60 other binder spellings (below).
- Gated on origin/FullDecomp 284770d9fc (`logs/GATED_AT.txt`): `KIT_N1_IDB_GATES_PASS`.

| row | class (RTTI direct base) | was -> now | FableWin: the destructor that calls 0x0099A300's name |
|---|---|---|---|
| 0x006B81A0 `??_GCGameMap@@UAEPAXI@Z` | CGameMap : CBaseClassNonCopyable@0 | `??1CBaseClass@N_0099a300@@QAE@XZ` -> `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CGameMap@@UAE@XZ` calls `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x008F6DE0 `??_GCHeightMap@@UAEPAXI@Z` | CHeightMap : CBaseClassNonCopyable@0 | `??1CBaseClass@N_0099a300@@UAE@XZ` -> same | `??1CHeightMap@@UAE@XZ` calls it |
| 0x00A5ED00 `??_GCPixelShaderData@@UAEPAXI@Z` (K02b owner row) | CPixelShaderData : CBaseClassNonCopyable@0 | `??1CBaseClass@N_0099a300@@UAE@XZ` -> same | `??1CPixelShaderData@@EAE@XZ` calls it |
| 0x00A6A440 `??1CTextureManager@@UAE@XZ` | CTextureManager : CBaseClassNonCopyable@0 | `??1CBaseClass@N_0099a300@@QAE@XZ` -> same | `??1CTextureManager@@UAE@XZ` calls it |

**Evidence for the name.** The self at 0x0099A300 is `??1CBaseClassNonCopyable@@MAE@XZ` (Ego_r 0x00B01F50, FableWin 0x030447B0, the
coordinator ruling). The class bases come from `ghidra_out/rtti_bases.tsv`. FableWin's own destructor of each class calls
`??1CBaseClassNonCopyable@@MAE@XZ` with no class in between, so the call is a derived destructor calling its protected base destructor,
which the shared header allows. No `friend` is needed and none of these rows is a forwarder case.

## The ??_G copies (comdat_cmp, `logs/COMDAT_CMP_*`)
| symbol | home | kept copy | result |
|---|---|---|---|
| `??_GCGameMap@@UAEPAXI@Z` | 0x006B81A0 | 0x006B7570's object | IDENTICAL (was DIFFERENT by the placeholder callee) |
| `??_GCHeightMap@@UAEPAXI@Z` | 0x008F6DE0 | 0x008F6170's object | IDENTICAL (was DIFFERENT by the placeholder callee) |
| `??_GCPixelShaderData@@UAEPAXI@Z` | 0x00A5ED00 | 0x00A5EC40's object | DIFFERENT: the copy is 30 bytes and calls an out-of-line `~CPixelShaderData` (CENSUS_LINK CAUSES_NONHOME cause `outofline`) |

So CENSUS_LINK CAUSES_NONHOME lines 543 (`??_GCGameMap`) and 600 (`??_GCHeightMap`), cause "stand-in body", are cleared by this kit.
Line 787 (`??_GCPixelShaderData`, cause "out-of-line inline body") stays open. It predates this kit and is not changed by it: the
copy's body differs from the home's in more than the callee name.

**Finding N1_IDB-1.** The PDB name of CPixelShaderData's deleting destructor is `??_GCPixelShaderData@@EAEPAXI@Z`: the destructor
is private virtual (FableWin and Ego_r lib_pixel_shader.obj: `??1CPixelShaderData@@EAE@XZ`, `??_G...@@EAEPAXI@Z`). The landed self
spells it `UAE`. That respell belongs to the K02b header round (0x00A5ED00 is a K02b owner row), together with the out-of-line copy
at 0x00A5EC40.

## Rows at or above 0x00840000
0x008F6DE0 (a named identity binder), 0x00A5ED00 (K02b), 0x00A6A440 (the coordinator passed it to N2 as an exclusion). None is in a
pending S2_* kit.

## What this kit leaves at 0x0099A300 (held for the coordinator, by basis)
- **Not plain respells; the destructor chain goes through an inline derived destructor (forwarder bucket):**
  - 0x00995DF0 (CCompressedMemoryDataInputStream -> ~CDataInputStream -> ~CDataStream -> base);
  - 0x007E7E40 (CActionMoveTo -> ~CActionBase@CTCScriptedControl);
  - 0x00446BE0 (CDiskFileWin32 -> ~CAFile);
  - 0x006AC910 and 0x006E11F0 (the CTCParamsPhysicsBase temporaries -> ~CTCParamsBase).
- **Direct base, but the row's model is a free stand-in that can't call a protected destructor (header ports):**
  - 0x00A8E040 (C3DMeshStripifier, modelled as a free __fastcall function);
  - 0x00820E20 (CMap, `NManager00820e20::CMap::Destroy`; its self is a stand-in too).
- **The rest:** about 49 free-function / `Dtor` / `Destroy` stand-ins, plus the ~CAFile ×8, ~CTCParamsPhysicsBase ×4 and CActionBase ×4
  forwarder spellings.

## Route
`respell_batch.py prep/build` (`KIT.tsv`), with hand edits: the placeholder block replaced by the include, the base renamed, the callee
comments, and the tests moved onto the shared header (each test defines the CBaseClass / CBaseClassNonCopyable bodies it counts).

**Tools note.** `respell_batch.py` proves a binder-only row by objeq_rename only. A binder row whose class model changes needs a leaf
proof with the unchanged self. The kit was built with a 4-line local patch that allows this
(`logs/respell_batch_binder_leafeq.patch`): when a row has no self pair and exactly one call pair, leafeq runs with head_leaf = new_leaf
= the HEAD self. The shared gate needs no change; it already reads LEAFEQ.tsv lines of that shape. The patch is offered as a tools
patch, `N1_TOOLS1`.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 8 sources / tests, 0 gained warnings |
| 3c one name, one address | 1,031 -> 1,031, widened or new 0 |
| residual census | 0 |
| regrade | 5 / 5 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf; the rows and an includer) |
| pk_all | 0 NEQ gained |
| vtgate2 | 4 objects with a vftable, 4 GATE2 OK (`logs/vt_*.txt`; for example ??_7CGameMap: 1 slot, retail 0x0125D558, the ??_G bytes EQ) |
| 6b | 0 clashes, 0 new selves (1 HEAD debt, unchanged) |
| leaf equality | LEAFEQ 4 / 4 |
| owner link (7b) | 0 LNK2005 gained |
| tracker | 0 moves == EXPECTED_MOVES |

## T3
No T3 line is struck or added. The CAUSES_NONHOME strikes are listed above.

## Landing
Independent of the other pending kits (no shared file).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh N1_IDB \
      "land: CGameMap, CHeightMap, CPixelShaderData and CTextureManager derive from the shared CBaseClassNonCopyable and call its destructor by its PDB name (PLAN3 kit N1_IDB)" \
      "PLAN3 N1 N1_IDB: 4 binder respells onto engine/CBaseClassNonCopyable.h, LEAFEQ 4 / 4, 2 table deletes, ??_GCGameMap / ??_GCHeightMap copies now IDENTICAL."
