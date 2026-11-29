# Records landing (2026-11-29): 120 best-guess names registered, no row edits

NF498's triage (`pending/2026-11-29_nf498_handback/UNVERIFIED_TRIAGE.tsv`) sized two buckets of agree_unverified names that are
registered best guesses under rulings already in force, but no one had applied them:
- **sdk_exact, 74:** the spelling is an exact GameCODA SDK symbol (CODAApi.lib). One source, so `one-source:gamecoda-sdk` (R498-6).
- **pdb_wchar, 46:** the PDB name in VC7.1's default wchar_t `G` mangling. Basis `best-evidence:pdb-name-wchar-mangling` (R495-W).

Check: before writing a line, each address still read agree_unverified at HEAD, with exactly that one spelling. One more pdb_wchar
address was already registered. `APPLIED.tsv` lists the 120 (address, bucket, spelling, evidence).

**Not applied: 0x0122ED70 `__real@0000000000000000`.** NF498 put it in sdk_exact, but it is a compiler constant name: its spelling
follows from its value, so no SDK registry line belongs to it. It needs a toolchain-constant rule, recorded as a follow-up.

**Tracker** against the same tree without the lines: exactly the 120 move agree_unverified -> agree_descriptive, and nothing else moves.
