# Agent B (PLAN5 round 17): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`; round-17 work in `$S/p4b/r17/`. Earlier notes: PAUSE_STATE_round16.md .. _round1.
Round-17 scripts: gate17.sh / dry17.sh / reset17.sh / dry_check17.sh (worktree wt_p4b17, removed at the pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b17 origin/FullDecomp`). Agents never commit or push (owner rule).

## This round
- **P4B_R17A gated** at abd0e62ae6 (KIT_P4B_R17A_GATES_PASS, 7 moves: 1 agree_pdb 0x00788DBE, 6 agree_descriptive via placement_guesses).
  Kit at `$S/p4b/kits/P4B_R17A/`, handed to main. Coordinator approved the PDB route before the build.
  - Finding: the 42 "Assign" rows (?Assign@CIVCP / ?Assign@AutoTinyCountedHandle) are FableWin's void const& member template
    `CDefPointer<const T>::SetDynamicCast<const CDefClassBase>` (one PDB). R16A's search missed member templates (kit FINDINGS.md).
  - Recipe: keep the row's `#pragma optimize("s", on)`, define FABLE_RETAIL_DEF_CLASS_BASE + FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD,
    include engine/CDefPointer.h, forward-declare CDefClassBase and T (including the T def header made cl run past 150 s), then
    `template void CDefPointer<const T>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>&);`. EQ, 47 B.
  - Build: r17/build17.sh (reset, respell_batch prep, gen17.py plan.tsv, build). Tables: r17/mk17.py. Probe: r17/probe17.py
    (use forward decls; cc14's 150 s timeout). Kit assembly: copy out/ minus _work, mk17 ORACLE/CATALOG_EDITS + DECISIONS, stage
    placement_guesses = tip file + PG.tsv. FILES.tsv column 6 for a replaced file is plain `sha1sum` of the tip text, NOT the git blob id.
  - LEFT (35, no T3): tc_shot_definition 0x007BE70B/73A/769/798 (2 names: Fireball, DrainLife; 4 copies; the module tc_shot_definition_base
    interleaves there, check its SetDynamicCast names), tc_village 0x0065E5B7/689/7F6/825 (2 names, one is SetDynamicCast<const CThingBaseDef>);
    27 rows whose TU is not settled (list in the kit README). Possible next angle: count SetDynamicCast names of BOTH bracket modules
    (e.g. tc_hero_stats 2 + tc_register 1 = 3 rows at 0x0057F846..; tc_inventory 1 + creature_action 5 = 6 rows at 0x00592E40..) and
    ask the coordinator whether a pair-count-equal bracket counts as a placement guess.

## Exact next steps
1. Brief item 2: C6 by container class. Scoped only: `__uninitialized_copy<>()` has 111 rows in assign/b C6 parts
   (r17/c6_uc.tsv; column 13 = target spelling with the real T). HEAD sources are generated placeholder bodies
   (`UninitCopy_SElementN` / `Uninit_copy` / `__uninitialized_copy` with SElementN structs, `__fastcall`, Dinkumware-style
   `_Uninit_copy` with a by-value allocator). The landed pattern to copy is 0x00AD1990: `#include "stlport/fable_containers.h"`, the T model
   (engine/<T>.h when it exists, never a local struct then), and `template T* std::__uninitialized_copy<T*,T*>(T*,T*,T*,std::__false_type const&);`
   (`__true_type` for POD T: check fable_containers.h line ~574..620 for the POD path and the per-TU opt-ins). Needs a generator (gen per
   element kind) and one pilot kit; report if the first three C6 kits stay under 30 moves each.
2. Then the brief's item 3 list (0x006F5C10 STL-R2, C6 leftovers, `_M_create_node` 0x005F9E60 / 0x005F9EA5, R16A follow-on Reset rows
   0x006B0780 / 0x00780D20 / 0x007A0630 then retire the AddRef opt-in; D5b, C5, D7, B8).
