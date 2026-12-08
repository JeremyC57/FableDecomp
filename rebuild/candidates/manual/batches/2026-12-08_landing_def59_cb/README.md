# Landing DEF59 (2026-12-08): CTCIdleScheduler on engine/CTCIdleScheduler.h, its implicit destructor, and both idle-map families

Three records land 16 rows in this order: cb, cd, cc. There are 15 tracker moves (agree_pdb +7, agree_std +8; 34,158 / 5,547 after).

| record | rows | kind |
|---|---|---|
| this (cb) | 0x004E1537 `??0CTCIdleScheduler@@QAE@AAVCThing@@@Z` is ported onto engine/CTCIdleScheduler.h with the new opt-in `FABLE_RETAIL_CTCIDLESCHEDULER_IMPLICIT_DTOR` (Q59-1). 0x004E3275 becomes `??1CTCIdleScheduler@@UAE@XZ` (the compiler-generated destructor, both PDBs) and 0x004E3259 `??_GCTCIdleScheduler@@UAEPAXI@Z`, both thin rows of the 0x004E1537 file; 0x004E3F3F (`??_GCIdleSchedulerDef`) is a thin row of 0x004E3F21's file. The `<EIdleStateGroup,CAIStateGroupBase*>` and `<EIdleStateGroup,long>` trees: 0x004DD56C / 0x004DD52B `~_Rb_tree`, 0x004DBC3A / 0x004DBBED `clear`, 0x004DD542 `_Rb_tree(less, allocator)`, 0x004DBC63 `_Rb_tree_base(allocator)`, 0x004DFAA7 `map()`. | port + 10 respells |
| `..._cd` | The `<EIdleStateGroup,long>` twins of cb's constructor family: 0x004DFA89 `map()`, 0x004DD501 `_Rb_tree(less, allocator)`, 0x004DBC16 `_Rb_tree_base(allocator)` (F59-4). Answers T3 nf303's 0x004DFA89 line (entry 715), which is retired (`T3_PULL.tsv`). | 3 respells |
| `..._cc` | Two new rows, the unreferenced `~map` stubs 0x004DFAA2 (`<EIdleStateGroup,long>`) and 0x004DFAC0 (`<EIdleStateGroup,CAIStateGroupBase*>`), FableWin.pdb publics (one PDB set). | 2 new rows |

The agent's per-run records are `AGENT_README.md` in each folder. Its root hand-back files are here, as `AGENT_*`. Its answer to account B's
0x0082AFA0 question is `q_b0082afa0/README.md`.

## Rulings (coordinator)
1. **Q58-1 answered, Q59-1: accept.** Ego_r.pdb and FableWin.pdb both mark `~CTCIdleScheduler` `public virtual compiler-generated`, and
   retail 0x004E3275 has no vptr store, the implicit destructor's shape. engine/CTCIdleScheduler.h gains the add-only opt-in
   `FABLE_RETAIL_CTCIDLESCHEDULER_IMPLICIT_DTOR`, which drops the user-declared `virtual ~CTCIdleScheduler()`. The destructor stays virtual
   (it overrides `~CTCBase`). Without the macro the header preprocesses identically: the coordinator's ppid over all 131 landed includers
   with HEAD's header as overlay gives 0 diff. Announced to account B.
2. **Q59-2: to the owner.** B's binding `??$find@J@?$_Rb_tree@JJ...` → 0x00616580 stands: every receiver of both copies is `set<long>`
   (q_b0082afa0). The second byte-identical copy, 0x00B2EB20 (account A's self and the 0x00B2D9F0 binding carry the same spelling), has no
   proven spelling; the best evidence is `find<unsigned long>`. Option (a), letting B's row land with the RELOC_CONFLICT explained (multi-target
   21 → 22), needs the owner. Option (b) did not match. The 0x00616580 self and 0x0075D8B0 binder NAME_FIXES wait on it.
3. **Table count (cb).** The agent's TABLE_CHANGES.tsv had the `~_Rb_tree<EIdleStateGroup,long>` add twice (witnesses 0x004E3275 and
   0x004E3F3F). reloc_bindings keeps one line per (symbol, target), so apply_table refused the whole table and the lander's count check
   failed. The 0x004E3F3F duplicate was dropped (this record's TABLE_CHANGES.tsv is the corrected file), the table applied 9 / 9, and the
   tracker / pk / witness stages were rerun (`logs/post_rerun.log`). The first run's witness failures were that unapplied table.
4. **Derived slot lines:** `?GetClassTypeName@CTCIdleScheduler@@UBE?AVCCharString@@XZ` → 0x004E156C is applied (its target's own self).
   `??_E` → 0x004E3259 (slotscreen CONFLICT with the `??_G` self) and `?GetInterfaceType@...` → 0x004E1566 (an unlanded row with no self)
   are held (`DERIVED_TABLE_CHANGES_held.tsv`). 0 tracker moves after them; multi-target 21 → 21.

## Table changes (for account B: a new row calling an old spelling no longer binds)
- cb: 9 deletes, 9 adds (TABLE_CHANGES.tsv). Deleted made-up lines: `??0CIdleStateMap@@QAE@XZ 004dfaa7`, `??0CIdleWeightMap@@QAE@XZ 004dfa89`,
  `??1CMember_004dd52b@@QAE@XZ 004dd52b`, `??1CMember_004dd56c@@QAE@XZ 004dd56c`, `?CTCIdleScheduler_Destruct@@YIXPAX@Z 004e3275`,
  `?DestructMember_004dd52b@@YIXPAX@Z 004dd52b`, `?CActiveFile_helper_004dbc3a@@YIXPAUCActiveFile@@@Z 004dbc3a`, `@AF_helper@4 004dbbed`,
  `?ListNode_AllocateNode_004dd542@@YGXK@Z 004dbc63`. Each is replaced by the target's STLport / PDB spelling.
- cd: `?ListNode_AllocateNode_004dd501@@YGXK@Z 004dbc16` → `??0?$_Rb_tree_base<pair<const EIdleStateGroup,long>,...>`, plus the
  `_Rb_tree(less, allocator)` add at 0x004DD501.
- cc: none (unreferenced rows).

## Coordinator checks
- cb + cd with `session_kit/run_template.sh`: pre 2 / 2 PASS (after the T3 retirement); lander 11 + 3 landed, 0 held, multi-target 21 → 21;
  tracker exactly the 13 expected moves; pk_all --leaf OK; witness control 11 / 11 and 2 / 2.
- cc with `session_kit/batch_template.sh`: MANIFEST_ROW lines inserted in address order; vland strict 2 / 2 landed; objcheck9 0 bad; tracker
  None → agree_pdb for both.
- The header change: ppid 0 diff over 131 includers (ruling 1).

## Open (queued as `PRIORITY def60`)
- Q59-2 (owner), then the 0x00616580 self and 0x0075D8B0 binder (AGENT_NAME_FIXES.tsv);
- the CTCInventory self flips 0x00582944 / 0x005907A6 / 0x00591E5E / 0x00591E8C and the held derived lines;
- the rest of def58 (iterator / distance selves, D55-1) and BRIEF_DEF58 scopes 2 and 3 (AGENT_HELD.tsv);
- 0x004E1566 GetInterfaceType's row.
