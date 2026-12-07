# Landing BEH61 (2026-12-07): 3 new tier-1 rows (MeleeCombatNearby2, CalextestData, JackOfBladesStage3) with 3 slot respells

Five runs land: two slot-respell runs, then three new-row batches. **8 tier-1 rows are left** (11 at the start of BEH61).

| record | rows | kind |
|---|---|---|
| this (rM1) / `_nM1` | 0x008FF9A0 respelt from its made-up `_Methods` name to `?GetStateGroupType@CAIStateGroup_MeleeCombatNearby2@@MBE?AW4EAIStateGroupType@@XZ` (FableWin, one PDB); T3 nf319 / nf322 / nF325 retired. New 0x0090236E MeleeCombatNearby2 Alloc, on a new add-only `#elif` opt-in in engine/CAIStateGroup_MeleeCombatNearby2.h (hdrcheck2 `=same`, includer proof 4 / 4) | respell / new x1 |
| `..._rC1` / `_nC1` | 0x00CD4640 / 0x00CD4650 respelt from the made-up `?Hook@T@@` stubs to the PDB `CalextestData::OnPersist` / `Init` (FableWin, one PDB). New 0x00CD4A60 CalextestData Alloc (no RTTI: vtnortti, R56-1) | respell x2 / new x1 |
| `..._nJ1` | New 0x009032BC JackOfBladesStage3 Alloc, with `optimize("s")` scoped to the leaf (R61-1), on an add-only `_ALLOC_DECLS` opt-in in engine/CAIStateGroup_JackOfBladesStage3.h (one static assert pinned at its old line) | new x1 |

## Rulings
1. **R61-1 (coordinator): BEH61's answer to R60-1 is accepted as scaffolding.**
   - BEH61 found the cause of the NEQ `~vector<CIntelligentPointer<CThing>>` copy: the row's file-wide `optimize("s")`, not the shared STLport
     model. Compiling 0x004406D0's source under that pragma reproduces the old draft's copy, and 31 HEAD objects emit retail's shape.
   - Scoping the pragma to the leaf (`#pragma optimize("", on)` after it, the DEF46 / R45-1 form) leaves the leaf unchanged, and the copy is EQ
     at 0x004406D0.
   - The row says `Fidelity: scaffolding`; DEBT.tsv lists it, and a queue line asks for retail's compiland flag form.
2. **NF532-4, applied by the coordinator to nJ1's other pick-any copy.**
   - The scoping moves one other copy to `/O2`: `??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z` (0x004D6915, 30 bytes v 28, not
     leaf-referenced). BEH61's pk reported NEQ 0; the coordinator's pk_all on the landed object shows this one NEQ (`_nJ1/PK_coordinator.tsv`).
   - The copy is symeq-identical, relocations included, to the one 6 landed objects already emit (0x008C37C0, 0x008C3700, 0x008FEC21,
     0x008AFC40, 0x00900E1E, 0x0094BB20, from a 60-object sample; `_nJ1/CENSUS_coordinator.txt`). It is an existing shape, so the waiver
     holds (gate practice, 2026-12-06).
   - Retail's linker kept copies from different TUs, so no single flag setting makes both copies EQ in this object. The re-port line names both.
3. **MeleeCombatNearby2 vtgate2:** every slot is OK. The one remaining line, "MeleeCombatNearbyBase retail vftable ambiguous", is printed
   the same for HEAD's sibling Allocs 0x00902392 / 0x00902DB9. The class header now carries the base's two-model debt (DEBT.tsv; queue line to
   fold the branches).
4. **Option S (R58-1):** each new Alloc's implicit ctor copy gives LNK2005 against its landed out-of-line ctor, as HEAD's siblings do. Each
   pair sits in one FableWin object file.
5. **R56-4 was already ruled** (landing_beh56_uIS): 0x009D8690 needs no further ruling. BRIEF_BEH62 says so.

## Coordinator checks
- The two headers are unchanged since the agent's worktree, and add-only apart from the pinned assert. T3 nf319 / nf322 / nF325 were retired
  by exact content.
- Respell runs (land_check): pre PASS; land 1 / 2, 0 held; pk 0 NEQ; witness OK.
- New rows (R56-2 recipe):
  - `vland --land` strict RELOCATION_MATCH 1 / 1 / 1.
  - objcheck9 0 bad; bindings multi-check unchanged (22 → 22).
  - pk_all (coordinator): nM1 EQ 4 / NEQ 0; nC1 no compared copies; nJ1 EQ 9 / NEQ 1 (ruling 2).
- Derived lines: all 14 proposed slot lines applied. All are PDB spellings; slotscreen found no conflict; none is bound at another address;
  there are no `??_E` / `?v0N@` lines. 2 are new and 12 repeat a binding.
- Tracker: exactly the 3 expected moves.
  - 0x008FF9A0 → agree_pdb.
  - 0x00CD4640 / 0x00CD4650 standin → catalog_standin. Their catalog labels still read `gapscan sub_*`; a relabel is queued.
- agree_pdb is now 34,094.

## Tier-1 count: 8 left
- 0x009D8690 MicroThreadReturn (R56-4, ruled).
- 0x00902021 PerformAction (a template-base unit).
- The 4 class-unit rows: 0x0073A2E0, 0x00742710, 0x00744250, 0x00744160.
- 0x00900D9E MinionLeaveRegion (one register choice).
- 0x00EE9450 (R57-2).
- The blocker map is in HELD.tsv.

## Queued (`PRIORITY beh62`, NAME_FIXES_QUEUE)
- 0x0093D720 OnReadyToAttack: public → protected, with its binders.
- The 0x00CD4640 / 0x00CD4650 relabel.
- 0x00CD4680 / 0x00CD4690: CEmptyData's made-up `?Hook@T@@` selves.
- Fold the MeleeCombatNearby two-branch model.
- R61-1's retail flag form.
