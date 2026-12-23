Patch: a reviewed copy that does the same as its home may pass the builder and gate step 5
==========================================================================================
Diff      harmless_copy.patch   (against FullDecomp 47bd3e45f9; apply with: git apply harmless_copy.patch)
Rule      lane_tools/coordinator/kit/harmless_copy.py        new; check() is the only place with the conditions
Callers   lane_tools/coordinator/kit/land_check.sh           step 5, function harmless()
          lane_tools/naming_batch/respell_batch.py           option --harmless DIR
Tests     lane_tools/coordinator/kit/test_harmless_copy.py   (--mutants; HARMLESS_REAL=list for real objects)

What a kit brings
  DIFFCOPY_REF.tsv   home, row, symbol, reason
  DIFFCOPY_OK.txt    one line per pair in the fixed form (head of harmless_copy.py), with the hash that `harmless_copy.py hash SYMBOL OBJ` prints
  README.md          Cures tried for 0x<ROW> 0x<HOME>: ...
  Builder: respell_batch.py build ... --harmless DIR reads the three files, checks, copies them into the kit and prints the number. The gate reads them from the kit.

Conditions and where they are measured
  a) one REF line and one proof line for the same home, row and symbol; runs > 0; blocks n/n in home and copy; each mistake not found has its own place inside the
     copy and a reason. Anything else is refused.
  b) the row's own function: bytes compared here with Fable.exe, address fields left out, targets from pk_all's leaf line. (pk_all's `source_a=yes` alone is not
     enough: it says that the length fits. 00ae3c30 with an extern template has 2310 bytes as retail and other registers; it reads source_a=yes.)
     vtgate2 must end in GATE2 OK when the object stores a class table.
  c) the copy is pick-any, and the home stands earlier in rebuild/oracles/link_order.txt. Thin rows go through order_link.owner(), the order through order_link.wrong()
     and solve(). Home later: stop, with the line for link_order_first.tsv, or with the ring when no order exists. Row in neither: stop. File missing: stop.
     owner() gets the text of a row only when the file is nothing but the one #include. A row with code of its own has its own object; if it has no line, its place
     is not known, so it stops. Today no row on FullDecomp is of that kind.
  d) sha1 over the copy, the names in its address fields and everything it reaches in the object (helpers, texts, unwind data). File-private numbers ($SG1, $L1) and
     the hash of an anonymous namespace are left out, because they follow the compile path.
  e) refused: a strong copy or home; a copy that pk_all does not read as NEQ at this one address (undecided, no address, two addresses); a home that is no catalog
     row or whose object does not give the name retail's bytes; a copy nothing refers to (PK_DEBT's case); no "Cures tried" line.
  f) the gate prints `harmless copies accepted: N (HARMLESS_used.txt); refused: M (HARMLESS_refused.txt)`, the builder `harmless copies accepted: N` with the list.
  A copy that HEAD's object also has and whose bytes change comes to the same check in the gate (debt_changed.py). The builder has never stopped for such a copy;
  with --harmless it checks the ones that DIFFCOPY_REF.tsv names.
  Without DIFFCOPY_REF.tsv in the kit and without --harmless nothing changes, apart from the one new count line.

What the tools cannot check (the reviewer has to)
  1. Whether the numbers and reasons in DIFFCOPY_OK.txt are true. The emulator is not part of the gate; run for_a/emu_valid.py again on the pair. The hash only
     ties the proof to the bytes.
  2. Whether the copy could have been declared instead. The tools see that the README names what was tried, not that it is enough. This half of e) is therefore
     weaker than you asked for; a trial compile for every possible declaration is not something the gate can do.

