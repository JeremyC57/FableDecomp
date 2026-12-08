# Landing BEH65 (2026-12-08): the JackOfBladesFlash and MinionLeaveRegion Allocs, with their units

Four runs land: two respell / port runs, then two new-row batches. **1 tier-1 row is left** (3 at the start of BEH65): 0x00EE9450.

| record | rows | kind |
|---|---|---|
| this (uJF) | The JackOfBladesFlash class unit, 4 rows: 0x008D7E60 ctor → `??0CModeJackOfBladesFlash@NCreatureMode@@QAE@AAVCThing@@@Z`; 0x008D7320 → `?SetTarget@CModeJackOfBladesFlash@NCreatureMode@@QAEXAAVCThingCreatureBase@@@Z`; 0x008C3260 → the `CCountedPointer<CModeJackOfBladesFlash>` ctor (FableWin, one PDB); 0x008C0C00 FinishAction, the binder, now fully on shared headers (HEAD used row-local classes). A new add-only opt-in in engine/NCreatureMode_CModeJackOfBladesFlash.h (size assert pinned at line 31; hdrcheck2 `default=same`). 4 table replaces, the fourth moving the made-up `?Destroy_008c2d70` to `CCountedPointer<...>::DeleteData` (one PDB) | respell x3 + port x1 |
| `..._uMR` | 0x0091E4B0 moves from the stand-in `?Update@CAIStateGroup_MinionLeaveRegion_Adapter@@QAEXXZ` to `?Update@CAIStateGroup_MinionLeaveRegion@@MAEXXZ`, ported onto the class's VIRTUAL_MODEL and the shared CThing / CTCPhysicsBase / CThingAICreature headers. It is byte-EQ, so BEH59's one-register DIFF is gone. HEAD's stand-in called physics slot 31 "SetPosition"; it is `CTCPhysicsBase::ResetPosition` (slot 30 is SetPosition). One table line moves the DoNothing call onto its PDB spelling | port |
| `..._nJF` / `_nMR` | New 0x0073A2E0 JackOfBladesFlash Alloc and 0x00900D9E MinionLeaveRegion Alloc (`/Os`, the AvoidRegionExit form) | new x2 |

## Rulings
1. **RN65-1 (coordinator): T3 nf322 and nF325 are restored, not retired.** uMR removes the `_Adapter` alias they mention, but their remaining
   work is still there: the 3-member row-local view and HEAD's callee stand-ins. They were set aside for the land and restored byte-identical
   (R47-2 / R58-2). nf319 (the port itself) is retired by exact content.
2. **NF532-4, waived (gate practice, 2026-12-06): uJF's gained pick-any copies** (`coordinator/NF532_4_SYMEQ.txt`):
   - `??_GCAnimFilterBase@@UAEPAXI@Z` in 0x008D7E60's object is symeq 2bac4ed7ec7e, the same as landed 0x0073FC10 (and BEH64's landing).
   - `??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z` in 0x008D7E60's and 0x008D7320's objects is symeq 03ac7e9d4ed9, the same as
     landed 0x008D73E0 / 0x008D7430 (and BEH61's census).
   - `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ` is EQ at both of its bound addresses.
   - After the waiver, uJF's rename and witness stages ran alone: 4 / 4, control 5 / 5.

## Coordinator checks
- The header is unchanged since the agent's worktree and add-only with the pinned assert. No unit file changed since then.
- land_check:
  - pre PASS; land 4 / 1, 0 held; multi-target 21 → 21.
  - uMR: pk OK; witness OK (control 2 / 2).
  - uJF: per ruling 2.
- Tracker: exactly the 5 expected moves.
  - 0x008D7E60, 0x008D7320 and 0x008C3260 split_unknown → agree_pdb.
  - 0x008C2D70 standin → agree_pdb.
  - 0x0091E4B0 rtti_identified → agree_pdb.
  - BEH65's EXPECTED_MOVES_ALL.tsv put the run column first; the coordinator's copy reorders it.
- New rows (R56-2 recipe): `vland --land` strict RELOCATION_MATCH 1 / 1; objcheck9 0 bad; pk_all NEQ 0 on both (0x00900D9E EQ 2).
- Derived lines: all 7 proposed slot lines applied. They are PDB spellings, with no conflict and no other address.
- agree_pdb is now 34,126.

## Tier-1 count: 1 left
0x00EE9450 CGlobal_DebugCycleThroughSpeechScript::Alloc (R57-2: establish 0x00CDD2F0's retail form first).

## Queued (`PRIORITY beh66`)
- The made-up `??_G` selves 0x008E3700 and 0x00900DC2. Each becomes a thin row: the new objects emit them EQ.
- 0x008E3720's implicit `??1`.
- 0x0091E660's made-up `GetAllRegionNodes` binding.
- The 0x0091E4B0 ExitPoint debt (DEBT.tsv).
