# Agent C (PLAN5 lane C) pause state, round 4, 2026-12-17

Round-3 note: PAUSE_STATE_round3.md (earlier: _round2, _round1). Owner rule: agents never commit or push; kits go to $S/p4c/kits/<KIT>/ + SendMessage "main".
Round-4 scripts: gate4.sh / dry4.sh / dry_check4.sh / reset4.sh (worktree $S/wt_p4c4, removed at pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c4 origin/FullDecomp`). Run them under $S/gate_slot.sh.

## Round 4 kits
| kit | base gated | rows | moves | status |
|---|---|---|---|---|
| P5C_NGC_1 | c7486cdcc9 | 29 (24 respell_batch + 0x00651B04 + 4 Option S thin rows of 0x00858130) | 25: 17 agree_descriptive, 4 standin, 1 split_unknown (01375744), 3 split_fixable -> agree_pdb | handed to coordinator |

Also: C12 list ($S/p4c/c12/C12_egod_pins.tsv) committed by the coordinator as plan5/assign/c/C12_egod_pins.tsv (9759cf353c).

## Rulings (round 4)
- NGlobalConsole Ego_d pins on agree_descriptive addresses join lane C through a coordinator-committed pilot list (C12); never land past a LANE FAIL.
- Addresses whose binder is in another lane's lists or RESERVED stay with that owner: 01375714 (00520d00, B), 01375754 (00402510, A), 013b86d6 (006345c0, Codex).
- Lane files win over truth lines (013b86d5 closed the X7 line).

## Lessons (round 4)
- respell_batch's HEAD compile of an Option S thin row reads the EDITED parent, so the tool says "X still present" for thin rows: add them
  by hand (one comment line edit, OWNERS / RENAME / OPTION_S lines); the gate's objeq proves them. The include gate also finds extra thin
  includers (0x00856040): add owner + RENAME + OPTION_S lines.
- Non-row test files (tests/00/85/CombatActionStrikeFixture.inc) are not staged by the tool; add them to FILES.tsv or the tests LINK_FAIL.
- A size-TU row (`// Flags:` with #pragma optimize) is refused by respell_batch ("hand"); hand lines + HDR_AS_HEAD if HEAD warns.
- DESCRIPTIVE.tsv delete lines need `was:<old symbol>` in the note column (dry_check / land_check assert).
- Census mirror: $S/p4c/ngc/mirror (symlinks to $S/census/cache + lane entries from $S/p4c/ngc/drv.py) for rows whose current hash lacks an entry.
- Binder index for screens: $S/p4c/r4/binders.json (target -> [(symbol,row)] at the 7c778e2a31-era tip; rebuild with the snippet in this round's log if stale).

## Queue (next)
1. C3 identifier records still open (screen $S/p4c/r4/c3id.tsv; 55 identifier-only, most with type mismatches or other-lane binders).
   Pattern seen: CGameScriptInterface::Set/Get<X> rows 0x0088fa80..0x0088fc30 DEFINE `unsigned char g_<x>` while game binders read a
   `bool` spelling (013833d0, 013833d8, 013bae18..1c, 013bae25). Needs a ruling: name from the PDB-proven accessor (e.g. CheapHeadLooking)
   as best evidence vs most binders, and EA -> _NA type unification (codegen must stay objeq). Clean same-type ties: 013ca8a0 (MicroThread
   StackTop vs g_pStackTop). Local-static pairs 01437888/898/8a8 bind one static under two functions: an inline-copy question, not a rename.
2. Other C3 kinds (anon+cname 25: file statics `_X` vs `?X@?A0x..`; anon+ep 49 and ep+* 20: EP initializer pairs -> C1/D1 route; ti/guid/real: literals).
3. ??_G / ??_E identity of 0x00AF8A40 / 0x00AF8A70 / 0x00AF8CA0 (brief item 2), not started.
4. Header rounds by unit (CDefinitionManager 69 first), Phase P per closed unit.
