# CCOMBATACTIONBASE_CTOR (00857f30: pointer against reference parameters)
## Name
- 00857f30 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`: Ego_r.pdb and FableWin.pdb (read). 112 landed rows and engine/CCombatActionBase.h (lines 185, 389) already use it. Today's self is the pointer form.
- The pointer form is bound by 66 rows, all through a LOCAL class CCombatActionBase. rows.tsv lists all rows of both forms.
## Rows to edit (drafts/<addr>.cpp, 60 files, made by a script, never compiled)
- 00857f30: declaration and definition by reference.
- 30 rows: base declaration and base call by reference; own name stays (009621f0 also changes its inline constructor, see Settled).
- 24 rows more: also their own constructor by reference, because the PDBs say so (new_self in rows.tsv). A `0` as second parameter means the target is CThingCreatureBase&, passed on as (CThing&)target.
- 008c7390 (CCreatureAction_TrollThrowProjectile with a C3DVector) has no self line; its Leaf goes to the PDB name (Ego_r, FableWin).
- 4 callers still on a pointer form: 008c8c30 008c8f70 (008c94d0, 008c95b0), 008df510 (008e45b0), 008e06e0 (008e49c0).
- Callers with the right names today, nothing to edit: 00855b50 00855b90 008c2c50 008c9580 008e0a10 0097c580 00907e00 00974aa0 0097bda0 0097c740. Their links start to work with this kit.
- Each row's test holds a copy of the row text: respell it with the row.
## Not in this kit (rows.tsv: HELD / LEAVE)
- 008ccc10 0096af60: sheet balverine. Its draft keeps the pointer form. Land balverine first, then do the base edit; or add it to that kit.
- 0096ff10: claimed (B_STRONG_30, sheet SUMMONERCHARGE). 008e6bb0: sheet GETDEF_CSPECIALABILITIESMULTISTRIKEDEF respells it already.
- 00925330 00925440 009254c0 00925560 009255e0 00925700 009702d0 and their callers: sheet KRAKEN_ACTIONS (anonymous-namespace classes).
- Until all are done, the pointer line in reloc_bindings.tsv stays (KEEP in tables.tsv); give it a witness that still uses it: 00925330 (today 0066a690, which is respelt here).
## Settled
- A row may leave the kit alone: the drafts do not depend on each other. If a row's bytes move, drop that row and write what differs.
- Split if 60 rows are too many: kit 1 = home, the 24 new selves, 008c7390 and the 4 callers (this makes the links); kit 2 = the other rows.
- 009621f0 and 0096af60 hold an inline copy of a constructor that also has its own strong row (00962920, 0096c010). HEAD has the same situation under the old spelling. 009621f0 is changed together with 00962920; 0096c010 changes here, so 0096af60 keeps an old-form copy until it is edited.
- 00858030: name right everywhere. Some drafts still have an unused pointer declaration of it; harmless.
## Read or inferred
- Read: PDB names, the bindings, every base call. Inferred: equal bytes (a reference and a pointer pass the same value). 008eda90 passes `*(thing ? thing : &owner)`; check that row first.
## Follow-up, not part of this kit
- 00857e40 has a wrong self `??0CCombatActionBase@@QAE@PAVCThingCreatureBase@@@Z`. Both PDBs have `??0CCombatActionBase@@IAE@J@Z` (one long, protected); nine rows bind that already. Stand-ins: `CBase_00857e40` in 17 rows, `CCreatureActionBase(long)` in 008bbb10.
- Claims: only the held rows above have one. The 60 draft rows need claim lines (0087fd20 008ce290 0066a690 have old finished A lines).

STATUS: READY TO TRY (compile the 60 drafts; 008eda90 is the one with a changed expression)
