# R35-1 evidence (DEF35, 2026-12-07): 0x0050FA40 `_Vector_base(n,a)` and 0x00D38F30 `vector<long>(n)`

## PDB name search (wt_DEF35/ghidra_out)
| file | `_Vector_base` (any) | `_Vector_val` (Dinkumware) | `??0?$vector@JV?$allocator@J@std@@@std@@QAE@I@Z` |
|---|---:|---:|---|
| egor_pdb_names.tsv (Ego_r) | 0 | 542 | absent |
| fablewin_pdb_names.tsv (FableWin) | 0 | 15985 | present once (FableWin va 03b08f90) |
| egod_carved_names.tsv (Ego_d PUB32/GDATA/LDATA) | 0 | 4 | absent (carved set excludes names already in the other two) |
| egor_publics_noproc.tsv / fablewin_publics_noproc.tsv | 0 | 0 | absent |
All three PDBs are Dinkumware builds; no STLport `_Vector_base` spelling can exist in any of them. So 0x0050FA40 has **no PDB spelling**
(for any element), and the brief's rename condition is unmet.

0x00D38F30: `??0?$vector@JV?$allocator@J@std@@@std@@QAE@I@Z` is **one PDB** (FableWin) and is the spelling the landed binder 0x00D38D20
(CQ_FireHeartScript::RunVillagerComments) already emits (reloc_bindings line, witness 00d38d20). FableWin (debug: nothing inlined) has exactly
one scalar `vector<4-byte integer>(size_type)` instance, J = long, at va 03b08f90 among script-module COMDATs (after CQ_CinemaTestScript; next to
vector<CConversation>, vector<CFireHeartPatternDef>, vector<CArenaRoundDef>); the K (unsigned long) instance sits in the engine region
(02e6baf0); no H (int) and no pointer `vector(size_type)` instance exists in FableWin at all.

## Retail references (Fable.exe .text scan, gen/callers.py; absolute dword scan of the whole file)
- 0x0050FA40: one E8 caller, 0x00D38F3E in 0x00D38F30; no absolute reference.
- 0x00D38F30: one E8 caller, 0x00D38D48 in 0x00D38D20; no absolute reference.
- The other proven vector<long> selves inline the base: 0x00512630 (call malloc 0x00BFEA0E at 0x00512658), 0x00514160 (malloc at 0x00514189),
  0x00451C3E (malloc at 0x00451C51). None calls an out-of-line `_Vector_base(n,a)`.

## Folding (ICF)
0x004CD9D0 (self `_Vector_base<unsigned long>`, one caller 0x0057FCEB) is the same 56-byte instruction sequence as 0x0050FA40 (same mnemonics,
both `call 0x00BFEA0E` malloc; only the rel32 displacement differs) and sits at its own address: retail did not fold identical
`_Vector_base(n,a)` COMDATs. With one caller and no fold, 0x0050FA40 holds exactly one instance: the one 0x00D38F30's class derives from
(STLport `class vector : public _Vector_base<_Tp,_Alloc>`), i.e. `_Vector_base<long,allocator<long> >` if 0x00D38F30 is vector<long>.
The landed 0x0050FA40 row comment ("one COMDAT shared by every 4-byte-element instantiation (ICF)") is contradicted by 0x004CD9D0.
Side finding: the current self `??0?$_Vector_base@PAXV?$allocator@PAX@std@@@std@@QAE@IABV?$allocator@PAX@1@@Z` is also bound to 0x00450E3A
(reloc_bindings, witness 0x00477428) whose own self is `_Vector_base<float>`: the void* spelling already names two addresses.

## Carrier census of `??0?$_Vector_base@JV?$allocator@J@std@@@std@@QAE@IABV?$allocator@J@1@@Z` (DEF33 SYMEQ_CENSUS, 4,251 rows; spot-recompiled at wt_DEF35 HEAD)
- 22 landed objects: one hash, 22 insns = EQ to 0x0050FA40 (DEF33 pk --addrs 0050fa40: EQ 56 v 56). Recompiled 0x00514160 at HEAD: same hash.
- 1 landed object NEQ: CThingManager_OnLevelUnload_00525d90 (recompiled at HEAD: 20 insns, other hash). Its row-local STL model's
  `allocate` has no `n != 0` test (`shl edi,2 ; push edi ; call malloc` unconditionally); not the leaf's call (the leaf inlines; retail
  0x00525D90 does not call 0x0050FA40). After a rename this copy becomes a pk NEQ pick-any copy against 0x0050FA40.
