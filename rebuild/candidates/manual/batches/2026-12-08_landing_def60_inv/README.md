# Landing def60 (2026-12-08): agent DEF60's runs inv, c298, idle; bq409 and invpc held for account B

Agent DEF60 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF60.md`, queue `PRIORITY def60`), coordinator account A.
- Landed: 8 rows in 3 records.
- Tracker: exactly the 5 expected moves (agree_pdb 34,212, agree_std 5,555).
- Headers: no shared header changed.
- reloc_bindings: 1 delete (inv) and 5 adds (4 hand slot lines, 1 derived witness).
- The ~CAFile fold line is added to `rebuild/oracles/fold_list.tsv`.
- Agent files: AGENT_* in this folder; each run's README is its record's AGENT_README.md.
- Held for B: `pending/2026-12-08_def60_held` (README there, B_ANSWERS.md, R60-1 / R60-2).

## Records
- **`_inv` (3 rows): CTCInventory self flips to the PDB public-virtual spellings.**
  - 0x005907A6 ConstructScreen: ported onto engine/CTCInventory.h's complete class.
  - 0x00591E8C GlobalUpdate: ported onto the shared headers. FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE gives retail's release order. Its
    non-virtual binding `?GlobalUpdate@CTCInventoryBase@NInventory@@QAEX_N@Z 005bdd39 00591e8c` is deleted; the UAE line is already bound.
  - 0x00582944 OnCreate: name-only. Its local model gains `virtual` and the bytes are unchanged (DEBT D60-6: the shared-header port is open).
  - The three def58_ca held slot lines are applied (HAND_TABLE_CHANGES.tsv, witness 0x00590D32).
  - pk: one leaf-referenced NEQ, GetSubDef<CCreatureDef> 0x00485815. It is identical in HEAD's object, so it is RN564-2 debt, not new.
- **`_c298` (4 rows): the vector<CHeader*> twins of `batches/2026-12-08_landing_nfb1_c298`.**
  - 0x00C28E50 `_Xlen` becomes the protected IBE spelling; 0x00C28FC0 becomes `std::fill<CHeader**, CHeader*>` (both already bound).
  - 0x00C28E50's EH funclets 0x01213470 / 0x01213479 follow it.
  - Catalog: CATALOG_CHANGES.tsv, applied by logs/catalog_def60.py after the pre stage. Applying it before pre made pre's stale check fail;
    applying it in the hook let the land recheck pass.
  - The post pk "gained copy" `__ehhandler$?_Xlen@...IBEXXZ` is the same 10-byte static stub as HEAD's `...QBEXXZ` one, differing only by the
    rename (disassembly compared). That is the nfb1_c298 precedent; the witness and hand stages pass.
  - Fold question, both ways: retail keeps 34 identical fill bodies at their own addresses, so nothing is folded.
- **`_idle` (0x004E1566 CTCIdleScheduler::GetInterfaceType):** already landed with the PDB spelling. It is ported onto
  engine/CTCIdleScheduler.h, which clears its strict HEADER_POLICY. The def59_cb held slot line is applied.

## Coordinator rulings
- **T3 nf288 (line 87):** its binder clause for 0x00591E8C is resolved by `_inv`. That clause moved to the note column, so the line still holds
  0x005BDD39's stand-in self and its other binders (0x0059B717 / 0x005C2DFD).
- **fold_list.tsv (B's question (b)):** `0099a300 ??1CBaseClassNonCopyable@@MAE@XZ ??1CAFile@@UAE@XZ` is added from the agent's
  FOLD_LIST_ADDS.tsv. Evidence:
  - both PDB type records give ~CAFile as compiler-generated public virtual;
  - the compiled ~CAFile is the same 7 bytes and relocation as ~CBaseClassNonCopyable;
  - retail ~CDiskFileWin32 jumps to 0x0099A300.
  It clears B's RELOC_NAME warning on 0x00409730. Tracker: 0 moves.
- **R60-1 / R60-2 (held for B):**
  - bq409 ports B's landed 0x00409730 (one define) together with the vector<char> / CArray<char> self swap.
  - invpc respells the binding of B's reserved 0x00590F0B.
  - Both wait for B's answer in the coordination log.

## Left open (queue `PRIORITY def61`)
- The rest of def58: the iterator selves 0x004293DB..0x005CBF58 and the distance selves 0x0042A8BD / 0x004753B1.
- F60-4: 11 more landed rows whose self is the made-up `?fill_ENavigatorType@@...`.
- D60-5: CInventoryDef.h FULL v CTCInventoryBase enum clash.
- D60-6: OnCreate's shared-header port.
- The Q59-2 line (0x00616580 / 0x0075D8B0 / 0x00B2EB20) still waits on the owner.
