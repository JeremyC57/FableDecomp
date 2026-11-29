# Landing nf491 b1 / b2 / b3 / c1 (Account A, 2026-11-29): 87 rows of self retypes onto the PDB signature (agree_pdb 31,336 -> 31,396)

Hand-back: `pending/2026-11-29_nf491_handback/` (NOTES, STATUS, TRIAGE, RULINGS_NEEDED). Tools: `naming_batch/agent_tools/nf491/` (sr491 with
each row's own clang flags, ref_scan491 with the template-scope fix, the spec builder splitting pointer -> reference from pointer -> const
reference).

## Rows (85 selves; 8 units carry a landed caller of the old spelling)
- **b1 (28 rows, 26 units):** pointer -> reference of the same type.
- **b2 (28 rows, 22 units):** 19 pointer -> reference (14 `CPersistTraits<T>` members) + 9 pointer -> const reference.
- **b3 (30):** const return (`CCharString` -> `const CCharString`), integer width / sign / bool, cv on parameters; 10 landed tests that link
  the row object carry the same declaration edit (`tests/`). 0x004138D0 (the /Gr row) is here.
- **c1 (1), class-type pilot:** 0x00946E10 `CAIBrain&` -> `const CWorld&` (unused parameter, forward declaration only, one PDB overload).

## Gates (NF491)
vland HEAD = new with tests passing; objgate ALL_EQ, `.drectve` equal, no COMDAT change; strict check no PASS -> HEADER_POLICY; name_gate no
worse with each self graded against its new PDB symbol; pk OK; /FORCE link PASS; xrcheck; compiled census of every old spelling NONE outside
its unit (ref_scan491); new-name census 0 conflicts. The generator holds pointer -> reference rows whose body null-tests, reassigns,
indexes or takes the address of the parameter (R489-3).

## Coordinator checks at landing
- **R491-1 header check:** 31 selves whose class has a shared header naming the method: every header declaration is already the NEW (PDB)
  signature (`evidence/header_decl_check.txt`), so no header edit is needed. The 85 old selves against every current cached object's symbol
  table (2,801): no row outside its unit names one.
- No `; target`; no reloc_bindings line keyed by an old / new self at another address; the three selves outside both main PDB sets are unit
  callers keeping their own symbol.
- land_scripted.py 28 / 28 / 30 / 1 PASS; table 7 replaces, 0 misses. self_symbols.tsv takes the 85 symbols.
- Tracker: agree_pdb 31,396, T3 19,777, T1 1,702 (+19: other landed callers still bind their own stand-ins, not the self's old spelling;
  listed in `evidence/trackdry_t1_remaining_callers.tsv` for the call-site generator).
- Census retro-check (template scopes, NF491's finding): nf485 / nf487 / nf489 deleted or replaced no template-scoped spelling.
