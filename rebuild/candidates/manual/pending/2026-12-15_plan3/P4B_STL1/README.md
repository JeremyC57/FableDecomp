# P4B_STL1: the STLport C5 pilot (ruling R7), 26 `_Rb_tree` spellings and 2 hub deletes (agent B, PLAN4 round 5)

**Gated: KIT_P4B_STL1_GATES_PASS at ac4ced0eac. Tracker moves: 28.**

## Scope and screen

R7 defines STL1 as the 29 pure-letter C5 addresses (`R7_VARIANTS`): V2 is the access letter and V5 is a find that is not a member template. The edits are in place, in each row's own row-local STLport model; no `stlport/*` file is touched. The canonical spelling is what VC7.1 emits from the repo's stlport headers, and the probe wins over a reading of the source.

### Probe hand-check (`logs/probe5.cpp.txt`, `logs/probe5b.cpp.txt`, compiled rc=0)

- **0x00B2E630**: the binder's `??$_M_find@U?$pair@JJ@std@@@...ABE...` is emitted exactly, so it stays in the kit.
- **0x00781670**: the binder's const member-template find on the `CCompareDefString<long>` tree is emitted exactly, and Ego_r agrees on the comparator (CFireEffectCreationSet::ContainmentMap). But the self row models `std::less<CDefString>` and the non-const find. That is not a letter respell. It goes to the self-row port pilot (accepted by the coordinator) and is not in this kit.

### Edits (`logs/v2.py.txt`, `logs/v5.py.txt`; each checked with `logs/chk.py.txt`, the canonical spelling defined or referenced in the row's object and no old spelling left)

- **V2** (18 rows: `_M_insert`, `_M_upper_bound`). The member's declaration moves under `private:`, as STLport 4.6.2 `_tree.h` declares it; VC7.1 then emits access letter `A`.
- **V5** (7 rows, plus 2 mixed). `_M_find` becomes the STLport member template `template <class _KT> _Link_type _M_find(const _KT&) const`. Its declaration and out-of-line definition change. An explicit instantiation `_M_find<key>` follows the row's `template class _Rb_tree<...>;`, because a class instantiation does not instantiate member templates.
- **V5, find rows.** `find` becomes `template <class _KT> iterator find(const _KT&)`, with its explicit instantiation `find<key>`: 0x006F1070, 0x00777120.
- **0x00A608F0** (V8 as well): `pair` is declared a `struct`, as STLport 4.6.2 `_pair.h` does.
- **0x00B2E630, 0x00A608F0:** `_M_find` is also made private.
- **Tests:** none includes a row source or calls a changed member, so no test changed.
- **Includers and verbatim TU copies:** none for any row (a grep of each source name and of "owner TU (from the landed row 0x<row>").

### Rows

There are 27 owner rows: 22 self rows, plus 5 binder rows whose local model spelled the callee with `Q`. The binder rows are 0x00AD28E0, 0x00553C50, 0x00568AD0, 0x00777BA0 and 0x009AB870, the `insert_unique` callers of 0x00513940, 0x00553A00, 0x00568500, 0x00777790 and 0x009AAF70.

respell_batch.py proved every row (objeq_rename, plus one leafeq for 0x00A608F0) and assembled the kit:
- RENAME (27 lines), SELF_SYMBOLS / RENAMED (22 self respells), LEAFEQ (1);
- TABLE_CHANGES: 5 deletes of the binders' old Q spellings, whose definer check found nothing kept.

## Passed / failed / unopened (per address)

| Kind | Screened | Passed | Failed | Out (hand-check) |
|---|---:|---:|---:|---:|
| V2 | 18 | 18 | 0 | 0 |
| V5 (incl. 2 mixed) | 11 | 9 | 2 (0x005B1A43, 0x005B1A8D: step 6b) | 0 |
| V5 (const twin, comparator) | 1 | - | - | 1 (0x00781670) |
| **all** | **29** | **26 (90 %; 26 of 28 after the hand-check)** | **2** | **1** |

The R7 pilot threshold is 50 %, so the route passes.

