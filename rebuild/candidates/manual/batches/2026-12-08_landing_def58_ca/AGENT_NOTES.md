# Agent DEF58 (2026-12-08): the DEF naming lane after DEF57 (worktree wt_DEF58)

## Running count (final): 2 runs, 7 rows handed back; 1 run held (cb)
- Run ca (6 rows, all gates passed: strict + non-strict RELOCATION_MATCH, pk after-table 0 NEQ, census, tracker 7 moves, witness 8/8, land_check): 0x00590D32 ctor port onto engine/CTCInventory.h
  (no `optimize("y", off)`: its ??_GCTCInventory is now tc's 11-insn frameless body, hash 71c66fe2c933), plus the self respells of its
  container callees 0x005931DA (list ctor), 0x00594DF4 (vector<CFadeInFadeOutBase>::resize(n)), 0x00593ED0 (map ctor), 0x00593A9D (tree
  ctor), 0x005932EA (tree base ctor).
- Run td (1 row, all gates passed): DEF57's held 0x00594CD2 (??_GCTCInventory thin row), to land after ca (Q57-1 answered by ca).

## Learned
- 0x004DD56C is a tree destructor, not a list (DEF57's note was wrong): its callee 0x004DBC3A is _Rb_tree::clear (node count test, _M_erase
  0x004DA468 on the root, header reset), the 0x00593AC7 shape. Binder 0x004E3275 is ~CTCIdleScheduler (its only caller 0x004E3259 is
  CTCIdleScheduler's scalar deleting destructor; Alloc 0x004E323C `push 2Ch`): +0x0C IdleStates map<EIdleStateGroup,CAIStateGroupBase*>
  (0x004DD56C), +0x18 IdleStatesWeight map<EIdleStateGroup,long> (0x004DD52B; its clear 0x004DBBED already bound as that tree's clear).

## Held / not reached
- cb (0x004E3275 ~CTCIdleScheduler + 0x004DD56C / 0x004DD52B / 0x004DBC3A): the tree destructors match as explicit instantiations, but the
  ported ~CTCIdleScheduler stores the vptr and retail does not. See HELD.tsv, RULINGS_NEEDED.tsv Q58-1, NAME_FIXES.tsv.
- Not reached: the CTCInventory self flips (0x00582944 / 0x005907A6 / 0x00591E5E / 0x00591E8C), the iterator and distance selves, D55-1,
  and scope 2 and 3.
- Disk: sandboxes, lvw and census objects deleted (agentDEF58 is 3 MB). No background jobs are left.
