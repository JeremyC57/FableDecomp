# PLAN3 kit G05: five STLport `_Rb_tree::_M_insert` instances take the private (AAE) spelling their binders and STLport 4.6 use, and four oracle names say what they are

Staged and gated; nothing landed. This is STLport work the coordinator assigned to this agent (with the S2_SPS leftovers).

## Rows (in place)
Each row carries a row-local STLport 4.6 `_Rb_tree` model ("H011 / K027 verbatim") that declared `_M_insert` public. That gave
`...@std@@QAE?AU?$_Rb_tree_iterator...`.
- STLport 4.6 `_tree.h` declares it **private**, and so does the shared `stlport/fable_map.h`.
- 16 of the 20 landed `_M_insert` selves, and the landed binders of four of these five rows, spell AAE.
- The edit is one `private:` line before the declaration (with `public:` after it in 0x00991030's model, where members follow).

| row | instance | binder that already binds AAE |
|---|---|---|
| 0x00883920 | `set<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*>` | 0x00883FD0 insert_unique |
| 0x008AF120 | `map<unsigned long, CombatDialogueManager::TSpeechGroupInfo>` | 0x008AFD00 |
| 0x00990A10 | `map<unsigned long, CThreadedFileManager::CFileObject*>` | 0x00990AD0 (and 0x00991030, respelt here from QAE) |
| 0x00A80C20 | `map<const CANavQuadTreeNode*, long>` | none (a table add) |
| 0x00AD3440 | `map<unsigned long, float>` | 0x00AD3EF0 |

Owner 0x00991030 `insert_unique` is the one landed binder that called 0x00990A10 by the QAE spelling, so it is respelt with it.

**Oracle names.** Four rows had made-up oracle names: `_global::Map_InsertNewNode`, `std_set_insert_uint_pair`, `RBTree_InsertNode`
and `RBTree_Insert`. The regrade flagged them STANDIN_LEAF. They become the qualified STLport names, in the form of 0x00883920's
(`std::_Rb_tree<...>::_M_insert`), so ORACLE_EDITS.tsv has 4 lines.

**Evidence class.** STLport template members are in no PDB name set: not one `_M_insert` in egor / fablewin obj_functions or
egod_carved_names. The tracker therefore moves the rows to agree_std (G05-2). The two sources are:
- STLport 4.6 `_tree.h` (private), with the shared header;
- the landed binders' AAE spelling.

## Proof (`logs/`)
| gate | result |
|---|---|
| rename equality | OBJEQ_RENAME PASS 6 / 6 (1 map line each) |
| regrade | 6 / 6 RELOCATION_MATCH, test PASS (strict headers + strict leaf); 0 STANDIN_LEAF after the oracle edits |
| pk_all | 0 NEQ gained |
| 6b (with tools02d/e) | 0 clashes. The new-self pass read 31 candidate objects (6 landed compiled), and none defines a new self |
| owner link | 0 LNK2005 |
| residual census | 0 |
| tracker | 4 moves split_unknown -> agree_std (0x00883920, 0x008AF120, 0x00990A10, 0x00AD3440) = EXPECTED_MOVES |
| T3 | 1 line (below) |

The tool predicted agree_pdb only, so its tracker check listed the 4 agree_std moves as mismatches (`logs/respell_batch_build.log`). The
kit's EXPECTED_MOVES records what the tracker observed.

Table:
- 1 delete: the QAE spelling at 0x00990A10, whose only binder was 0x00991030;
- 1 add: the AAE spelling at 0x00A80C20, bound by its own row.

Gated at the commit in `logs/GATED_AT.txt` (after S2_RBP landed): `KIT_G05_GATES_PASS`.

## Left (G05-1, T3_ADD)
The three `Process<list<..> >` homes, 0x00883530 / 0x00883640 / 0x00883750, already define the PDB spelling:
`??$Process@V?$list@U..@@V?$allocator@U..@@@std@@@std@@@CScreenEffectPriorityStack@NScreenEffect@@AAEX..` (Ego_r, private, STLport
`std::list`). They have no self line, though, and their only binder disagrees. 0x00880E50 `CScreenEffectPriorityStack::Process()` binds
them as `??$Process@U?$list@..@@@CScreenEffectPriorityStack@NScreenEffect@@@..@@QAEX..`: a nested `list` template, public, on a row-local
model of the headered class.

The fix is a header port of 0x00880E50 onto `engine/NScreenEffect_CScreenEffectPriorityStack.h` FULL, which already has the std::list
members. That branch first needs the private Process template and the three process classes, so the port is booked as a T3 line; the
homes then get their self lines.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh G05 \
      "land: five STLport _Rb_tree::_M_insert instances take the private spelling STLport 4.6 and their binders use, and four oracle names say what they are (PLAN3 kit G05)" \
      "PLAN3 G05: objeq_rename 6 / 6, 4 agree_std moves, 2 table lines, 4 oracle names; the Process<list> binder port booked."
