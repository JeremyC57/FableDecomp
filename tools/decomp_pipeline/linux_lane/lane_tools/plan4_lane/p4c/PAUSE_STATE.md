# Agent C (PLAN5 lane C) pause state, round 8, 2026-12-17

Round-7 note: PAUSE_STATE_round7.md (earlier: _round6.._round1). Owner rule: agents never commit or push; kits go to $S/p4c/kits/<KIT>/ + SendMessage "main".
Round-8 scripts: gate8.sh / dry8.sh / dry_check8.sh / reset8.sh (worktree $S/wt_p4c8, removed at pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c8 origin/FullDecomp`; round 9: sed s/wt_p4c8/wt_p4c9/ and 8->9 in script names).
Work dir $S/p4c/dm2:
- cc.sh ADDR OBJ: one row with its catalog flags.
- probe.sh ADDR: caller leaf + every GetDef copy against its home; uses homes.tsv and o/h_*.obj (pre-change objects).
- chg.py OLD NEW: changed COMDATs. cmp.sh, dis.sh.
- build.sh: respell_batch on DM2.tsv + homes.patch + callers.patch. respell_batch reverts caller rows with no rename, so add them to the
  kit by hand: FILES / OWNERS / LEAFEQ (leaf = leaf) / rows.txt, and HDR_AS_HEAD for rows warned at HEAD.

## Round 8 kits
| kit | base gated | rows | moves | status |
|---|---|---|---|---|
| P5C_DM_2 | 9452c58439 | 15 (8 self + 7 callers) | 8 split_fixable -> agree_pdb (004ab990 00637650 006697e0 0078da50 00792350 0079dbb0 00798c10 007a5080) | handed to coordinator |

## Rulings received (round 8)
- Mirrored local models: only after a one-round port onto the engine headers fails. Then a token diff, a T3 port line, and one caller
  only. Other row-local callers needing a mirror go to T3. (00663340's port succeeded; no mirror used.)
- Lane split (ce8906c9f7): every template `group:` unit goes to agent B (pair<>, sort_heap<>, CIntelligentPointer<>, CCharString, ...),
  except the CDefinitionManager GetDef / GetSubDef groups, the `_$E` initializer groups and CDynamicObjectHeap. Lane C keeps the class
  units, the D1 / C3 / C1 / D3 data and initializer records, and CDefinitionManager.

## Queue (next)
1. CDefinitionManager unit, the rest:
   - 006b2660 / 00cde280 with their callers 006b1900 / 00ec2240;
   - the B6d GetDef rows: 0056d0c0 005c0c99 0078b230 007c3a60 007cd760 0083cfa0, with the callers' local spellings;
   - 009acca0; B2 / B3 / B5.
   Records are in $S/p4c/dm/recs.tsv; rerun naming_status first.
2. The DM_2 leftovers (T3 lines in P5C_DM_2/T3_ADD.tsv):
   - 007923c0 if 007be0f9 can be fixed;
   - the size-mode homes 0042aeda 0042b144 005f89f2 005f8a57/ab9/b1b, which need per-T SIZE_BODY header opt-ins, a header kit;
   - 00513160 and 00737f80/ff0, which need caller ports.
3. The shared rows 0x008E0780 / 0x0090FB60 / 0x00BFD290, in a unit kit.
4. Class units by size: NCreatureMode, CTCHeroStats, CThingCreatureBase, CUserProfileManager, CBankFile, CThing, ...
   Then the D1 / C3 data records. C3 left: 01382998 (after S2_SIZE2), 013ca868 / 013ca8a0 / 013ca9f8 / 013b8b04 / 0129ba48.
   B7 0125FEE4 + 006E1F80 + 00B0F670.

## Lessons (round 8)
- GetDef copy shapes:
  - by index: 108 B speed, the header GETDEF_GLOBAL_BODY order plus FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD;
  - by name: 104 B, GETDEF_NAME_BODY plus GETDEF_NAME_ORIGINAL_PASS26 plus REREAD;
  - 98 / 101 B homes are size-mode (optimize s / y off), and a speed caller cannot emit that shape without a SIZE_BODY opt-in.
- Probe one object per caller before any kit: compile it, compare its leaf, comdat_cmp each GetDef copy against its home. That took
  minutes, against 15+ minutes per gate.
- An unmangled `// Leaf:` line fails the strict-leaf regrade (LEAF_MISMATCH) once the row is in a kit: put the mangled leaf there.
- A local model's member names can be wrong: check the Ego_r donor bytes (00663340 read HeroCombatPCDef, not HeroCombatDef).
