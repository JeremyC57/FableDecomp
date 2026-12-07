# Landing BEH63 (2026-12-07): the PerformAction unit onto the ScriptingBase template, and its Alloc

Two runs land. **6 tier-1 rows are left** (7 at the start of BEH63).

| record | rows | kind |
|---|---|---|
| this (uPA) | 7 rows move onto the PDB spellings of `CAIStateGroup_ScriptingBase<CAIStateGroupBase>` and `CAIStateGroup_PerformAction`: 0x008FE95B base ctor (one PDB), 0x008FEA25 base `??_G`, 0x008FEF8B PerformAction ctor (base call now the template ctor; file-wide `optimize("s")`, which its `??_G` needs for `pop ecx`, as its sibling Allocs), 0x008FEF9D `??_G`, 0x00935160 CanFire (a 327-byte re-port), 0x009352B0 IsRunnable, 0x009352C0 Update (its `Fired` call respelt to the template, closing 0x009350C0's split). Two add-only header opt-ins (hdrcheck2 `default=same`, includer proof 4 / 4) | respell x6 + port x1 |
| `..._nPA` | New 0x00902021 `?Alloc@CAIStateGroup_PerformAction@@SIPAVCAIStateGroupBase@@XZ`, on the implicit ctor (R1), `/Os` | new x1 |

TABLE_CHANGES (5):
- `??_7CAIStateGroup_ScriptingBase@@6B@` → the template spelling, with the R58-3 census (`evidence/CENSUS_vftables.txt`).
- The 0x008FE95B base-ctor binding: from the made-up `??0CInterestingToVillagersDef@N_008fe95b@@` to the template ctor.
- The `Fired` respell.
- A `CanFire` add.
- The made-up `?GetPosition@CThing@NCondition00935160@@` line at 0x004C73D0 deleted (its only witness was 0x00935160).

The 0x008FE95B descriptive_names line is removed (one-PDB name now). Catalog relabels from `relabel.tsv`.

## Rulings
- None needed. 0x009352C0 fails strict headers at HEAD and now alike (R57-3 parity), so it is graded non-strict; the other six pass strict.
- T3 nf290 names 0x009352C0 but asks for later work. It was set aside for the land and restored byte-identical (R47-2 / R58-2; the queue diff
  is empty).

## Coordinator checks
- Both headers are unchanged since the agent's worktree and add-only.
- uPA (land_check):
  - pre PASS; land 7, 0 held; multi-target 22 → 22.
  - pk 0 NEQ on all 7 objects.
  - Witness: 0 rows miss a pair; control 7 / 7.
- nPA (R56-2 recipe):
  - `vland --land` strict RELOCATION_MATCH 1.
  - objcheck9 0 bad.
  - pk_all on the landed object: EQ 3, NEQ 0.
  - Option S (R58-1): one LNK2005, the implicit ctor copy against 0x008FEF8B, in one FableWin compiland.
- Derived lines:
  - All 4 proposed slot lines (IsRunnable, Update, witnesses 0x008FEF8B / 0x00902021) applied. They are PDB spellings, with no conflict and
    no other address; one is a duplicate add.
  - land_check's own `?v00@` / `??_E` lines are skipped.
- Tracker: exactly the 8 expected moves, all to agree_pdb (0x004C73D0, 0x008FE95B, 0x008FEA25, 0x008FEF9D, 0x009350C0, 0x00935160, 0x009352B0,
  0x0128B044). agree_pdb is now 34,103.

## Tier-1 count: 6 left (none attempted by BEH63)
- 0x00742710 / 0x00744250 / 0x00744160 / 0x0073A2E0: class units. BEH63's census additions are in HELD.tsv:
  - 0x0073FD80's made-up slot-0 self;
  - 0x00743DB0, retail's unlanded out-of-line WalkInAllDirections ctor and a third caller of 0x008EAC40;
  - 0x008EAC40's self takes `CThing*` where the PDB has `CThing&`.
- 0x00900D9E MinionLeaveRegion (one register choice).
- 0x00EE9450 (R57-2).

## Queued (`PRIORITY beh64`)
- CanFire's re-port onto the CTCAIScratchpad inline getters. CTCAIScratchpad.h is granted add-only to the BEH lane. This is listed debt
  (DEBT.tsv).
- T3 nf314's census entry for 0x00935160 is stale.
