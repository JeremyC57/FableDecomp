# Agent B (PLAN5 round 18): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`; round-18 work in `$S/p4b/r18/`. Earlier notes: PAUSE_STATE_round17.md .. _round1.
Round-18 scripts: gate18.sh / dry18.sh / reset18.sh / dry_check18.sh (worktree wt_p4b18, removed at the pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b18 origin/FullDecomp`). Agents never commit or push (owner rule).

## This round (both kits committed + queued by the coordinator)
- **P4B_R18A** (692bc40a4a, 9 moves standin -> agree_descriptive): the two-module bracket rule (ruling round 18 item 1):
  tc_hero_stats+tc_register 3 rows, tc_inventory+creature_action 6 rows. Files r18/a/ (plan.tsv, gen18a.py, mk18a.py, build18a.sh).
  Bracket table: r16/assign_tu.tsv logic (agree_pdb anchors); r18/clus.out is the nearest-single-module-neighbour view (looser).
- **P4B_R18B** (e98c88f8d6, 15 moves): C6 pilot, 14 `__uninitialized_copy<[const] CCountedPointer<X>*, CCountedPointer<X>*>` rows
  split_unknown -> agree_std (generator r18/gen18.py kind `ccp`; plan r18/b/plan.tsv; mk18b.py; build18b.sh runs gen18 + gen18a)
  + rider 0x006557A0 CDoorDef standin -> agree_pdb (both neighbours agree_pdb player_gui_draw_modules; coordinator accepted, no PG line).
- Coordinator rulings this round: C6 generator-kind kits need >= 5 moves; a placeholder T with < 5 rows of a kind goes LEFT (no T3).
  The 10 C6 rows whose self is already right and only need a caller-binder respell are cheap: bundle them with a T group early.

## D5 SetDynamicCast LEFT (25 rows, no T3)
Counts not exact (README of P4B_R18A lists them): 0x0042A6C3..0x0042A7D0 (6), 0x0042FE4E/7D, 0x0045098C, 0x005B19D9/A08, 0x005BA957,
0x005CC010, 0x005F8121, 0x005F834A/79/A8; tc_shot_definition 0x007BE70B/73A/769/798, tc_village 0x0065E5B7/689/7F6/825.

## C6 `__uninitialized_copy<>()` state (r17/c6_uc.tsv, 111 rows; r18/survey.tsv: per-row self ok?, tag, T, header; r18/callers.py PATTERN
## prints self + caller tracker status from r18/rec.json, a tracker dump taken with R18A applied)
- CCountedPointer group LEFT (10): callers not agree 0x00534760 0x006EFE10 0x006EFE80 0x0098BFF0 0x00AA8F00 0x00AF0A60 0x00B82CC0;
  caller respell needed 0x00A95820(+0x00A97F70) 0x00B82DF0(+0x00B83C30); nested T 0x007F37E0 (engine/CTCLightningNode.h makes cl run >120 s).
- `hdr` kind probe (r18/probe18.py: T's engine header + fable_containers.h + PASS26 macro, explicit instantiation; probe sources r18/probe_<a>.cpp):
  EQ: 0x008B24F0, 0x008B2580 (CCombatAction), 0x00A11210 (CPlane) -> 3 rows (under 5, bundle).
  NEQ by size: 0x008AC140 CScriptThing 58 v 56, 0x00B6BAB0 CVertexShader 53 v 44, 0x00CD25E8 43 v 40 (header copy-ctor shape differs: needs
  a header opt-in or a different _Construct path). Compile errors: 0x00513500 (CLevelLoader header has no CObject::CLevelFiles),
  0x005790C3 (CTCInventoryExperience has no ExperienceSpendInfo), 0x00B31A30 (CEngineCamera has no CDebugScriptElement), 0x007770C0
  (CTCShop.h error at line 18), 0x00786E40 (CSkeletalMorph private), 0x0050D600 (C2DBoxF.h: FABLE_FASTCALL undefined before fable_containers;
  try including fable_containers.h first). These need header rounds (claims) -> LEFT for now.
- 10 caller-binder rows (self already right; touch = caller): 0x0045BCC1->0x0045BCF2, 0x00462F1F->0x00462F50, 0x005654B0->0x00568D40,
  0x006D3770->0x006D4750, 0x006FB1C0->0x006FC130, 0x0085DB50->0x0085E570, 0x0086D530->0x0086E4B0, 0x009CA190->0x009CAD20,
  0x009E11A0->0x009E1750, 0x009EE0A0->0x009EFA50 (0x00AD1990->0x00AD54F0 too). Each caller row declares the callee under a local
  stand-in (e.g. `?CActiveFile_CopyRange@@YIPAXHHPAXPBX@Z`, local Element structs): hand edit the caller's declaration to the std template
  (namespace std, `__fastcall`, real T model / engine header), prove by objeq_rename (respell_batch K line side binder, owner = caller).

## Exact next steps
1. Kit P4B_R18C: the 3 EQ `hdr` rows + as many of the 10 caller-binder rows as prove (>= 5 moves). Then the C6 pair<> group
   (pair<CCharString,...>, pair<K,V> with enums) with a `pair` generator kind.
2. Brief item 3 list unchanged: 0x006F5C10 STL-R2, `_M_create_node` 0x005F9E60 / 0x005F9EA5, AddRef opt-in follow-on rows 0x006B0780 /
   0x00780D20 / 0x007A0630; then D5b, C5, D7, B8.
