# Rule 3 scale verification (2026-12-20, at ee6c74d765, after all 19 pilot homes landed)
- homes.tsv: the 17 rule 3 pilot homes (homes 5 and 6 are explicit instantiations, not rule 3) with their object and census grade. The thin
  home 0x00658301 is checked in its parent's object 0x0065EF94.
- Definers: orphan-cache definitions (definers.txt, 63) plus every landed row that names both the home's class and member (text_cands.txt, 269;
  textmap.tsv). check_cacheonly.out is the first, cache-only run: it missed 0x0056A930 (copy of 0x0056A860), which is why the text pass was added.
- check.out: all 17 homes define their own symbol; 51 copies in all, every one comdat_cmp IDENTICAL to its home (0 mismatches).
- Link of all 271 objects without /FORCE:MULTIPLE: 0 LNK2005 on any home symbol. The 18 LNK2005 lines it shows (preexisting_lnk2005.txt) are
  older collisions unrelated to the pilot (MakeOne x5, Compare_00411570 x7, a few ctors), handed to the collision lane; the link reached LNK1169.
- Scaffolding helpers: with /OPT:REF (the release-link default) the anonymous-namespace address-of helper is removed and the home kept
  (0x0048DA30 test, home forced by /INCLUDE); only /OPT:NOREF keeps it. The helpers stay in objects and do not reach a linked image.
- Shapes, read from the row sources: inline + address-of helper in the row (10 homes); body in a guarded header opt-in + helper (4 homes:
  0x00814BE0, 0x004349E0, 0x006F90B0, 0x006F90C0); in-class / registration-unit body with no helper (2 homes: 0x004AB000, 0x004AA8B0); Option S
  thin (1 home: 0x00658301).
- Tracker move check: tracker_delta_a1bfaed539_ee6c74d765.tsv (114) against kits_expected.tsv (115 from 32 kits): equal net of 0x004E89C5.
