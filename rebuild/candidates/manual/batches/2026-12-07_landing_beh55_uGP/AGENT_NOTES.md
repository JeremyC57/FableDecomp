# Agent BEH55 (2026-12-07): the behaviour lane after BEH54 (worktree wt_BEH55)

Tools: BEH54's tools/ copied and repointed. New: revinc2.py (includer set incl. tests and Option S thin rows / tests that #include a row .cpp),
regrade2.sh (HEAD vs overlay regrade of a row list, cl watchdog), objcmp.py (section-by-section object compare: bytes + relocation names; normalises
anonymous-namespace hashes, compiler-local $L/$T labels, path literals, .sxdata indices), rgcmp.sh, pperr.sh, mkss.py (SELF_SYMBOLS / RESULTS),
land_check_evid.py (no-claim copy that can also skip a named open claim; evidence only, never the gate). No git was run; every grade, compile, hdrcheck,
pk, vtgate and land_check waited on $S/LANDING_IN_PROGRESS (one landing came and went mid-session); land_check ran with the shim stripped from PATH.
No background job is left (my census / regrade jobs, PIDs 922 / 1531 / 24374, all ended).

## Runs (land_scripted format, runs/<run>/)
| run | rows | what | table | T3_PULL | moves |
|---|---:|---|---|---|---|
| uGP | 11 | R54-2: CDiskFileWin32.h declares GetPosition out of line (body under owner-only FABLE_RETAIL_CDISKFILEWIN32_GETPOSITION_BODY); 0x0099ABD0 respelt to ?GetPosition@CDiskFileWin32@@UBEJXZ; 9 tests define the former inline body; 0x00507C30 + ISOPEN_INLINE | 1 delete (IAT stand-in) + 1 add (slot 7 self line, witness 00401630) | none | 0099abd0 rtti_identified->agree_pdb; 0143fde8 split_unknown->agree_std |
| uCZ | 2 | 0x00A3ABE0 Decompress (BEH54's port) + 0x00A3AB00 InternalDecompress onto CCompressorZlib.h (add-only FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS); census done | 3 deletes + HAND: the 7 compressor slot lines | nf320, nf321 | 4 -> agree_pdb |
| uWR | 1 | 0x0099AA90 Write onto CDiskFileWin32.h / CBBBFileException.h (respell from the made-up CDiskFileWriter) | HAND: 1 rewitness (made-up CStringFileArgument copy ctor -> witness 0099ac90) | nf283 (0x0099AA90 line) | none |

## Landing order
1. uGP (header change; R54-2). Needs RULINGS_NEEDED row 1 (three test-only rows held by T3 nf283's 0x0099A960 line and a stale next50 claim), and
   rows 2-3 (ISOPEN_INLINE on 0x00507C30; the includer-proof method).
2. uWR (its HEADERS/ is uGP's overlay, identical); pull nf283's 0x0099AA90 line, land, then apply HAND_TABLE_CHANGES.tsv (the rewitness).
3. uCZ (independent of 1-2: no shared rows or headers); pull nf320 / nf321, land, then apply HAND_TABLE_CHANGES.tsv (the 7 slot lines).
Queue lines retired: 14248 (uGP), 14247 + 14250 (uCZ), 14249 (uWR).

## Findings / recipes (for GOTCHAS)
- Removing one unused inline member body from a class can reorder VC7.1 register reloads in a TU that never references it (0x00507C30, two loads
  swapped). A header change that is "declaration only" still needs an object-level regrade of every pp-DIFF includer.
- vland's object on disk is the LAST pragma attempt: when the base compile fails parity or the test fails (LINK_FAIL), the kept object is from a
  later optimize pragma and differs from HEAD's for that reason alone. Compare base-flag compiles (clc.sh) for any row whose verdict changed.
- Object compares across two LANDVERIFY_WORK directories differ in anonymous-namespace hashes (?A0x...), path literals and .sxdata indices; normalise.
- A test that emits a class's vtable and stubs its out-of-line virtuals breaks (LINK_FAIL) when a header moves a virtual out of line; the test then
  defines it (the 004473A0 test form).
- T3 nf283's 0x0099A960 line names the landed 0x0055D070 in 0x form, so land_check holds 0055d070 (the landing def35 gotcha).
- records.py's NF564 note (0x009CBC50's vftable slot lines target stand-in selves 00401670 / 00401680 / 004016b0 / 0099abd0): uGP gives 0099abd0 its
  PDB self, one of the four.

## Headers edited
- engine/CDiskFileWin32.h (uGP; R54-2, the one ruled non-add-only edit): GetPosition declared for every includer; new owner-only body opt-in.
  hdrcheck2: default and every macro alone =same except FABLE_RETAIL_CDISKFILEWIN32=DIFF.
- engine/CCompressorZlib.h (uCZ; add-only FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS): hdrcheck2 all =same; includer proof 43 SAME.
- Both are named in my brief's header set; BRIEF_DEF48 line 18 says CDiskFileWin32.h and CCompressorZlib.h stay with the BEH lane, and no BRIEF_DEF47
  header-set line names either.

## Not attempted (context): HELD.tsv
