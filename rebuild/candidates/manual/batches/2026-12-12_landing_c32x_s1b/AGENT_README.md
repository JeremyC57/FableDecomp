# C32X run s1b: four Codex pass 32 rows with C32X test ports (ready to land)

New rows. Graded on wt ac5b110d97 (S1A landed), tracker baseline rebuilt on it. Every test is a C32X port in the repo contract: it
defines FABLE_TEST_LINK_SUBJECT, declares the row's functions through the shared headers, links the row object, and has no linker alias
pragma. Out-of-line callees are recording fixtures under their retail names. 0x004A1CB0 is in s1c (held) and 0x00A12D20 in s1d (held).

| Row | Leaf | Test |
|---|---|---|
| 0x00935580 | `?IsRunnable@CAIStateGroup_MinionFaceHero@@UAE_NXZ` | C32X port: 17920 runs, 504 facing evaluations (180 accepted, band of plus or minus 0.02 around dot 0.4), 167049 checks |
| 0x006CDDF0 | `?IsMovementBlockedAt@CGroundNavigatorExternalInterface@@UBE_NABVC3DVector@@0AA_N1@Z` | C32X port: 10240 cases (5056 blocked, 216 stopped), 148060 checks; the line-distance fixture records the row's own (fast-normalised) line end |
| 0x007F7EF0 | `??$__find_if@PAPAVCThing@@V?$unary_negate@VCIsTriggerActivated@@@std@@@std@@YIPAPAVCThing@@PAPAV1@0V?$unary_negate@VCIsTriggerActivated@@@0@ABUrandom_access_iterator_tag@0@@Z` | C32X port: __find_if, find_if and unary_negate::operator() called in the row object; 15360 checks |
| 0x009478A0 | `?IsRunnable@CAIStateGroup_StayNearFoodHall@@UAE_NXZ` | C32X port (Codex's test only included a missing fixture.h): 384 runs, 4044 checks |

## Landing order
Any time, alone (no in-place part). TABLE_CHANGES: 8 adds, tabsim 0 misses on HEAD (also with s1d and s1c after it).

## Gates (evidence/GATES.txt)
- 00935580	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb egor,fablewin	pk [4 EQ  24 NOADDR  1leaf]	link [definers=4 no_object=0 own_dups=0]	vt []	self --->agree_pdb	warns STANDIN_LEAF	test links-row
- 006cddf0	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb egor,fablewin	pk [5 EQ  45 NOADDR  1leaf]	link [definers=5 no_object=0 own_dups=0]	vt []	self --->agree_pdb	warns STANDIN_LEAF	test links-row
- 007f7ef0	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb -	pk [4 EQ  21 NOADDR  1leaf]	link [definers=4 no_object=0 own_dups=0]	vt []	self unchanged	warns STANDIN_LEAF	test links-row
- 009478a0	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb egor,fablewin	pk [6 EQ  21 NOADDR  1leaf]	link [definers=5 no_object=0 own_dups=0]	vt [GATE2 OK]	self --->agree_pdb	warns RELOC_NAME,STANDIN_LEAF	test links-row
- tracker: 3 moves, 0 new splits; link: 0 duplicates, every definer compiled

## Tracker (evidence/TRACKER_SIM.tsv)
Three moves, all `- -> agree_pdb` (00935580, 006cddf0, 009478a0), listed in EXPECTED_MOVES. 007f7ef0 is already `agree_std` at HEAD,
under the same spelling (referenced by landed 0x007F7870), and stays so. Its leaf is an STLport instance with no PDB entry, which is
objcheck9's `bad 1 of 4` (`leaf:` with no PDB set). It is the spelling HEAD already uses.

## Grader warns
- STANDIN_LEAF (all four rows): the manifest label is not the leaf yet (`Class::?mangled`, or the Dinkumware `_Find_if<...>` for
  007f7ef0). MANIFEST_RELABEL.tsv sets the four labels.
- RELOC_NAME on 009478a0: 0x00947810 is labelled in demangled form; the symbol is the PDB spelling S1A k1 gave it. No name fix.

## Finding: 0x007F80A0 is find_if
The 18-byte manifest gap after the row (manifest-gaps.tsv, host 007f7ef0) is `find_if<CThing**, unary_negate<CIsTriggerActivated>>`.
The row object emits it as a pick-any COMDAT with the same instructions (lea / push / mov / push / call __find_if / ret 4), and the
retail call goes to 0x007F7EF0. It is not added as a start here: there is no row for it, and a new start would move the tracker
outside this sim.

## Post pk (evidence/POSTPK_S1B_S1C_S1D.txt)
The file covers s1b, s1c and s1d in one replay. Its one FAIL line is s1d's 0x00A12D20, not an s1b row. work/postpk.py replays land_check post's stage_pk (R524-1 / NF532-4 / RN564-2 / reach-only) on the plain objects. All four rows are
OK. fx/gained.py: 0 holds on every pk. Only NOADDR pick-any notes, as every new row has. DEBT: none (no model-only test).

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
