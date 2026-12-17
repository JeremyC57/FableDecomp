# Agent B (PLAN5 round 21): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`. Round-21 work is in `$S/p4b/r21/`: b = R21B, d = R21D, c = the B8
GFSerialise draft (not built), a = the dropped Leaf kit. Earlier notes: PAUSE_STATE_round20.md .. _round1.
- Scripts: gate21.sh / dry21.sh / reset21.sh / dry_check21.sh on worktree wt_p4b21, which is removed at the pause. Recreate it with
  `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b22 origin/FullDecomp`, then sed wt_p4b21 -> wt_p4b22 and each script name
  21 -> 22.
- Agents never commit or push.
- Before picking records, run `python3 tools/decomp_pipeline/naming_status.py --out $S/p4b/open_now` and skip anything not open.

## Kits this round (handed to main, none committed by me)
- **P4B_R21B** (gated bc91b9b7cd, queued): C5 access letters. 11 protected STLport internals take `I` (vector `_M_insert_overflow` 7,
  list `_M_create_node`, deque `_M_reserve_map_at_back`, `_Deque_base::_M_initialize_map`). Moves: 11 split_unknown -> agree_std.
- **P4B_R21D** (gated 9452c58439): ruling 21a, `vector::_M_fill_insert` is public (`Q`). 8 binders respelt. Moves: 8 split_unknown -> agree_std.
- Tools: `r21/scope21.py` reads the census-cache self per open record against the table spellings (kinds A / B / C);
  `r21/kl21.py` splits out the access-letter pairs; `r21/b/acc21.py` and `r21/d/acc21d.py` are the access-letter editors.

## Rulings this round (coordinator)
- Items 1 and 2 (`_M_create_node` 0x005F9E60 / 0x005F9EA5, AddRef rows): no truth-fix kit; the T3 lines stay. 0x005F8C1F can ride a
  later fable_map.h kit.
- Cut-short Leaf lines: the tracker fix 26dcdade46 moved 47 records. 11 of my 55 stayed open and were reported (real splits).
- 21a: `_M_fill_insert` canonical is `Q`.
- 21b: `_M_allocate_and_copy` 0x0043212B / 0x006758B0 stay open; never guess a letter.
- 21c-f: LEFT, with FINDINGS lines. They are written in `r21/FINDINGS_r21.md`, to hand to main for FINDINGS_LOG.
- D7: if it is the same T problem as D5b, close it as documented stand-ins with no build. It is (366 of 376).

## LEFT / next
1. B8 iter_swap (9): the tracker's single PDB target is probably the `iter_swap` jmp stub's name, not the swap body's. Ask main before
   any respell.
2. B8 GFSerialise (16): a multi-target port (Reader / Writer stand-ins, callee spellings), not a respell. Only 0x006D3A30 is cheap.
3. B8 P_self 52 (42 are T3; binders sit on CRetailVector-style local models) and the 43 long-diff X_self: not scoped further.
4. The 10 plain-name D7 records (`__linear_insert` ...): not scoped.
5. Brief item 4 (the ~90 non-dtor CCountedPointer members, the other D5b groups): not started.

## Lessons
- The census cache header line (`$S/census/cache/<addr>.<sha1(src)>.tsv`, column 5) gives the object's self with no compile. It is the
  fastest scope.
- Pick an access letter by header default plus census count plus STLport, never by the header's opt-in branch (R21B first used `I` for
  `_M_fill_insert`; ruling 21a reversed it).
- A self respelt onto the protected name can collide at 6b with a binder TU's own differing copy. Check the gate log's "new self" lines
  and drop those rows.
