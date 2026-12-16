# Plan 3 kit N1_K6P: 0x0082CAC0 is the compiler-generated CMinimapData copy constructor, ported onto engine/CMinimapData.h (K06 group O, second unit)

Staged and gated; nothing is landed. PLAN3 N1 round 8. Gated on origin `35d072a82d` (`logs/GATED_AT.txt`, `logs/land_check.log`); last
line `KIT_N1_K6P_GATES_PASS`.

**Tracker moves: 3** (EXPECTED_MOVES.tsv = tracker):
- 0x0082C620 split_fixable -> agree_pdb;
- 0x0082C8A0 split_fixable -> agree_pdb;
- 0x0082CAC0 split_pdb_multi -> split_fixable. The CElement60 placeholder binder 0x0082CEA0 still binds `??0CElement60_0082cac0@@QAE@ABU0@@Z` (T3 nf289, open).

## The ruling: the self is wrong; it is `??0CMinimapData@@QAE@ABV0@@Z`, not `??0CEditPrimitiveStats@@QAE@ABV0@@Z`
- **The field offsets decide it** (brief: "field offsets decide CEditPrimitiveStats vs CMinimapData"). The retail body (79 B) copies the
  words at +0x00 and +0x04, then calls these copy constructors, each a proven self:
  - vector<CMinimapData::MinimapTheme> at +0x08 (0x0082C620);
  - CSurface at +0x14 (0x009F2D60);
  - CTexture at +0x24 (0x009F9D00);
  - then it copies the word at +0x2C;
  - and calls vector<CRGBColour> at +0x30 (0x0082C8A0).
- **CMinimapData fits.** Its Ego_r layout is C2DExtentsI +0, vector +8, CSurface, CTexture, ulong, vector. With the retail 12-byte STLport
  vectors in place of Ego_r's 16-byte Dinkumware ones, that gives exactly 0/8/0x14/0x24/0x2C/0x30, size 0x3C. That is engine/CMinimapData.h's
  FABLE_STATIC_ASSERT.
- **CEditPrimitiveStats does not.** Its Ego_r layout (88 B) is six ulongs, three CArray<CCharString> and a map, with no CSurface or CTexture.
  Its own copy ctor is Ego_r 0x00887F10, 97 B.
- **Names, two sources.** Ego_r.pdb and FableWin.pdb both list `CMinimapData(const CMinimapData&)` as *public compiler-generated*.
  FableWin has its debug body in mini_map_display.obj, proc 171, 165 B. The binder 0x0082CD80 (vector<CMinimapData>::_M_insert_overflow)
  already binds this spelling.

## The row (one owner, below 0x00840000; a port onto the shared header, no local model)
- **Before:** the row defined a user-written copy ctor on a row-local `CEditPrimitiveStats` model, with stand-ins `CRetailVector_0082c620`,
  `CRetailVector_0082c8a0`, and local CSurface / CTexture models.
- **After:** it includes engine/CMinimapData.h, engine/CSurface.h, engine/CTexture.h and stlport/fable_containers.h, through their existing
  per-TU opt-ins. The copy ctor is the header's implicit one, emitted as a pick-any COMDAT. That is the compiler-generated shape both PDBs
  give, and no user-written body remains: the wrong-shape-home clause.
  - Scaffolding: `template void std::_Construct<CMinimapData, CMinimapData>(...)` makes the TU emit it.
  - FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY keeps the vector copies out of line.
  - FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP declares the CSurface copy ctor 0x009F2D60. Without it, VC7.1 inlines the copy, giving 92 B v 79 B
    (measured).
- **One build round.** That covered the probe compiles, then a respell_batch build. The shared tool tries leafeq only for at most one
  callee pair, and this row has two (the two vector copy ctors). The build therefore used a lane copy (`$S/names10/c1/rb_local.py`) with
  that limit raised to two, writing one LEAFEQ line per pair. Gate step 7d reads every LEAFEQ line of an address.
- **The file is renamed** to `CMinimapData_CMinimapData_0082cac0.cpp` / `_test.cpp`, the N1_IDC pattern: FILES add + delete, and
  CATALOG_EDITS for Module, Source and TestSource. MANIFEST_RELABEL changes the manifest to CMinimapData::CMinimapData.
- **The test** is the HEAD text, unchanged. It is a self-contained model test that does not link the row.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| 0e / 1e header policy | 2 staged (both take the HEAD text of their old paths), 0 gained warnings; HDR_AS_HEAD 1 |
| 1b catalog | 3 edits; relabel 1 row |
| 3 tables | delete `??0CRetailVector_0082c620@@QAE@ABU0@@Z 0082c620`, delete `??0CRetailVector_0082c8a0@@QAE@ABU0@@Z 0082c8a0`, add `??0?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@QAE@ABV01@@Z 0082c8a0` (0 misses). Multi-target 44 -> 44, new none. Step 3c 1,027 -> 1,027. self_symbols: 1 replaced (respelt self) |
| 3d orphans | 3 symbols lose their last address; 2 candidate objects compiled; 0 define or reference them |
| 4 regrade | 1 / 1 RELOCATION_MATCH PASS (strict headers + strict leaf) |
| 5 pk_all | EQ 1, NOADDR 21, NEQ 0; debt copies changed 0 |
| 6 vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes; selection change 0; new selves 1 (`??0CMinimapData@@QAE@ABV0@@Z`): 1 candidate read, 0 define it |
| 7d LEAFEQ | PASS (79 bytes, 4 relocations, map 3 lines: the self and the two vector copy ctors) |
| 7b owner link | LNK2005 / LNK1169 lines 0 on both sides; gained 0 |
| 8 tracker | moves 3 == expected 3 |

- **N1_TOOLS3 lines.**
  - Debt copies changed: 0.
  - No-home: 21 listed (unbooked, unreached), 0 booked, 0 stopping. They are header helpers the new includes emit: vector, allocator and
    _Destroy members of the two member vectors, `??1CTexture`, `??0__false_type`, and the `_Construct` scaffolding (`logs/NOHOME_gained.txt`).
  - Orphan census: 3 symbols, 2 candidates, 0 orphans.
- **Rows at or above 0x00840000:** none.
- **Overlap.** No pending kit stages engine/CMinimapData.h (this kit does not change it either). No pending S1 / S2 kit names 0x0082CAC0.

## T3 lines
- **Fixed (strike after landing; coordinator):** `nf291 0x0082c620` and `nf291 0x0082c8a0`. The stand-in copy-ctor binders are now the
  vector spellings.
- **Stays open:** `nf289 0x0082cac0`, the CElement60 placeholder binder 0x0082CEA0. It is vector<CMinimapData>::push_back with a stand-in
  self of its own, so it is a separate port: the real T's shared header plus its own self.
- **Added:** none.

## Landing block
- Queue subject: `land: 0x0082CAC0 is the compiler-generated CMinimapData copy constructor, emitted from engine/CMinimapData.h, and its two member vector copies take their STLport spellings (PLAN3 kit N1_K6P)`
- Queue body: K04-K06 group O. Retail copies +0x08 vector<MinimapTheme>, +0x14 CSurface, +0x24 CTexture and +0x30 vector<CRGBColour>,
  which is CMinimapData's layout with 12-byte STLport vectors, not CEditPrimitiveStats'. Both PDBs mark the copy ctor compiler-generated, so
  the row emits the header's implicit copy pick-any. The row file is renamed. Two stand-in reloc_bindings lines are deleted and one added.
  Tracker: 3 moves. LEAFEQ PASS; LNK2005 gained 0.
