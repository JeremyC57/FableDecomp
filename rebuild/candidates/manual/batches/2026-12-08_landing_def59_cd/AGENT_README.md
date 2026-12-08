# runs/cd (DEF59): the map<EIdleStateGroup,long> constructor family (twin of run cb's 0x004DFAA7 / 0x004DD542 / 0x004DBC63)

These three rows are the `<EIdleStateGroup,long>` side of the CTCIdleScheduler / CIdleSchedulerDef maps: IdleStatesWeight (+0x18) and
Period (+0x3C), both map<EIdleStateGroup,long> in Ego_r.pdb. Each is a self respell onto stlport/fable_map.h in the same forms as cb.

| row | self before -> after | form |
|---|---|---|
| 0x004DFA89 | made-up `?map@map_T_004dfa89@std@@QAEPAU12@XZ` -> `??0?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAE@XZ` | explicit instantiation (0x00593ED0 form). FableWin.pdb names it (symbols 848464; publics carry the decorated name). The table already binds this spelling here (witness 0x004E3F21) |
| 0x004DD501 | `?TextureFormat_Handler_16@ListNodeOwner_004dd501@@QAEPAU1@KK@Z` -> STLport `_Rb_tree(const less&, const allocator&)` | explicit instantiation (0x00593A9D form) |
| 0x004DBC16 | `?Alloc_24ByteStruct_12@@YIPAPAXPAPAXPAX1@Z` -> STLport `_Rb_tree_base(const allocator&)` | explicit instantiation (0x005932EA form) |

Callers (retail): 0x004E1554 / 0x004E3F32 -> 0x004DFA89 -> (0x004DFA98) 0x004DD501 -> (0x004DD508) 0x004DBC16.
No header change, no `// Flags:` change. Tests: the existing tests pass unchanged (no new pattern).
Catalog relabels: relabel.tsv (3 lines). No descriptive line: agree_std (Q57-2), and the map ctor is a PDB spelling.

## Table (TABLE_CHANGES.tsv): 1 delete, 2 adds. For account B:
- `?ListNode_AllocateNode_004dd501@@YGXK@Z 004dbc16` -> `??0?$_Rb_tree_base@U?$pair@$$CBW4EIdleStateGroup@@J@std@@...@QAE@ABV?$allocator@...@1@@Z`
  (witness 0x004DD501).
- new: the `<EIdle,long>` tree ctor -> 004dd501 (witness 0x004DFA89). HEAD's 0x004DFA89 called a made-up member with no table line.

## Checked against the main checkout (read-only)
- orig/ = main (6 / 6 files).
- The delete line is in main's table; the adds are bound nowhere else.
- The nf303 line is still in main's T3 queue.
- Witness lines of the 3 rows (enumerated; wit.sh not run): only `?ListNode_AllocateNode_004dd501` (deleted).

## Gates (evidence/)
- **Grades** (GRADE_*):
  - HEAD non-strict: 3 / 3 RELOCATION_MATCH PASS.
  - HEAD strict: 3 LEAF_MISMATCH.
  - New, non-strict and strict: 3 / 3 RELOCATION_MATCH PASS; no warnings beyond the catalog labels.
- **relsym** (in GATES.txt): 0 problems.
- **pk_all v HEAD** (GATES.txt, pk_new_*): 0 new NEQ. GAINED lines are the NOADDR STLport helpers plus EQ copies (the map ctor object's
  tree / base ctors at 0x004DD501 / 0x004DBC16).
- **Object-level gate** (CENSUS_cd_cc.txt, the 182 sources of cb's census, 0 CLFAIL): only the landed 0x004E3F21 object defines the three
  spellings. With cb + cc + cd simulated (PK_AFTER_addrs.tsv), it is 8 EQ, 0 NEQ, including 0x004DFA89 / 0x004DD501 / 0x004DBC16
  (PK_AFTER_cb_cc_cd_004e3f21.tsv). No RETAIL_DISCARDED.
- **Tracker** (TRACKER_cb_cd_relabel.txt, stacked on cb, relabel applied): cb's 10 moves plus this run's 3 (EXPECTED_MOVES.tsv).

## To land
After cb (stacked in the tracker run). The table lines do not depend on cb.

## T3_PULL (T3_PULL.tsv, the exact line)
`nf303	0x004DFA89	port (census)	binder -: entry 715: every stand-in table line binds through a made-up scope, ...` is retired by cb + cd
together.
- The one stand-in line, `??0CIdleWeightMap@@QAE@XZ 004dfa89 004e1537`, is deleted by run cb: cb's port of 0x004E1537 calls the std
  `??0?$map@W4EIdleStateGroup@@J...@QAE@XZ`, which is already bound at 0x004DFA89 (witness 0x004E3F21).
- This run respells 0x004DFA89's self to that same spelling.
- Pull the line when cd lands (after cb).
