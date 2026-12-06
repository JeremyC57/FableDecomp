# Landing BEH8 b1-b6 (2026-12-06): 20 behaviour rows

Agent BEH8's hand-back (worktree base fa5a56ef30). 24 rows matched in the agent's batches; **20 landed**, all RELOCATION_MATCH under
`LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1`, test PASS, no second spelling gained in `reloc_bindings.tsv`.

Headers: 19 of BEH8's 21 touched headers, all add-only (no removed line since base, unchanged at HEAD). Proof: the 673 includers (direct plus
one header level) preprocess identically with and without the overlay (`clang -E -P`, `files=673 differ=0 overlay_pp_errors=0`).
CAIStateGroup_JackOfBladesBase.h / _JackOfBladesStage3.h were left out (they serve only the held 0x009032BC).

## Held at landing (coordinator)
- **0x009032BC JackOfBladesStage3::Alloc**: the agent's own NF532-4 hold (gained NEQ pick-any copy).
- **0x0090295A HoverWander, 0x009029C6 HoverKeepInArea, 0x0090297E HoverAttack, 0x009029EA HoverAttackArea** (b3): ruling 9 below.

## Rulings on RULINGS_NEEDED.tsv
1. Inline empty `~CAIStateGroup_HoverMovementBase() { }` (`_INLINE_DTOR`): **accepted**. The dtor is user-declared protected virtual in both
   PDBs and retail inlines it in every derived `??_G`; the empty inline body is the declaration retail had.
2. R1 wrappers (`#ifndef ..._R1_IMPLICIT_CTOR`) on the copy ctor / dtor where both PDBs mark them compiler-generated: **accepted** (R1: do it
   the way retail does).
3. 0x008FE95B `??0CAIStateGroup_ScriptingBase@@QAE@XZ` is a non-template stand-in for the class template's ctor. The agent found no PDB
   spelling, but FableWin.pdb carries `??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ` (protected): one PDB set, used as proven.
   **Queued** (`PRIORITY beh8`) with that spelling, not the `QAE` layout guess; PerformAction stays NOT_DONE until the respell lands.
4. `?M@S@@QAE...` placeholder spellings at slot 14 of CleanHouse / LightHomeCandle / LightWorkCandle / EatAtHome: respell runs are **BEH lane**
   work (BEH9), with the PDB-set name of the slot method resolved from the vftable that first holds the address.
5. CThingMarker::Alloc 0x0052AD00: **held** until the emitted `??_7CThingMarker` / base vftable COMDATs are proven byte-identical
   (relocations included) to the ones the landed 0x0083D460 Create object carries (NF532-4 waiver test).
6. CThing::Alloc 0x004CD4D0: **held** until 0x00A36F70 has a real name (search PDBs / FSE / EgoCore; else a best-guess name with a
   `descriptive_names.tsv` line). BEH lane.
7. Gained compiler-generated base-dtor COMDATs at 0x008FE394 / 0x008FD8D7 / 0x008FE094 (landed as `@FableDestVal_<addr>@4` stand-ins, pk
   NOADDR): **accepted** like BEH7 ruling 2 (R524-1: NOADDR copies may land); the three respells are queued (`PRIORITY beh8`).
8. `FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER` (real `CIntelligentPointer<CThing> POwner` at +0x34 for an opaque 8-byte pad,
   Ego_r.pdb, new macro, add-only): **accepted**.

## Coordinator rulings at landing
9. **Base vftables emitted as a side effect are gated too.** The four Hover rows emit `??_7CAIStateGroup_EnemyCreatureBase@@6B@` (the inlined
   `??_G` chain) under `_VSLOTS`, whose slot 20 declares a non-pure `IsCombatStateGroup() const`. The emitted copy relocates slot 20 to
   `?IsCombatStateGroup@CAIStateGroup_EnemyCreatureBase@@UBE_NXZ`, a symbol no PDB, landed row or binding has. Retail's vftable 0x0128B8BC
   slot 20 is `_purecall` (0x00BFEA08), and FableWin.pdb's LF_ONEMETHOD marks it pure (the header's VIRTUAL_MODEL branch already says so).
   BEH7's vtgate checks only the row class's vftable. **Held**; the fix is an add-only opt-in in the `_VSLOTS` branch that declares slot 20
   `= 0` (pure), then a regrade with every emitted `??_7` checked (an undefined slot target that is not PDB / bound / landed holds a row).
10. Rows 0x00902392 / 0x00902DB9 reference `?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@UAEXXZ`, the landed spelling of 0x0093D720;
    both PDBs spell it `MAEXXZ` (protected virtual). The reference binds to the landed row, so the rows land; the access respell is queued
    (`PRIORITY beh8`).
