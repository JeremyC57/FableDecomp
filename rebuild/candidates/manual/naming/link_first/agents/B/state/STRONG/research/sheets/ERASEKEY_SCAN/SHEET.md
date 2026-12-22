# ERASEKEY_SCAN: every landed row that can hold the wrong range erase (lane B)

src/ = whole files (6), alt/ = second choice (6), test/ = 1, edits.patch (src/ and test/ together), rows.tsv (17 rows).
READ = seen in an object file, a source or Fable.exe. INFERRED = concluded. The landed rows were compiled once each; the drafts were NOT compiled.

## Scan
- 58,963 sources, following their includes (READ). The option is defined in 50 rows: 33 with _POSTINC, 17 without. No header defines it.
  In the 33 the define comes before the include (004fb310 takes both from an included row).
- The 17 compiled at HEAD, all still match. 10 hold the wrong copy, 7 hold no range erase at all.

## The 10 hits (READ in the objects)
- Four are known: 008a9e00 008aa050 008aa2b0 008aa510 (TREE_BOUNDS_3). Six are new: 004c6140 0058148d 005b4a95 005b4eba 005cacb9 009d6350.
- Speed code, 154 bytes: steps esi, then `mov [eax],esi`. Size code, 58 bytes: `call _M_increment ; mov esi,eax ; .. ; mov [eax],esi`.
  Both pass the next node. All six retail homes keep the old node (edx, ecx or ebx) and pass that one.
- The row's own function calls erase(const key&). That copy also differs from its home, and it is what calls the wrong range erase.
- All 12 homes are pick-any (COMDAT selection 2), none is strong. So the linker may keep the wrong copy: whichever object comes first.
  If objects are linked in address order (INFERRED), the wrong copy wins in all but 0058148d.
- For 008ae380 it is worse: the landed home has another symbol today, and 008ae420 refers to the symbol that only the wrong copies carry among the objects I read.

## Cure
- 004c6140 0058148d 005b4a95 005b4eba 009d6350: one define, FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY, replaces _ERASE and _ERASE_KEY. Both copies go.
  Evidence (READ): landed 00694430 expands the same member as 0058148d with DECL_ONLY and calls 0058119b; landed 006bbe30 and 008818a0 (result tested) have it too.
- 005cacb9: add _POSTINC. Here DECL_ONLY is the second choice: retail keeps the local `description` in esi after erase(description),
  and the row's note says it needs the visible body. With only a declaration the compiler may reload it (INFERRED).
  With _POSTINC the range erase should be right; the erase(key) copy stays 77 bytes against 73 as at HEAD (it only counts by hand).
- 0058148d: its test links the copies of the row's object. With DECL_ONLY the test must instantiate erase(key) itself: test/0058148d_test.cpp (READ why, not compiled).
- If a row fails with src/, take alt/. For 0058148d with alt/ keep the landed test.

## Local models (text search)
- 357 sources call an erase with a post-increment. 355 have their own operator++(int), and in all 355 it copies, steps and returns the old position.
  The other two, 005b9641 and 006ebf70, use the shared iterator with _POSTINC defined.
- Other value uses of `it++` without operator++(int): all are vector or list iterators, or list from the shared header, which has it. No hit.
- Limit: a text search does not see a post-increment written another way (macro, unusual name).

## Claims
To claim: 004c6140 0058148d 005b4a95 005b4eba 005cacb9 009d6350. No line in COORDINATION.md or A's in-flight list.
005b4eba is also in GETDEF_CTHINGBASEDEF (other lines of the file): start from whichever lands first.
Each row stands alone; no header change.

STATUS: ready to try, one row at a time
CHECKED AT dfdd2519f95f3ee77251aad492d7be8766b03724