Third way in which the gate counts copies: reported, not added
  Step 5 also stops for a no-home copy that the row's function reaches. When it is reached only through a harmless copy, it still stops. This happens in HL_2:
  row 00ae3c30, ??$__uninitialized_fill_n@PAVC3DTriangle2@@IV1@@std@@YI..., 48 bytes, called only by the two accepted copies. So HL_2 does NOT pass step 5 with
  this patch alone (out/step5_b_HL_2.txt); HL_1 does not have the case.
  Step 5 has the rule for it already, for PK_DEBT copies (EXTRA_RULES 2026-12-18): pk_all runs again with those copies as --reach-stop, and a copy that is then
  unreached clears by an emitter: booking that comdat_cmp finds IDENTICAL. Measured: with the two accepted copies as --reach-stop it reads unreached, and it is
  IDENTICAL to the one in landed 0x00AC2A80. The change would be to add the symbols of HARMLESS_used.txt to debtstop_<row>.txt, plus the booking
  emitter:00ac2a80 in HL_2. Its bytes are already in the hash of condition d) and ran in the emulator. A has to decide.

Existing tests: run before and after the patch in a copy of the tree made of links. Four of the existing test files fail there in the same way without the patch
  (test_anon_name, test_identity_lines, test_per_file_name, test_rowdata: the first three read HEAD through git and the copy has no .git; the last needs two arguments).
  test_namers read NAMERS_DIFFER before and NAMERS_SAME after: it scans the source tree twice, and kits were landing there at that time (probable cause; a repeat is running).
  It uses none of the patched files

Not tested: a whole gate run and a whole builder run on a kit (this lane may not run them). Step 5 was cut out of land_check.sh and run on real objects
  (out/step5_*.txt); the builder's new lines were cut out of respell_batch.py and run on given readings (class Callers).

Test output
-----------
test_harmless_copy.py with real objects (out/test_real.txt)
............................................................................  HL_1 005bb346 in 0070b240                      accepted
  HL_1 0070aa50 in 0070b240                      accepted
  HL_1 005bb346 in 0070aaf0                      accepted
  HL_2 00a71550 in 00ae3c30                      accepted
  HL_2 00a96f00 in 00ae3c30                      accepted
  HEAD's object of 00ae3c30 (292-byte copy)      d) the copy is not the reviewed one: sha1 8e04dab34b6bc7c679be655208c89a6091ed1c24, the proof has ec8335b42dbf2dddf16ca16e803e2af464adeca6
  00ae3c30, declared 00a71550 (2310 v 2310)      b) the row's own function does not match in this object
  0070b240, vector copy declared (60 bytes)      a) a place without effect lies outside the copy
  0070aaf0, vector copy declared (56 v 135)      c) the copy: 0 definitions of the symbol
  home object of another row                     e) the home: 0 definitions of the symbol
  copy in 0070b240 as its own home               e) the home row's object does not define the name with retail's bytes
  00a39a00 (HL_3, no files)                      a) DIFFCOPY_REF.tsv has 0 lines for this home, row and symbol, not 1
