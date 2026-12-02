# C28 (wfr3 closure pool, porter W3C28): notes

## For the coordinator (hand steps; no lane tool reads them)
0. No claim line `wfr3-C28` exists; land_check pre's holds stage will stop on it, as for the earlier C pools.
1. Apply: the two rows of `batches/C28/rows/` AND their rewritten tests `batches/C28/tests/<a>_test.cpp` (the HEAD tests were
   self-contained host copies of the row-local models; the new ones include engine/CPersistContext.h and link the row object).
   TABLE_CHANGES.tsv: 2 deletes (apply_table --dry: misses 0, multi-target 21 -> 21). HAND_TABLE_CHANGES.tsv is header-only.
2. **descriptive_names.tsv: remove the 0x00800D30 line** (DESCRIPTIVE.tsv `REMOVE` line): its self is now the PDB name
   ??$Transfer@VC2DVector@@@CPersistContext@@QAEXPBDAAVC2DVector@@@Z (Ego_r + FableWin). The tracker dry run applied that removal
   (spec descriptive_remove) and moved 0x00800D30 agree_descriptive -> agree_pdb.
3. **.drectve:** each new object gains ONE compiler `/alternatename:<3-arg template>=<3-arg non-template>` line (the declaration-only
   call of the header's member template). NF531-1: the declaration is in engine/CPersistContext.h (line 28, unconditional), no
   `drectve unit` T3 line names the rows or targets, and the right-hand side is bound / declared only by the binder's own HEAD table
   line and source, both gone with this batch (census: no other emitter). RULINGS_NEEDED C28-R1 asks to confirm that reading
   (the condition read after the batch's own delete). If the ruling is "no", hold both rows; nothing else depends on them.
4. T3 lines 2803 / 2804 (nf374 skipped-port, "port per NF303 Q2 ... emits a new /alternatename line") are answered: T3_PULL `close`.
5. One deviation from the brief: u4 took THREE probes (the brief says at most two). Probe 2 DIFFERed 42v44 for a reason read off the
   landed 0x008008B0 (its EQ copy of the same function uses FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26); probe 3 added exactly
   that opt-in and matched. Reported here so a verifier can weigh it.
6. Two pre-existing conditions found by the gates, neither changed by the batch: DEBT C28-D1 (six landed rows carry NEQ pick-any
   copies of the u2 self, three of them leaf-referenced, already bound to 0x00485B44 before this batch) and C28-D2 (six identical
   pre-existing duplicates among the landed Transfer definers in the definer link set, HEAD 6 / new 6). My link expectation said 0
   for that set; I state the miss rather than rewrite the expectation.

## Result
- 14 units, each with a probed verdict (VERDICTS.tsv, one reason each): **2 ported** (u2, u4), 2 header_lane (u7, u12), 10 held,
  0 not_naming.
- One land_scripted run dir, `batches/C28/`, 2 rows, each its own unit: 00485b44 00800d30.
- Tracker dry run (one, base + new in one session, REPO_STABLE): exactly the four EXPECTED_MOVES (written first), 0 new splits:
  0x004859AD and 0x00800B90 (the targets) split_fixable -> agree_pdb, 0x00485B44 (binder self) split_fixable -> agree_pdb,
  0x00800D30 (binder self) agree_descriptive -> agree_pdb. agree_pdb 33,011 -> 33,015.

## The recipe (u2 / u4)
- The row-local CPersistContext (and C2DVector) models go; the rows include engine/CPersistContext.h with
  FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS (the inline two-argument `Transfer(name, value) { Transfer(name, value,
  GetDefaultVal<T>()); }`) and FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY + engine/CPersistTraits.h, and explicitly instantiate
  `template void CPersistContext::Transfer<C3DVector|C2DVector>(const char*, T&);` (the landed 0x004107E0 / 0x007E3AA0 form). The
  definition is a pick-any COMDAT like the other landed emitters of the same name (0x00B22670's and 0x008008B0's copies of this form
  read EQ at the two rows' addresses). u4 also needs FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26 (the FableWin-proven zero
  default) and the stream opt-ins its traits specialisation reads.
- Probe 1 (an explicit specialization, the 0x005CC300 form) also graded RELOCATION_MATCH, but its definition is NoDuplicates while
  seven landed objects (u2) / one (u4) emit the same name pick-any: withdrawn for that reason before any batch grade.
- The selves move to their PDB names (both in Ego_r + FableWin), the call binds the targets' PDB selves; laymove 37 / 37 SAME_OFFSET (incl. C3DVector X / Y / Z / sizeof: the u2 row now defines FABLE_RETAIL_C3DVECTOR, which its HEAD include of engine/C3DVector.h did not).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane: u7 (probed: declaration-only std::_For_each gains an /alternatename line from a row-local declaration: C28-F1),
  u12 (CAnimateThing::RemoveAllAnimsWithTypeFlags + CAnimSet::CHasTypeFlags: C28-F2).
- held, probed: u8 (the _For_each respell itself is clean and its copy reads EQ at 0x007FDA80, but the row keeps a leaf-referenced NEQ
  pick-any copy of its same-TU stand-in search body: RN-W2B-1; C28-F3).
- held, binder in T3 column 2: u10 (line 670), u11 (line 534).
- held, NF531-1 drectve-unit T3 line: u1 (line 945).
- held, same-TU body / identity T3 lines: u6 (946 / 2619 / 449).
- held, a self needs research first: u3 (target self is a propagated name, also 0x005CC1E8's self: C28-F4), u5 (binder self
  split_unknown stand-in), u9 (the U/V char_traits fix belongs on the target, T3 1164), u13 (needs 0x00A80000 in the unit: C28-F5),
  u14 (fold or propagated target self: RULINGS_NEEDED C28-R2).

## Process notes
- Tools are C26's, copied with the folder name changed (tools/); added link28.sh.
- LANDING_IN_PROGRESS was present once (the C26 landing) right after my first sandbox setup; I did reading work, re-checked, refreshed
  the sandbox oracles after it cleared (only T3 line numbers had shifted), and re-checked before every lock, orig/ copy and compile.
- At most two compile jobs at a time; every grade under timeout 900; no rm, sleep, kill or git; no tracker run beside a compile.
- Locks (LOCKS.txt): 00485b44 00800d30 007f7850 007fd580, taken before their drafts were graded; all released.
- Compile dirs, sandboxes, objects and the compacted tracker dumps were removed with clean.py at the end (work/ keeps small logs).
