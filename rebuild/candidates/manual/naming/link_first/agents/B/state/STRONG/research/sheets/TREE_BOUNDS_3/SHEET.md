# TREE_BOUNDS_3: the two rows left out of B_TREE_BOUNDS_1, and why their copies differ (lane B)

src/ = whole files (6); alt/ = second choice for the four callers; rows.tsv, tables.tsv (the lines of TREE_BOUNDS for the two homes), edits.patch.
READ = seen in Fable.exe, a source, or an object file of B6's trials. INFERRED = concluded. The new edits have not been compiled.
No reference pair for A is needed: neither difference is a second retail form.

## 008ae380, erase(first, last) of map<CCharString, vector<CCharString> >
Cause (READ): the four callers 008a9e00 008aa050 008aa2b0 008aa510 define FABLE_RETAIL_STLP_TREE_ERASE_KEY without FABLE_RETAIL_STLP_TREE_POSTINC.
Then the shared iterator has no operator++(int), and VC7.1 compiles `erase(first++)` with prefix ++ (warning C4620; GOTCHAS.md line 448).
- Object of 008a9e00 (/opt/fable_lane/p9_b6/try/def/008a9e00.def.obj): 154 bytes, steps first and passes the NEW node to erase(iterator).
- Retail and the home: 153 bytes, keep the old node in edx and pass that one. So the copy is wrong code: it would erase the wrong nodes. It must never be linked.
- The same objects also hold a wrong copy of erase(const key&): 131 bytes with a counting loop; the home 008ae420 has 92 bytes and calls __distance.
Cure: in the four callers FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY replaces the two defines. Both copies go; the call keeps its name (the self of 008ae420). The home takes B6's trial text as it is.
Risk low (INFERRED): the callers' own code should not need the visible body. Landed 008a96c0 has the same source shape and include set, also builds the key copy in the argument slot, and there the called operator[] is only declared.
Second choice, alt/: add _POSTINC. The range erase should then be right (landed 004b9c10 has that form), but the wrong copy of erase(const key&) stays as at HEAD.
If one caller fails with both, only then does the home stay out.

## 00475026, CPersistContext::TransferMap<long, CCharString>
Cause (READ in the sources): size code against speed code, and an inline member. The new form steps the loop with the shared iterator's ++it.
The row is size code and has _M_increment only declared (retail calls 004292c0 there), so the object keeps an unused copy of operator++ that calls _M_increment. The home 0050dea0 is speed code with the walk expanded (62 bytes, READ).
Retail has one operator++, the home; 0050dea0 is called only from 00516ba1 and 00516d11.
Cure, in the row only: the loop step becomes `it._M_node = std::_Rb_global<bool>::_M_increment(it._M_node)`, the direct call that the landed text has today. The iterator's operator++ is then not used. Everything else is B6's trial text, which matched.
Risk low (INFERRED): same call, same single-word iterator. No change to 0050dea0 or to a header.
The landed twin 0047550f steps with ++it too, but no row is the home of its operator++ (map<CCharString, EGameAction>): leave it.

## Seen on the way: the same trap in other landed rows
These also define ERASE_KEY without POSTINC and call erase(key), so their objects should hold a wrong range erase too (INFERRED, objects not read):
004c6140 0058148d 005b4a95 005b4eba 005cacb9 009d6350.
Before a range-erase home of one of these trees turns pick-any, give the row DECL_ONLY or POSTINC. 004c6140 is the first to look at: its home 004c6810 has landed.
005bab9d 00639250 00734320 009d5bf0 define it as well but call no erase(key).

## Claims and other sheets
- To claim: 008a9e00 008aa050 008aa2b0 008aa510. No claim line, not on A's in-flight list.
- Claimed by B already: 00475026 008ae380.
- PLACEMENT_2 and TREE_ITER_NE list the four callers as definers of 0041c830 without an edit. With DECL_ONLY those copies should go away too (at HEAD they equal the home).
- 00475026 is also in HDR_STRINGEQ (its own operator==, same name) and STLHOMES_1 (no edit): start from whichever lands first.
- No test changes: the test of 008ae380 in the trial of B6 equals the landed one.

STATUS: ready to try, the four callers first
CHECKED AT dfdd2519f95f3ee77251aad492d7be8766b03724
