# RETYPE_1: 14 rows whose callers bind the PDB name while the object has a stand-in name (link breakers)

17 edited rows: the 14 plus 3 that join (0049b8d0, 0075c420, 009cd330). Drafts: `src/`. Header lines: `src/header.txt`.

## Names (PDB; self lines in tables.tsv)
- The 14: Ego_r / FableWin spelling, as their Leaf lines and callers have it.
- 009cd330 = `?WriteData@CBankFile@@AAE...` (Ego_r 0x00B1B120, FableWin 0x02F991C0); "WriteEntryData" is made up. Only member with these parameters.
- 0049b8d0 = `??$TransferVector@VCCharString@@@CPersistContext@@...` (Ego_r 0x0043DADB, FableWin 0x018B81E0); its callers already bind this, so its own object is a link breaker too.

## Rows to edit
- Navigation (one build): 00a75da0 00a75fc0 00a76010 00a77d60. Defines of the landed 00a7a570 plus FRIENDNODE.
- Bank file (one build): 009cd330, 009d1320. New opt-in in CBankFile.h.
- Camera unit: 0075c280 holds both bodies, 0075c420 only includes it (Option S, as 0075cfe0 includes 0075d580).
- CCharString vector: 00433227, 0049b8d0.
- Single rows: 00595a06 and 006c3e80 (new opt-ins), 00700400 00770d60 00a0b320 00a62f30 00deb000.
- Callers: all others bind the PDB name already (role binder, nothing to do). The only old-spelling binder of the 14 is 0049b8d0.

## Settled: do not decide again
- 0075c420's object has a STRONG made-up body of TransformVector under the PDB name; its callers would link to it. Retyping 0075c280 alone gives two strong definitions: the two rows land together.
- 00770d60 and 009d1320 already have the right self line; only the object changes.
- 00770d60: do not define STLP_LIST_DTOR_IN_LIST, it wins over DECL_ONLY.
- 009d1320: do not add GETSIZE_PASS26 to READENTRIES_PASS26.
- The new header blocks are off by default; no present includer needs a regrade for them.
- An edit of 0075c280 regrades 0075c420.

## If a draft does not match: same landed body, only names and access changed
- 00433227: two-argument std::vector with `class allocator`. 0049b8d0: the same, member name TransferVector, callees by reference.
- 00595a06: `protected:` before the member. 006c3e80: `private:` before UpdateFadingThings; TRY THIS FIRST, the header draft swaps the whole STL model. In the landed text also rename the tag form of find_if to `__find_if` (006c4270); its table line depends on that.
- 00700400: make Match a virtual member in slot 1. 00a62f30: `protected:`.
- 0075c280: keep the packed local class, merged from both rows, with `protected:`; both bodies in it.
- 00770d60: `template <class _Tp, class _Alloc = allocator<_Tp> > class list`.
- 009cd330, 009d1320: rename the local CBankFile_Retail to `class CBankFile` and drop the bodiless CBankFile.
- 00a0b320: the flat form of 00a0b3e0 (needs one declaration in the flat branch).
- Navigation: local class with `protected:`, `friend class CNavQuadTreeNode`, std::list, `class allocator`. 00a77d60 first: retail passes the member's address as key; if a temporary appears, write `(const CANavQuadTreeNode* const&)TLNode`.
- 00deb000: nest the landed class in namespace NScript, class CQ_RansomVictimScript, `private:`.

## What the objects emit besides their own function
- Only itself: 00595a06 (but see 0059b5d7 in compare.tsv), 00700400, 00a62f30, 00a75da0, 00a75fc0, 00a76010.
- The others emit pick-any inlines; stand-in spellings go away with the drafts. Compare the lines of compare.tsv.

## Other sheets and claims
- The 14 are in the B claim B_SELFLINES_1 (self lines only, no source change): extend it. That kit left all 14 out (its LEFT_OUT.tsv).
- 0075c420 and 009cd330: free. 0049b8d0: in A_INFLIGHT; without it 00433227 keeps one old binder.
- THINGPTR_COPY lists 006c3e80 with "nothing". 009ccb20 (WritePadding) is claimed by B builder B6 and still defines the stand-in name.

## Follow-ups
- `?DestroyOutOfLine@CScriptGameResourceObjectMovieBase@@` (006e7b80) stays bound by other script rows: keep its line in reloc_bindings.tsv.

## Read or inferred
- Read: sources, headers, binders, tables, include checks. Inferred: that the drafts match; nothing was compiled.

STATUS: READY TO TRY (compile the 17 drafts with src/header.txt applied; 0049b8d0 only after account A agrees)
NOTE from main, 2026-12-22 08:16: A freed 0049b8d0 and confirms its name. A kit of A left the row out before for one of these reasons: STLport argument count, binder copies that differ, signature models. Compare the copies its binders emit first.
