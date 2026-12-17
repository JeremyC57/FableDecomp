# Agent B (PLAN5 round 15): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`; round-15 work in `$S/p4b/r15/` (probes in r14/). Earlier notes: PAUSE_STATE_round14.md .. _round1.
Round-15 scripts: gate15.sh / dry15.sh / reset15.sh / dry_check15.sh (worktree wt_p4b15, removed at the pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b15 origin/FullDecomp`). Agents never commit or push (owner rule).

## This round
- **P4B_R14A gated** at 51206a322a (KIT_P4B_R14A_GATES_PASS, 21 moves: 4 agree_pdb, 17 agree_descriptive), kit at `$S/p4b/kits/P4B_R14A/`,
  handed to main (SendMessage). Build: r15/build15.sh (prep, gen15.py plan.tsv, respell_batch build); tables: r15/mk15.py (K, DECISIONS, PG,
  ORACLE_EDITS, CATALOG_EDITS); placement_guesses staged = landed file + r15/PG.tsv (rebuild it from the tip if the file changed before landing).
- Finding: the 27-byte copies before each Reset are `??1?$CIVCountedPointer` (module lists ??1 just before Reset), the earlier group is `?Release@`
  (R13A group-then-module-order). Both forms byte-EQ.
- Probe tools: r14/probe14.py SPEC (Reset; spec cols addr T mod kind macros headers; Reset copy is 45 B), r14/probe_rel.py / probe_dtor.py (27 B).
  r14/rec.json regenerated (naming_status --dump-rec, 8 s) for tu14.py.
- T3 (kit T3_ADD): 0x00A3C990 (C2248 private CSharedData); 5 no-T-definition Resets; lib_3d_primitive_2 5 copies v 4 names.

## Exact next steps
1. Brief item 2: CDefPointer Reset header kit (ruling 4: per-row opt-in macro in engine/CDefPointer.h, count includers, 0 non-kit includers differ).
   Rows: single 0x006B0F70, 0x006CA6C0, 0x00732550, 0x00781280, 0x007A31D0; two-T 0x005D9E50/9FF0, 0x006ADE10/E40 (placement guesses).
2. Brief item 3: Assign groups (ruling 5): search the PDB name sets for a void const& member first, else a best-guess name + descriptive line.
3. Then brief item 4 (C6 by container class etc.).

## Ruling 4 scoping (after R14A was committed as ccaa83a238; coordinator: go ahead with ruling 4 and check A's 0x0054E4F0)
- engine/CDefPointer.h has 1627 includers (src + tests + include). Reset is declared at line 61 (the default branch) and line 152 (unproven).
  The FABLE_RETAIL_CDEFPOINTER_RESET opt-in at line 136 has an AddRef body (`if (Object) Object->AddRef();`).
- The 9 CDefPointer Reset rows belong to the 36 byte-identical 45-byte Adopt copies: Release, then `Object = object` with NO AddRef. The
  existing opt-in therefore cannot emit them. Its own evidence (0x00779CD0 `Reset(0)`) does not prove the AddRef, because AddRef on null is
  dead code. The kit needs a new guarded add-only opt-in, e.g. FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT: `Release(); Object = const_cast<CDefPointeeBase*>(
  static_cast<const CDefPointeeBase*>(object));`. Pin FABLE_STATIC_ASSERT_AT first, and step 4b must show the 1627 includers unchanged.
  Probe it with r14/probe14.py's pattern (45 B; T needs its def header for the base conversion).
- 0x0054E4F0 (agent A): not checked this round.
