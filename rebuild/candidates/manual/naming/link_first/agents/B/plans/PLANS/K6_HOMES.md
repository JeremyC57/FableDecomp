# K6_HOMES THREE PICK-ANY HOMES (00431020 00403c60 00414e30): READY, 3 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD, before or together with K6_WMAP, K6_CLAN (B_LEFTOVER_1) and K6_WAD. Closes nothing itself; it takes away the LNK2005 stop of those kits.

The three homes hold an inline or template function as a strong definition (local class or non-inline specialization). Every other landed object that uses the shared header body holds it as a pick-any copy, and strong plus pick-any is LNK2005. Each home now compiles the shared header body and writes it out as pick-any. All three keep their names, their bytes and their tests; the local models are gone. No header changes: the opt-ins used are landed ones.

- 00431020 `CPersistContext::Transfer<unsigned long>`: engine/CPersistContext.h, FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY, explicit instantiation. No emit helper is needed for a template.
- 00403c60 `std::__char_traits_base<unsigned short, unsigned short>::compare`: stlport/fable_string.h, FABLE_RETAIL_STLP_CHAR_TRAITS_COMPARE_INLINE, explicit instantiation of the one member. No emit helper.
- **00414e30** `CStringParser::CStringParser(const char*, ...)`: **found by the new check, not on the coordinator's list; it needs the same release from account A.** engine/CStringParser.h, FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30, with an emit helper in an anonymous namespace. K6_WAD's 00502170 newly emits a copy of it. Six landed objects do so at HEAD already.

Names: 00414e30 stands in Ego_r.pdb and FableWin.pdb in this spelling. 00403c60 is the STLport 4.6.2 member (char_traits.h); no PDB name set has it. 00431020 keeps its line in descriptive_names.tsv (the PDBs have Transfer<unsigned long> only with the name argument).

Closes by OPEN.tsv:  (0).

## Rows (3)

- 00403c60 `<plans>/src_K6_HOMES/00403c60.cpp`: MATCH; test PASS (text unchanged); self stays
  - the "Matching" lines describe the local loop text; a Text line names the header body.
- 00414e30 `<plans>/src_K6_HOMES/00414e30.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - the Layout paragraph about the local class (the header has the 0x28-byte layout today) and the local classes are gone. The object's copies of `??_GCStringParser` and `??1CStringParser` equal their homes 004047d0 and 004047a0 now; at HEAD the first one differed.
- 00431020 `<plans>/src_K6_HOMES/00431020.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - the comment lines that describe the local model stay as far as they speak of the retail function.

Lines table: `<plans>/K6_HOMES_lines.tsv` (3 self, 3 source, 3 test, 3 kind).

## Names that stay open after this kit

None.

## Every landed copy of the three names (all definers in the newest object of each landed row)

| home | object | against the home | used in its object |
|---|---|---|---|
| 00403c60 (75 bytes) | 004091c0 0047a9f0 00491ad2 00567240 | equal | - |
| 00414e30 (88 bytes) | 00501d30 0088b0c0 009ade90 009af1e0 009e5ad0 00a38e50 | equal | - |
| 00431020 (65 bytes) | 00520670 00521620 00524ec0 | differs, 65 bytes, the same in all three | no |
| 00431020 | 00675e20 | differs, 68 bytes | no |

New copies in waiting kits: 004fde80 and 005079c0 (K6_WMAP) hold the 65-byte copy of 00520670, byte for byte, unused; 00563920 and 00567240 (K6_CLAN) equal the home; 00502170 and 00501d30 (K6_WAD) equal the home.

**The four differing copies are the same source text in the speed setting (the home is size code). No reference in any of the four objects, so nothing has to be cured; the copies are in their objects at HEAD.** Proved nevertheless, not taken from RS4: emu_valid.py, `--mem persist:4`, 53 runs each, same behaviour, all blocks run (home 5 of 5, copy 5 of 5). Control: 10 of 12 mistakes found for the 65-byte form, 11 of 12 for the 68-byte form. The ones not found, read by hand: `lea ecx, [esp+x]` is the address of the traits object, which the callee 0040f8a0 overwrites in ecx before any use (its first instruction loads ecx from the stack); `mov eax, [esp+8]` in the 65-byte form is the value pointer: `push esi` and the return address stand below it, so esp+8 is the first argument, as in the home's [ebp+8].

Lines for DIFFCOPY_REF.tsv (home, row, symbol, reason): 00431020 with 00520670, 00521620, 00524ec0, 00675e20; symbol `??$Transfer@K@CPersistContext@@QAEXAAK@Z`; reason "same behaviour as the home: every block ran, 53 runs, blocks 5/5 5/5; not used in its object; in its object at HEAD under this name, unchanged by the kit".

Lines for DIFFCOPY_OK.txt:

- home 0x00431020 ??$Transfer@K@CPersistContext@@QAEXAAK@Z: 0x00520670, not used in its object; every block ran, 53 runs, blocks 5/5 5/5
- the same for 0x00521620, 0x00524EC0 and 0x00675E20

## Order in link_order.txt

order_link.py with every pair of the table and the new copies on the command line: 0 in the wrong order, nothing missing. The homes stand at lines 39 (00403c60), 408 (00414e30) and 1137 (00431020), all copies after line 365, 8260 and 8234. To be entered in link_order_first.tsv, the differing ones only: 00431020 before 00520670, 00521620, 00524ec0, 00675e20, and with K6_WMAP 004fde80 and 005079c0. The line 004047d0 / 00414e30 / `??_GCStringParser@@UAEPAXI@Z` can go (the copy is equal now).

## Consequence for the waiting kits

K6_WMAP and K6_CLAN need no change. K6_WAD needs 00414e30 of this kit. No plan B without the copies was worked out: the copies come from the shared bodies the rows use.

## Checks

- lmpre: 0 new models, OK. selpick: 0 STOP, 4 LOOK (the four copies above). vtpre: OK. split.py: no name that is right today becomes split.
- Newly emitted copies with a home outside the kit (nk): 00414e30 emits `??1CStringParser` 004047a0, `list` and `_List_base` constructors 004046f0 and 00404690 of the comment list, all homes pick-any, all copies equal to retail.
- The test texts are unchanged.
