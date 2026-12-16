# Agent B (PLAN4 round 6): state at the pause (2026-12-16, context)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Earlier: PAUSE_STATE_round5.md .. _round1.
Worktree `$S/wt_p4b6` removed at the pause (recreate: worktree add --detach $S/wt_p4b6 origin/FullDecomp). Round-6 scripts: gate6.sh / dry6.sh (+dry_check6.sh) / reset6.sh / commit6.sh (wt_p4b6). gate6p.sh is obsolete (PROC2 applied).

## Done this round
| commit | item | moves | status |
|---|---|---:|---|
| c893cf3ba6 | P4B_EP8 (GlobalSectionName + AttitudeStrings pairs, 2 binder respells, R2 type change; 4 T3 lines) | 5 | queued; gated PASS at b291f284fc |
| e6f54db649 -> 9450fae584 | P4B_DN1 rev 2 (2,269 annotated, 212 exceptions, 87 HELD whose basis cites a PDB; question sent: a/b/c) | 0 | docs kit; do not apply rev 1 |
| (for_A.tsv) | homes 0x00413200 / 0x009F49B0 / 0x009F4A00: thin-row fix flips vtgate2 BAD->OK = A's scope (coordinator rule) | 0 | sent |

## Open
- GGame 0x01228930: one T3 line owed, ride it in the next gated kit's T3_ADD (coordinator: "give GGame one T3 line").
  After A lands the three homes: pair kit GGame / GInkeyBuffer (owner 0x009F49E0) / GScratchBuffer (init respell CUnprovenGlobal_013CB498
  -> GScratchBuffer + 9 binders g_ScratchBuffer: 00be8920 009a60d0 009a6610 00a9ad80 00a98e60 00416148 004161a7 00bde860 00a50c20,
  includers 00a99510 / 00a9b740 as owners; owner 0x009F4A30).
- GAME_REG_KEY: binder edit staged at ep8/held/EULA_DoEULAThings_00401fe0.cpp (needs fable_string.h GetString opt-in; T3 in EP8).
- DN1: waiting for the coordinator's answer on the 87 HELD lines (a leave / b other note / c retire); one-line script change for b / c.
- NEXT: C5 self-row port pilot. List (no build, from r7/pilot_groups.json easy groups minus stl1_29 minus V6, cross-checked in
  R7_VARIANTS.tsv: all CANON_EXISTS, canonical_other_addresses empty): 0042c058 0047c500 004c4890 00579d18 00579d55 00593d76 006f2760
  006f27b0 00813530 00813580 0082f150 0082f7b0 00a2c4e0 00b2f130 008843f0 004c6960 00616f90 00a61360 00ad54b0 005289c0 006c8350
  (21 non-CCharString, non-K6O) + 0x00781670 (CCompareDefString<long> const member-template find, probe5b). Out: K6O 004754c6 007ae1d0
  009ab2f0 009d40b0; CCharString key 008ae380 (later). Kinds: V1 short template args (the row-local _Rb_tree<_Key,_Value> model needs the
  5 STLport args, vector<T, allocator<T> >, _Rb_tree_iterator<V, _Nonconst_traits<V> >; UNMEASURED: ask main first whether in-place
  model widening or a port onto stlport/fable_map.h, and the probe TU decides the bytes), V8
  class/struct key, V4 fake class scope (005289c0, 006c8350). Steps: one probe TU per tree instance with the row's catalog flags,
  objeq_rename against HEAD under the respell map, orphan_check --symbols per new self (6b trap 0x005B1A43), grep pending FILES /
  OWNERS, then respell_batch (stl1/ flow). Threshold 40 %: ask main for the denominator (brief says 26 incl. 0x00781670; buildable now 22, 4 K6O + 1 CCharString parked). Ask main before any stlport/* line. GGame T3 line + A's 0x006F5C10 fold in.
- Then C6 STL2 (claim stlport/fable_containers.h first; threshold 30 %), A's other for_B items ($S/p4a/for_B.tsv: read a copy).
## Tools
- ep8/: syms.py (compile rows, list COMDATs), cmp.sh (HEAD v edited row), merge8.py, rebuild8.sh, SCREEN8 / PRECHECK8.
- dn1/: run outputs; kits/P4B_DN1/dn1_note.py.
## Traps (round 6)
- A local inline helper emitted unreferenced in the object: respelling its call onto a header's __fastcall inline changes that pick-any
  body's bytes, and OBJEQ fails. Keep the helper and respell only the datum.
- Never stage probe files inside the worktree while a gate runs there (I did it for about 10 s; harmless, but don't).

## What the for_A line rests on
- Measured: only the thin-row form of the three homes (vtgate2 BAD -> OK, p4b/cg). Not tried: a selection-only fix keeping the homes'
  models (the form main said would be B's). Inferred, not run: the 6b clash of the GInkeyBuffer / GScratchBuffer thin thunks (from the
  initializer objects' symbol lists + GGame's EP5 STRONGDEF line). FIRST CHECK next round: one strongdef run on those two thunks at the tip.
- Optional T3 owed beside GGame's: 0x004CA390 / 0x004CAA00 keep the local helper GetDefaultSerialisationSectionName (cdecl, emitted
  unreferenced) where 0x004CA010 uses CLevelLoader::GetGlobalSectionName (fastcall, Ego_r).