.  known pair, wrong way round: home 0x00402510 stands on line 33481 of link_order.txt, behind the copy in 0x009A3460 on line 33480: the linker would keep the copy. No order can be made (coordinator/order_link.py): ring, no order exists: 00402510 -> 009a3460 -
  known ring: home 0x00B48BE0 stands on line 41260 of link_order.txt, behind the copy in 0x00B496B0 on line 41259: the linker would keep the copy. No order can be made (coordinator/order_link.py): the pair is in link_order_rings.tsv. The copy has to be cured
  the last row as home: home 0x0122AEB0 stands on line 55280 of link_order.txt, behind the copy in 0x0070B240 on line 18269: the linker would keep the copy. An order exists: add this line to rebuild/oracles/link_order_first.tsv (nobody edits link_order.txt; th
  thin row as the row: 0x00401630: home first
.
----------------------------------------------------------------------
Ran 78 tests in 27.237s

OK

test_harmless_copy.py --mutants
mutants 59, noticed 59

Existing tests of naming_batch, coordinator/kit and order_link in a copy of the tree, last line of each: before | after
test_anon_name.py FAILED (errors=4)| FAILED (errors=4)
test_decl_route.py OK| OK
test_definer_units.py OK| OK
test_flags_none.py test_flags_none: OK| test_flags_none: OK
test_funclet_comments.py test_funclet_comments: OK| test_funclet_comments: OK
test_identity_lines.py FAILED (errors=2)| FAILED (errors=2)
test_kit_side_files.py OK| OK
test_kit_sources.py OK| OK
test_leaf_named.py OK| OK
test_leafeq_cap_lmap.py OK| OK
test_leafeq_eh.py OK| OK
test_leafless.py PASS (8 checks)| PASS (8 checks)
test_lmap_goto.py OK| OK
test_model_flag.py OK| OK
test_number_symbol.py OK| OK
test_owner_move.py OK| OK
test_per_file_name.py FAILED (errors=2)| FAILED (errors=2)
test_pk_debt_flag.py OK| OK
test_retired_copy.py OK| OK
test_static_self.py OK| OK
test_unwind_self.py OK| OK
test_order_link.py OK| OK
test_lnk_chain.py OK| OK
test_namers.py NAMERS_DIFFER| NAMERS_SAME
test_obj_homes.py OK| OK
test_rowdata.py ValueError: not enough values to unpack (expected 2, got 0)| ValueError: not enough values to unpack (expected 2, got 0)
test_strongdef_chain.py OK| OK

out/step5_a_HL_1.txt
[step 5]
0070b240 no-home debt copy changed: ??0CEngineTextureDecal@@QAE@ABV0@@Z
0070b240 no-home pick-any copies gained 21: booked and graded EQ 0, listed (unbooked, unreached) 21, stopping 0 (static / strong copies with no address, not graded: 0)
pk_all EQ 2 NOADDR 21 NEQ 3 (gained, NEQ_AMBIG included, of them debt copies changed: 0; owners' NEQ copies their HEAD objects also have, unchanged: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
no-home pick-any copies gained: 0 stopping, 21 listed (unbooked, unreached; NOHOME_gained.txt)
[step stop]
CHAIN_STOP pk NEQ 3; no-home pick-any copies gained that stop: 0

out/step5_a_HL_2.txt
[step 5]
00ae3c30 debt copy changed: ?_M_fill_insert@?$vector@VC3DTriangle2@@V?$allocator@VC3DTriangle2@@@std@@@std@@QAEXPAVC3DTriangle2@@IABV3@@Z (comdat_cmp DIFFERENT from HEAD's own copy, debtcmp)
00ae3c30 debt copy changed: ?_M_insert_overflow@?$vector@VC3DTriangle2@@V?$allocator@VC3DTriangle2@@@std@@@std@@IAEXPAVC3DTriangle2@@ABV3@ABU__false_type@2@I_N@Z (comdat_cmp DIFFERENT from HEAD's own copy, debtcmp)
00ae3c30 no-home debt copy changed: ??$uninitialized_fill_n@PAVC3DTriangle2@@IV1@@std@@YAPAVC3DTriangle2@@PAV1@IABV1@@Z
00ae3c30 no-home pick-any copies gained 2: booked and graded EQ 0, listed (unbooked, unreached) 1, stopping 1 (static / strong copies with no address, not graded: 0)
pk_all EQ 15 NOADDR 93 NEQ 2 (gained, NEQ_AMBIG included, of them debt copies changed: 2; owners' NEQ copies their HEAD objects also have, unchanged: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
no-home pick-any copies gained: 1 stopping, 1 listed (unbooked, unreached; NOHOME_gained.txt)
00ae3c30	??$__uninitialized_fill_n@PAVC3DTriangle2@@IV1@@std@@YIPAVC3DTriangle2@@PAV1@IABV1@ABU__false_type@0@@Z	STOP unbooked and reached by the leaf (its retail address is the leaf's call or slot: book it or bind it)
[step stop]
CHAIN_STOP pk NEQ 2; no-home pick-any copies gained that stop: 1

out/step5_b_HL_1.txt
[step 5]
0070b240 harmless copy (EXTRA_RULES 2026-12-23): ??0?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAE@ABV01@@Z @ 005bb346
0070b240 harmless copy (EXTRA_RULES 2026-12-23): ??$__uninitialized_copy@PAVCEngineTextureDecal@@PAV1@@std@@YIPAVCEngineTextureDecal@@PAV1@00ABU__false_type@0@@Z @ 0070aa50
0070b240 no-home debt copy changed: ??0CEngineTextureDecal@@QAE@ABV0@@Z
0070b240 no-home pick-any copies gained 21: booked and graded EQ 0, listed (unbooked, unreached) 21, stopping 0 (static / strong copies with no address, not graded: 0)
pk_all EQ 2 NOADDR 21 NEQ 1 (gained, NEQ_AMBIG included, of them debt copies changed: 0; owners' NEQ copies their HEAD objects also have, unchanged: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
harmless copies accepted: 2 (HARMLESS_used.txt); refused: 0 (HARMLESS_refused.txt)
no-home pick-any copies gained: 0 stopping, 21 listed (unbooked, unreached; NOHOME_gained.txt)
[step stop]
CHAIN_STOP pk NEQ 1; no-home pick-any copies gained that stop: 0

out/step5_b_HL_2.txt
[step 5]
00ae3c30 debt copy changed: ?_M_fill_insert@?$vector@VC3DTriangle2@@V?$allocator@VC3DTriangle2@@@std@@@std@@QAEXPAVC3DTriangle2@@IABV3@@Z (comdat_cmp DIFFERENT from HEAD's own copy, debtcmp)
00ae3c30 debt copy changed: ?_M_insert_overflow@?$vector@VC3DTriangle2@@V?$allocator@VC3DTriangle2@@@std@@@std@@IAEXPAVC3DTriangle2@@ABV3@ABU__false_type@2@I_N@Z (comdat_cmp DIFFERENT from HEAD's own copy, debtcmp)
00ae3c30 harmless copy (EXTRA_RULES 2026-12-23): ?_M_fill_insert@?$vector@VC3DTriangle2@@V?$allocator@VC3DTriangle2@@@std@@@std@@QAEXPAVC3DTriangle2@@IABV3@@Z @ 00a96f00
00ae3c30 harmless copy (EXTRA_RULES 2026-12-23): ?_M_insert_overflow@?$vector@VC3DTriangle2@@V?$allocator@VC3DTriangle2@@@std@@@std@@IAEXPAVC3DTriangle2@@ABV3@ABU__false_type@2@I_N@Z @ 00a71550
00ae3c30 no-home debt copy changed: ??$uninitialized_fill_n@PAVC3DTriangle2@@IV1@@std@@YAPAVC3DTriangle2@@PAV1@IABV1@@Z
00ae3c30 no-home pick-any copies gained 2: booked and graded EQ 0, listed (unbooked, unreached) 1, stopping 1 (static / strong copies with no address, not graded: 0)
pk_all EQ 15 NOADDR 93 NEQ 0 (gained, NEQ_AMBIG included, of them debt copies changed: 2; owners' NEQ copies their HEAD objects also have, unchanged: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
harmless copies accepted: 2 (HARMLESS_used.txt); refused: 0 (HARMLESS_refused.txt)
no-home pick-any copies gained: 1 stopping, 1 listed (unbooked, unreached; NOHOME_gained.txt)
00ae3c30	??$__uninitialized_fill_n@PAVC3DTriangle2@@IV1@@std@@YIPAVC3DTriangle2@@PAV1@IABV1@ABU__false_type@0@@Z	STOP unbooked and reached by the leaf (its retail address is the leaf's call or slot: book it or bind it)
[step stop]
CHAIN_STOP pk NEQ 0; no-home pick-any copies gained that stop: 1

