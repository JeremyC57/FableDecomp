
### The three binder callee changes (TABLE_CHANGES: 3 deletes)
| row | callee | was (stand-in, only witness this row) | now (already in the tables) | target status (dry run) |
|---|---|---|---|---|
| 0x0072DAC0 | 0x005BC4D8 | `?DrawPreparePrimitives@CTCInventoryBase@@QAEXPAUCViewport@@J@Z` | `?DrawInventoryFrame@CTCInventoryBase@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z` (binding, witness 0x0061B3C0) | split_unknown, 3 -> 2 spellings |
| 0x0072E560 | 0x0072E4C0 | `?CatchMessage@CTCMeshAutomaticEntityCreator@@QAEXPAUCTCMessage@@@Z` | `?CatchMessage@CTCMeshAutomaticEntityCreator@@QAEXABUCMessageOnMeshReplaced@@@Z` (the target's self) | split_unknown -> agree_unverified |
| 0x0082D080 | 0x004BE4E0 | `?PrepareForDraw@CTCGraphicAppearance@@QAEXPAVCEnginePrimitivePrepareInfo@@@Z` | `?Draw@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCEnginePrimitivePrepareInfo@@@Z` (the target's self and PDB spelling) | split_fixable, 4 -> 3 spellings |

- `DrawInventoryFrame` is a made-up name (0x005BC4D8's self is the placeholder `?Hook@T@@QAEXHH@Z`; the PDBs' CTCInventoryBase declares only
  Draw / Draw2DText / DrawInventory*Text). It is chosen because its parameter types are this override's; the address stays split_unknown
  and its naming is open (not this kit's).
- `CMessageOnMeshReplaced` (0x0072E4C0's self) is not checked against the PDB here; the row only stops using a second, invented spelling.
- RESIDUAL_OK (2 lines): the old CatchMessage spelling's text hits are the target row itself and its standalone test; the old PrepareForDraw
  pointer spelling's text hit 0x00835AC0 binds the const-reference spelling. Step 3d's compiled census finds 0 objects for each.

## Not built or dropped (T3_ADD.tsv, 4 lines)
- **0x0054E4F0** (built, dropped after gate run 3): moving `engine/CCountedPointer.h` to file scope (the PDB's CCountedPointer is global)
  renames the row's inline CCountedPointer<NUISystem::CAction> copies onto the global instance, and ReleaseData / ShareData grade NEQ
  against their landed homes 0x00429160 / 0x0053CEAE. Needs the counted-pointer unit (agent B, D5) first.
- **0x0077C160, 0x007E1990** (not built): the parameter becomes the STLport `std::vector<CMeshInfo>`, so the push_back callee
  `_M_insert_overflow` 0x007091A0 (4 table spellings) or the TU's same-TU stand-in moves onto the STLport instance: agent B's unit
  (also in `$S/p4a/for_B.tsv`). Their slot is in the CAGraphicAppearanceComponent sub-vftable (col 12), so the R11b proof here does not
  show placement for them; they need a placement re-check when reopened.
- **0x008ED2B0** with binder 0x0074E240 (not built): the split stays unless 0x0074E240 calls the new spelling, which needs a class named
  CTCContainer in that row; `engine/CTCContainer.h` exists (4 includers), so a new local model is a step-1e stop. Route: a guarded
  override-only opt-in on CTCContainer.h (protected `virtual void OnSerialise(CPersistContext&, bool)`, CTCBase slot 1, F1-H1 test),
  then 0x0074E240 includes it. A question to the coordinator.

## Tables
- self_symbols: 17 replaced in place. Step 3c 1,019 -> 1,019, widened or new 0.
- reloc_bindings: 3 deletes (above). descriptive_names: none. RESIDUAL_OK: 2 lines.

## Tests
All 17 behaviour tests are standalone models with their own local classes and bodies (none links the row object), so none is staged.

## Gates (`logs/land_check.log`, run GATE_RUN)
GATE_DETAIL

## Passed / failed / unopened per kind
| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| R11b base-anchored signature (task list of 20 + 0x008ED2B0) | 21 | 17 | 1 (0x0054E4F0, step 5 NEQ of renamed counted-pointer copies) | 3 (0x0077C160, 0x007E1990 STLport; 0x008ED2B0 header claim) |
