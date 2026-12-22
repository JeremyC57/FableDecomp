# LHNETWORKLIB

## Names
- char_traits is `class` (V) in retail: settled, BUILD_NOTES line 39. So 0083ebd0 toLowerCase and 00841790 basic_string::find are right except for U -> V, and 00777db0 reserve / 00777f80 push_back are the V members too.
- 0083ebd0: Ego_r 0084e430, FableWin 029e5c30. 00777db0, 00777f80, 00841790: STLport 4.6 members, bodies read; the callers bind the V names.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 00777db0: PART 1. New self, explicit instantiation from the shared header with the new guarded reserve body
- 00777f80: PART 1. New self, explicit instantiation; the only binder of the old reserve spelling outside this list
- 00840740: PART 1: only the define FABLE_RETAIL_STLP_STRING_RESERVE_RETAIL (recipes/00840740_partB.cpp). PART 2: also _LHSTRINGFUNCTIONS_PICKANY (this recipe)
- 0083ebd0: PART 2. New self, strong -> pick-any: shared header body + address-of helper
- 0083ee10: PART 2. Self unchanged, strong -> pick-any in the same way
- 0083ecf0: PART 2. Both helper functions declared only: its two strong copies go (B4 graded this text RELOCATION_MATCH)
- 0083f650: PART 2. Self unchanged, strong -> pick-any (inline + address-of helper), and the header opt-in for its two helper bodies
- 0083f420: PART 2. GetHeader stand-in removed (nothing in the unit calls it), find(s, pos) declared only, reserve body added, the two helpers inline + noinline, noinline on substr dropped
- 0083fce0: PART 2. Reserve body added, noinline on substr dropped, the three helpers inline + noinline
- 00840b60: PART 2. Reserve body added, the three helpers inline + noinline
- 00841790: PART 3. New self, explicit instantiation from the shared header

## Header edits (from SR14/recipes/headers.patch; take only these files)
- stlport/fable_string_bodies.h: opt-in FABLE_RETAIL_STLP_STRING_RESERVE_RETAIL (add-only, part 1)
- engine/LHStringFunctions_bodies.h: opt-in FABLE_RETAIL_LHSTRINGFUNCTIONS_PICKANY (default unchanged, part 2)

## Settled, do not decide again
- 008405f0, 00840740 and 00840b60 are listed as link breaking only because landed 0055fb80 binds them as SendRequest, ReceiveResponseHeaders and ParseResponseLine. Sheet SCOREBOARD turns 0055fb80 into a thin row of 00560d00, whose text already uses the three right names. Nothing to do here; those three lines WAIT for SCOREBOARD.
- PART 1. The shared reserve tests capacity() and gives 123 bytes; retail has 140. The row-local text in 0083ecf0 and 007748e0 gives exactly 140 (read from their objects); the guarded header body is that text. 007748e0 keeps its own U model.
- PART 2, why toLowerCase copies differ (307 v 281): reserve is only declared in those units. 0083ecf0 is the same row-local model plus the reserve body, and its copies of 0083ebd0 and 0083ee10 are EQUAL (read). So the reserve body is the fix.
- PART 2, why StartsWith copies differ (140 v 194): substr is marked noinline in 0083f420 and 0083fce0, retail expands it in StartsWith. 00840b60 has the same model without that mark and an EQUAL copy (read). In 0083fce0 the mark can go, only GetHeader uses substr there. In 0083f420 the function itself calls substr four times: if it no longer matches, use recipes/0083f420_substr_noinline.cpp and count its StartsWith copy as differing.
- PART 2, what stays different whatever we do: 0083f650 needs flag /d2inlS11 for its own match, and that flag makes its copies of toLowerCase 292 and StartsWith 140 bytes. Both stay referenced there. GetHeader copies in 0083fce0 (497) and 00840b60 (562) cannot reach 443 without that flag. B4 showed that the bodies must stay visible in all of these.
- Four differing copies (toLowerCase and StartsWith in 0083f650, GetHeader in 0083fce0 and 00840b60), each referenced in its unit, so gate 6b would stop. Every home (0083ebd0, 0083ee10, 0083f650) comes before the row that holds the copy, so a link keeps the home body. Today the same rows hold STRONG second definitions of these names, which no link accepts.
- PART 3. The find(s, pos) copies are 42 bytes: they call find(s, pos, n), retail has it expanded (84). Four units emit the copy, all before 00841790 in the catalog, so a differing copy cannot be a debt line. One trial decides: does the shared header give 84 bytes when the body of std::search is visible (FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_SEARCH)? If yes, the same opt-in goes into 0083f650 and a visible search body into the models of 0083fce0 and 00840b60. If no, 00841790 waits.
- Not forced, not included: 008405f0 also defines ResetRequest 0083f980 (copy EQUAL) and SendRawData 0083f8b0 (186 bytes, differs: it calls ~LAddress where retail expands it) strongly; 0083fc00 AddHeader is strong in 008400b0 and 00840740 (copy in 00840740 EQUAL).

STATUS: READY TO TRY for part 1 (compile 00777db0, 00777f80, 00840740_partB); part 3 is one deciding trial (00841790); part 2 IS RULED (BUILD_NOTES.md: no debt line for a referenced copy; declare only, else make equal). The old question was (may the four copies named above become pick-any debt lines although they are referenced, because their homes come first and today they are strong duplicates? I recommend yes)

## From B_LHSTRING_1 (B6, 2026-12-22): 005672d0, 00568440, 007748e0 wait for part 2
- Wanted: 005672d0 self `??$_M_range_initialize@PBD@...@@AAEXPBD0ABUforward_iterator_tag@1@@Z` (private; HEAD has QAE). 00568440 (binder) and 007748e0 (defines a pick-any copy under the public spelling, else gate 3d finds an orphan) need one `private:` label each in their own string models; all three grade RELOCATION_MATCH with it. Drafts: /opt/fable_lane/p9_b6/k34/out_rows/{005672d0,00568440,007748e0}.cpp.
- Basis for "private": STLport's _string.h, the shared stlport/fable_string.h, landed 00563480. No PDB has STLport.
- Blocked by 0083f650: it emits the same name as a pick-any copy of 101 bytes against the home's 90 (it needs /d2inlS11), and code in the row refers to it, so gate 6b stops ("DIFFERENT and referenced from code").
- Tried on 0083f650: FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED (range initialiser declared only): the row no longer matches, 368 bytes against 443. Do not try it again.
- 0055f710's copy differed too; it is an include row of 00560d00 in B_LHSTRING_1, which ends that.
