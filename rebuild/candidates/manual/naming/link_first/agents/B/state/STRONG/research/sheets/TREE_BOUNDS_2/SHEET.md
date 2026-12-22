# TREE_BOUNDS_2: six rows lose their strong ?Compare_00411570@@YIJPBD0@Z
Nothing was compiled for this sheet. Drafts for all six are in src/. No row changes its own name.
## Edited rows
- 008d19a0 008d1fd0 008d2bb0 008d2d90 008d2f80 (CGameScriptThing::MsgIs...): the local string model goes, the four defines and the include of landed 008d29c0 come in. The rest of the text is untouched.
  Used 008d29c0 and not 00475861 as the form: it is the same function family in speed code, and it had the same local model before its conversion. 00475861 is a size-code form.
- 00787f29 (CTCMeleeTrap::InitialiseStrikeAnimation, size code): shared string model. It also holds a strong copy of ??8?$CBasicString@D@@QBE_NABV0@@Z (home 004a93c0); the draft makes both pick-any under their right names.
  The body of operator== must stay visible and not inlined: retail calls 004a93c0 four times and keeps the string block in esi across the calls (read).
  The last line `#pragma optimize("", on)` is needed: a template instance is compiled in the mode at the end of the unit, and both homes are speed code.
## What can go wrong with 00787f29
- The shared CCharString::operator== tests `!a||!b` first, the local one tests `a&&b`. If the block order moves, take src/fallback/00787f29.cpp: the local model stays (one row only), both functions become template members.
## Callers, tables, tests
- The two homes 00411570 and 004a93c0 are right at HEAD and stay as they are. No table line names the old symbol for these rows.
- The tests of the six rows carry their own string model and do not include the row source: no change.
- New pick-any copies: compare them with the homes (compare.tsv).
## Left out: held by A
- 004c3760 and 00a2adc0 are both in A's in-flight list (A_INFLIGHT.txt, 14:48). They still share ?find@CRetailTree_ulongkey@@QAE?AUiterator@1@ABK@Z, so that clash is A's to settle. What is known about their types is in rows.tsv.
- Their callers 004bfe20 and 00a26c60 define strong local copies of the two finds (?find@CMeshEffectMap@.. and ?TreeFind@CAnimationMap@..). Whoever names the homes must turn those into declarations.
## Order and claims
- With TREE_BOUNDS (0047547d 004754c6 00475d07 00475d50) no strong definition of ?Compare_00411570@@YIJPBD0@Z is left in rebuild/src/compiled or rebuild/include (searched). The two sheets do not depend on each other.
- HDR_STRINGEQ lists the five 008d rows without an edit.
- No claim line for any of the six: main please claim.

CHECKED AT 5af3fec296 (the six rows and fable_string.h are the same at bc8ee7efb0)
STATUS: READY TO TRY (the six rows are independent; one that fails does not hold the others)
