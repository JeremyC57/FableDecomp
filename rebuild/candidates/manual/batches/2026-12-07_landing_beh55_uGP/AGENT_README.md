# BEH55 run uGP (R54-2): CDiskFileWin32::GetPosition out of line in its header; 0x0099ABD0 respelt onto the PDB member (11 rows)

## Header (engine/CDiskFileWin32.h; not add-only, ruled R54-2)
- The retail branch declares `virtual long GetPosition() const;` for every includer (retail: slot 7 of 0x0122D06C is the out-of-line 0x0099ABD0;
  callers call it). The three older per-TU opt-ins (ANIMATION_EVENTS_LOAD_PASS29 / TGA_DISK_POSITION_PASS29 / CGAMEPLAYERINTERFACE_CTOR) gave that
  same declaration and are now no-ops (kept, so no row changes for them).
- The body is an out-of-class definition after the class, under `FABLE_RETAIL_CDISKFILEWIN32_GETPOSITION_BODY`, which only the owner row 0x0099ABD0
  defines (with the kernel32 SetFilePointer dllimport declaration inside the same #ifdef). The owner graded identically in this form and in BEH54's
  body-in-.cpp form (objcmp: 1 COMDAT, identical).
- hdrcheck2 (`logs/hdrcheck2.txt`): CHANGED; default and every macro alone `=same`, except `FABLE_RETAIL_CDISKFILEWIN32=DIFF` (the ruled change).

## Includer proof (`evidence/includer_regrade.tsv`)
- Includer set (revinc2.py: rebuild/include transitive + Option S thin rows / tests that #include a row .cpp): 2,478 files. clang -E -P with vs
  without the overlay: 2,371 SAME (all preprocess cleanly; identical input = identical object), 107 DIFF = 96 addresses.
- The 96 were regraded at HEAD and with the overlay (same HEAD sources, vland --recheck-landed). 86 same verdict; 95 of 96 row objects identical to
  HEAD section by section (bytes + relocations; compiler-local label numbers, anonymous-namespace hashes, path literals and .sxdata indices
  normalised), 27 of them minus only `?GetPosition@CDiskFileWin32@@UBEJXZ` (`evidence/inline_copy_gone.tsv`: every one of BEH54's 25 definers, plus 2).
- 9 tests no longer linked (they emit the CDiskFileWin32 vtable and stub its out-of-line virtuals, but relied on the inline GetPosition): each test
  now defines `long CDiskFileWin32::GetPosition() const { return Position; }` (the former inline body; test behaviour unchanged). Sources unchanged.
  Rows: 00401630 00415c30 004184bd 004a1840 0055d070 00642aa0 0099a960 009a3460 009f57a0.
- 0x00507C30 (CWorldMap::LoadFromFile, emits no vtable) DIFFERed: VC7.1 swaps two loop-exit reloads (+0x1765 ebp / edi) once the GetPosition body
  leaves the class. It now also defines the existing `FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE` (retail's class shape: IsOpen is defined in the
  class per Ego_r / FableWin, slot 10 = COMDAT 0x00401680); its object is then identical to HEAD's (235 sections). It is the only source edit besides
  the owner.
- Row-local models (`evidence/census_outside_includers_*`): the 155 landed rows that name CDiskFileWin32 outside the regraded 96 (incl.
  0x00B2C8E0 and every pp-SAME includer naming the class), compiled at HEAD and scanned: no object defines `?GetPosition@CDiskFileWin32@@UBEJXZ`
  (12 reference it from out-of-line-macro vtables: 004473a0 004fbde0 00501450 0055cfb0 006f92a0 006fa4e0 009b08c0 009bd460 009e5c90 009f4590
  009f5bd0 00a60fb0); only 0x0099ABD0 defines / names `@GetPosition_0099abd0@4` and the IAT global. No other header defines the class
  (build_number_compiled.h's model has no includer).
- In-run objects vs HEAD: all 10 re-landed rows identical (5 minus the inline copy).

## Gates
- Grade, strict headers + strict leaf: 11 of 11 RELOCATION_MATCH + PASS (`logs`, work log vland_new.log).
- pk_all (`PK_post.tsv`): NEQ counts and lists identical to HEAD's objects for every row (the 1-copy `??1CAFile@@UAE@XZ` NEQs etc. are HEAD's).
- vtgate2 (VTG_EXTRA = SELF_SYMBOLS.tsv): run rows GATE2 OK. On all 27 former inline-copy emitters (`evidence/vtgate2_emitters_head_vs_new.txt`):
  HEAD reads 27 slot-7 BADs at 0099abd0; new reads none; every other BAD (??_G NEQ copies, CMemoryFile / CDataInputStream) is identical at HEAD.
  R54-1's slot-7 BAD clears. The same on the 12 out-of-line referencers above (`evidence/vtgate2_outofline_referencers_head_vs_new.txt`,
  incl. 006fa4e0 and the uMO rows): 12 slot-7 BADs at HEAD, none new, the rest identical. 39 slot-7 BADs clear in all.
- Retail callers of 0x0099ABD0 (`evidence/callers_scan.tsv`): no E8/E9 site; one data pointer, the vftable slot 0x0122D088.
- Link (`logs/linkt.txt`): the owner + the 27 former emitters, VC7.1 link: 0 LNK2005.
- Witness (witsim, shadow with the run landed): 63 of 63 table lines reproduced, incl. the new slot line from 00401630; 0 of 11 rows miss a pair.
- Tracker (EXPECTED_MOVES.tsv): 0099abd0 rtti_identified -> agree_pdb; 0143fde8 split_unknown -> agree_std (the IAT stand-in retires).

## Table (TABLE_CHANGES.tsv)
- delete the made-up `_CDiskFileWin32_SetFilePointerIAT_0099abd0` (0143fde8): only the owner row and its test name it; the row now calls
  `__imp__SetFilePointer@16` (bound 0143fde8, witness 0099a560).
- add `?GetPosition@CDiskFileWin32@@UBEJXZ` -> 0099abd0, witness 00401630 (an in-run vtable emitter; the owner defines, it does not reference).
- SELF_SYMBOLS: 0099abd0 respelt; the other 10 keep their HEAD selves.

## land_check pre
- Stock pre stops at holds: no `BEH55` claim line (expected), and three holds on test-only rows: T3 nf283 names 0x0099A960 (and 0x0055D070 in its
  column 3) for its CDiskFileWin32 port, and a 2026-12-03 `claimed` next50 line names 0x009A3460. This run does not port them (test-only change), so
  no T3 line is retired; RULINGS_NEEDED asks to land them past those holds. The no-claim copy shows the remaining stages.