**The two failures** (`logs/gate_P4B_STL1_run1_strongdef.log`, `logs/STRONGDEF_run1.txt`).
- Both respells emit the canonical spelling and regrade.
- But landed objects outside the kit already define that spelling with different pick-any copies: 12 clashes, one copy strong (0x005AECC0).
- They are dropped, with one T3 line (`T3_ADD.tsv`). Their callers' own `_M_find` copies have to reach retail's first.

**The hub deletes** (R7). TABLE_CHANGES carries 2 deletes: the stale no-std spellings `?_Rotate_left@?$_Rb_global@_N@@...` (0x0042951B) and `?_Rotate_right@...` (0x0042955B). Their witness 0x0042971D spells only the std forms on its tip object. Both addresses move split_unknown -> agree_std.

The third hub delete, `?_S_maximum@_Rb_tree_node_base@@...` at 0x0041C800, is NOT carried. Step 3b's census (run 1) found it still spelt by 8 landed rows outside the kit: the 0x00834FD0..0x0083B120 tree family (stdRbtree_clear, _Merase, erase, distance, set ctor rows). It closes once that family carries the std scope.

## Gate (`logs/gate_P4B_STL1.log`): KIT_P4B_STL1_GATES_PASS at ac4ced0eac (533 s)

| Step | Result |
|---|---|
| 1 | include_gate: 27 changed paths, 0 includer lines |
| 3 / 3c | 7 table deletes, 0 misses; 22 respelt selves, 0 descriptive lines left on an old spelling; 3b residual binders 0 |
| 4 | regrade **27 / 27** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 5 | pk_all EQ 11, NOADDR 184, NEQ 0; 14 owner NEQ copies unchanged from HEAD |
| 6 | no vftables |
| 6b | 0 clashes; new-self check: 22 new selves, 28 outside definers, all identical pick-any copies, 0 T3 debt |
| 7c / 7d | OBJEQ_RENAME PASS on all 27; LEAFEQ PASS 0x00A608F0 |
| 7b | owner link: 27 new owner objects, LNK2005 / LNK1169 lines 0 on both sides, nothing gained |
| 8 | moves **28**, expected 28 (dry run `logs/tracker_dry.txt`); 0 addresses gain a spelling |

- **N1_TOOLS3 lines:**
  - NEQ 0 and no bookings.
  - 4 listed no-home copies, unbooked and unreached (`logs/NOHOME_gained.txt`). These are 0x00A608F0's inline helpers (`_M_root`, `_S_key`, `_S_left`, `_S_right`), renamed by the `struct pair` spelling.
- **Multi-target:** step 3c clean.
- **LNK2005:** none; LNK1169: none.

## Tracker moves (28, all split_unknown -> agree_std)

- **26 C5 targets:** 00513940 00527d20 00534df0 00553a00 00568500 0056deb0 005b18aa 005b18d7 005b1ac5 005cbf72 005cc04a 005d8446 005f840c 005f8444 00624240 006f1070 00777120 00777790 0079f150 009aaf70 009d7990 009ef0d0 00a608f0 00b2e630 00b983d0 00bd8a60.
- **2 hubs:** 0042951b, 0042955b.

## T3

- **Fixed:** none. A grep of every row and target address and of both hubs finds no T3_PORT_QUEUE line.
- **Added:** 1 line (0x005B1A43 / 0x005B1A8D, above).

## Landing block

- Queue subject: `land: P4B_STL1, the STLport C5 pilot: 26 _Rb_tree members take their STLport 4.6.2 access and member-template spellings, 2 stale hub spellings deleted, 28 tracker moves`
- Body: `PLAN4 R7 (canonical = what VC7.1 emits from the repo's stlport headers; probe5). 27 rows' row-local STLport models change in place: _M_insert / _M_upper_bound under private: (V2), _M_find / find as member templates with explicit instantiations (V5), pair as a struct (V8, 0x00A608F0). 22 self respells and 5 binder respells, each proven by OBJEQ_RENAME. 5 old binder spellings and the two no-std _Rotate_left / _Rotate_right hub spellings are deleted. One T3 line (0x005B1A43 / 0x005B1A8D: outside callers define the new spelling with other copies). 0x00781670 goes to the self-row port pilot. Gated at ac4ced0eac: 28 moves = expected.`
