# 0x0074A4E0 CTCCreatureGenerator::DoNavCheck (agent B13B run 2)

State: matched (RELOCATION_MATCH), 234 bytes, ret 4.
Source: r2/final.cpp (= r2/v1.cpp, copy in differ/0074a4e0.cpp). Test: r2/final_test.cpp (PASS; mutant r2/mut_test.cpp FAILs).
Hand-back: payload.json + oracle.tsv via addmatch.py; strict vland (STRICT_HEADERS, overlay hdr/) PASS, no WARN/RELOC_.
Pick-any (pk_all/one.py ROWLEN=234): 3 EQ / 0 NEQ (0x004365B0 LowerBound, 0x00410DE0 bitset::test, 0x004118C0 CThing::HasTC); old checker 3 EQ.

## What made it match
- Shape from FableWin 0x0251AD60 (/Od) with locals from FableWin.pdb module 120: pointsBeforeCheck, startPos, pTCNavigate, i, numPoints.
- The deciding fact: `long i = 0;` is declared before `long numPoints = pointsBeforeCheck;` (FableWin order). The draft
  initialised numPoints first, and that gave DIFFER(232v234) with 8 hunks (register/ordering residue). Splitting `--numPoints`
  into its own statement alone did not fix it.
- The FableWin debug-only pointsCulled bookkeeping is left out: retail has no code for it.

## Grades
b0 draft DIFFER(232v234) 8 hunks; v1 RELOCATION_MATCH. 2 fg grades + toycount 7 (off-book, run 2) = 9.

## Opt-ins / NAME_FIXES
None.
